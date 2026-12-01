#!/bin/sh
# Check that dtk's asm reassembles to its split objects. Relocations are compared sorted, because
# GNU as moves each HI16 next to its LO16.
# usage: tools/ps2/dtk_asm_check.sh [SPLIT_DIR]
set -e
B=${1:-build/ps2dtk/split}
T=$B/asm_check
mkdir -p "$T"
find "$B/asm" -name "*.s" | sort > "$T/list.txt"
fail=0
n=0
while read -r s; do
    u=${s#"$B/asm/"}
    u=${u%.s}
    mkdir -p "$T/$(dirname "$u")"
    o="$B/obj/$u.o"
    mipsel-linux-gnu-as -march=r5900 -mabi=eabi -G0 -no-pad-sections "$s" -o "$T/$u.o"
    for sect in .text .data .rodata; do
        mipsel-linux-gnu-objcopy -O binary -j "$sect" "$o" "$T/$u.want$sect"
        mipsel-linux-gnu-objcopy -O binary -j "$sect" "$T/$u.o" "$T/$u.got$sect"
        if ! cmp -s "$T/$u.want$sect" "$T/$u.got$sect"; then
            echo "$u $sect: bytes differ"
            fail=1
        fi
    done
    mipsel-linux-gnu-readelf -rW "$o" | awk '/R_MIPS/ {print $1, $3, $5}' | sort > "$T/$u.want.rel"
    mipsel-linux-gnu-readelf -rW "$T/$u.o" | awk '/R_MIPS/ {print $1, $3, $5}' | sort > "$T/$u.got.rel"
    if ! cmp -s "$T/$u.want.rel" "$T/$u.got.rel"; then
        echo "$u: relocations differ ($(wc -l < "$T/$u.want.rel") vs $(wc -l < "$T/$u.got.rel"))"
        fail=1
    fi
    n=$((n + 1))
done < "$T/list.txt"
[ $fail = 0 ] && echo "$n objects: asm reassembles to the same bytes and relocations"
exit $fail

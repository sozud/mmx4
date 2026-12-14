#!/bin/sh
cd "$(dirname "$0")/../.."
dep=""
[ -n "$2" ] && dep="-MD -MF $2 -MT ${2%.d}"
[ -n "$3" ] && dep="$dep -iquote $3"
${CPP:-cpp} -P $dep -Iinclude -Isrc -D_LANGUAGE_C -DLANGUAGE_C -D__EXTENSIONS__ -D"__attribute__(x)=__attribute_x__ x" -D"__asm__(...)=" -D"INCLUDE_ASM(...)=" -D"INCLUDE_RODATA(...)=" -Dinline=__inline -D__inline__=__inline -D"__builtin_expect(x,y)=(x)" -Dnear=near_ -Dfar=far_ -DMMX4_WIN32 -DVERSION_US -std=gnu89 -w "$1" |
perl -ne 's/\blong long\b/__int64/g; print unless /^typedef char static_assert_/' | python3 tools/x86/x86fix.py

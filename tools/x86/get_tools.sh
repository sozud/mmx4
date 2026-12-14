#!/bin/sh
set -eu
mkdir -p "$(dirname "$0")/../msvc"
cd "$(dirname "$0")/../msvc"

git init -q msvc5.0sp3
git -C msvc5.0sp3 fetch -q --depth 1 https://github.com/archaic-msvc/msvc500sp3 259a03f0bc863de5baf657ec064cb60cb20a2cdc
git -C msvc5.0sp3 checkout -q FETCH_HEAD

curl -sSfL --retry 3 -o wibo https://github.com/decompals/wibo/releases/download/1.2.0/wibo-x86_64
curl -sSfL --retry 3 -o dtk https://github.com/openblack/decomp-toolkit/releases/download/v0.0.36/dtk-linux-x86_64
sha256sum -c - <<EOF
13f86a2d618f0dbe67179d349625345eabf9b46450295cb4c904e49f6aff85af  wibo
e7901d4b48b16994d2880bbcf4d051b99d34a6eceb785b152d8f25800544082e  dtk
EOF
chmod +x wibo dtk

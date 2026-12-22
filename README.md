# Mega Man X4

A matching decompilation of *Mega Man X4* (PlayStation, 1997).

[![US](https://decomp.dev/sozud/mmx4/us.svg?mode=shield&category=game&label=US)](https://decomp.dev/sozud/mmx4)
[![JP](https://decomp.dev/sozud/mmx4/jp.svg?mode=shield&category=game&label=JP)](https://decomp.dev/sozud/mmx4)
[![EU](https://decomp.dev/sozud/mmx4/eu.svg?mode=shield&category=game&label=EU)](https://decomp.dev/sozud/mmx4)
[![JP demo](https://decomp.dev/sozud/mmx4/demo.svg?mode=shield&category=game&label=JP%20demo)](https://decomp.dev/sozud/mmx4)
[![GameCube](https://decomp.dev/sozud/mmx4/gc.svg?mode=shield&category=game&label=GameCube)](https://decomp.dev/sozud/mmx4)
[![PS2](https://decomp.dev/sozud/mmx4/ps2.svg?mode=shield&category=game&label=PS2)](https://decomp.dev/sozud/mmx4)
[![Windows](https://decomp.dev/sozud/mmx4/win32.svg?mode=shield&category=game&label=Windows)](https://decomp.dev/sozud/mmx4)
[![Build](https://github.com/sozud/mmx4/actions/workflows/build.yaml/badge.svg)](https://github.com/sozud/mmx4/actions/workflows/build.yaml)

The same C source builds:

- byte-matching PlayStation executables for the US, JP and EU releases
- a native PC port for Linux (US and JP)
- a non-matching Sega Saturn build
- the GameCube version from Mega Man X Collection
- the PS2 version from Mega Man X Collection
- the original Windows version (`MMX4.exe`)

This repository does not contain any game assets. You need your own copy of the game.

## Versions

| Version   | Executable            | Compiler                  | Checksums      |
|-----------|-----------------------|---------------------------|----------------|
| US        | `SLUS_005.61`         | GCC 2.7.2                 | `check.us.txt` |
| JP        | `SLPS_009.02`         | GCC 2.7.2                 | `check.jp.txt` |
| EU        | `SLES_011.76`         | GCC 2.8.1                 | `check.eu.txt` |
| JP demo   | `X4.EXE` (SLPM-80121 demo disc, May 8 1997) | GCC 2.7.2 | `check.demo.txt` |
| Saturn US | `0.BIN`, `X4LOW.X4`   | `sh-elf-gcc` (retail: SHC) | non-matching   |
| GameCube  | `x4.rel` (GXGE08)     | CodeWarrior GC/2.6        | `gc/config/GXGE08/build.sha1` |
| PS2       | `MMX4.BIN` (SLUS-21370) | CodeWarrior PS2 3.0.1   | `config/ps2/config.yml` hash |
| Windows   | `MMX4.exe`            | MSVC 5.0 SP3              | `config/x86/config.yml` hash |

## Building the PlayStation executables

Install the dependencies:

```
sudo apt-get update
sudo apt-get install binutils-mipsel-linux-gnu gcc-mipsel-linux-gnu ninja-build

pip install -r requirements.txt

git submodule update --init --recursive
sh compiler.sh
```

Copy the executable from your disc into `disks/<version>/`, for example `disks/us/SLUS_005.61`. Then split and build:

```
splat split config/SLUS_005.61.splat.yaml
sh build.sh
```

For the other versions, split with `config/SLPS_009.02.splat.yaml` or `config/SLES_011.76.splat.yaml` and run `VERSION=jp sh build.sh` or `VERSION=eu sh build.sh`. `build.sh` checks the result against `check.<version>.txt`.

## Building a modded disc image

The mod build links the game without fixed addresses, so you can change code and data freely; unmodified, it produces the retail US executable.

```
git submodule update --init tools/maspsx tools/psy-q-decomp
sh compiler.sh
python3 tools/psx_mod/configure.py
ninja -f build/us-mod/build.ninja
cp disks/mmx4.us.bin build/us-mod/mmx4-mod.bin
sed 's/mmx4.us.bin/mmx4-mod.bin/' disks/mmx4.us.cue > build/us-mod/mmx4-mod.cue
python3 tools/psx_mod/inject_exe.py build/us-mod/mmx4-mod.bin build/us-mod/main.exe
```

## Building the PC port

```
sudo apt-get install build-essential cmake ninja-build \
    libx11-dev libxext-dev libxrandr-dev libxcursor-dev \
    libxfixes-dev libxi-dev libxss-dev libxtst-dev

cmake -S . -B build-linux -G Ninja -DCMAKE_BUILD_TYPE=Release -DMMX4_PC_VERSION=us
cmake --build build-linux --parallel
```

Use `-DMMX4_PC_VERSION=jp` for the Japanese version. The port reads the game data from a disc image, `disks/mmx4.us.cue` (or `disks/mmx4.jp.cue`) by default. Pass `--cue` or set `MMX4_CUE` to use another path:

```
build-linux/mmx4_pc --cue path/to/game.cue
```

| Key | Button |
|-----|--------|
| Arrows | D-pad |
| Z, X, C, V | Square, Cross, Circle, Triangle |
| Q, R | L1, R1 (previous and next weapon by default) |
| W, E | L2, R2 |
| Enter, Backspace | Start, Select |
| 1-8 | Lightning Web, Frost Tower, Soul Body, Rising Fire, Ground Hunter, Aiming Laser, Double Cyclone, Twin Slasher |
| 0 | X-Buster |
| F1 | Editor play/edit toggle (editor builds) |
| D | Turn X's hover on or off (also on the X page of the options menu) |

A gamepad works too. Select opens the debug menu, and Square swaps weapons in the pause menu.

The SOUND page of the options menu can play the Saturn soundtrack from a Saturn disc image (`--saturn-music FILE` does the same).

The game's own key config (Options on the title screen, or OPTION in the pause menu) maps shot, jump, dash and so on to PSX buttons. To change which keys and gamepad buttons drive the PSX buttons and the PC features, write the defaults to `keys.ini` in the working directory and edit it:

```
build-linux/mmx4_pc --dump-keys > keys.ini
```

Each line is `action = binding, ...` with up to four bindings:

| Binding | Meaning |
|---------|---------|
| `key:NAME` | an SDL key name, such as `X`, `Left Shift`, `Keypad 1` or `F2` |
| `pad:BUTTON` | an SDL gamepad button: `a` `b` `x` `y` (bottom, right, left, top face buttons), `back`, `start`, `guide`, `leftshoulder`, `rightshoulder`, `leftstick`, `rightstick`, `dpup` ... |
| `axis:AXIS+` / `axis:AXIS-` | a gamepad axis past a threshold: `leftx`, `lefty`, `rightx`, `righty`, `lefttrigger`, `righttrigger` |
| `button:PSX` | PC features only: fire when that PSX button goes down (`debug_menu = button:select`) |

The CONTROLS and X WEAPONS pages of the options menu change keys and save them to the same file. An empty right side unbinds an action, and actions the file leaves out keep their defaults. Use `--keys FILE` to read another file. Scripted runs (`MMX4_MAX_FRAMES`) skip `keys.ini`, and replays ignore the bindings. Esc (quit), F4 (fullscreen) and F6 (VRAM view) are fixed for now.

## Building for Saturn

The Saturn build uses GCC (`sh-elf-gcc`) instead of Hitachi's SHC compiler. We don't have the exact SHC version the original was built with, so it doesn't match byte for byte.

```
sudo apt-get install gcc-sh-elf binutils-sh-elf ninja-build
git submodule update --init tools/saturn/sdk
python3 tools/saturn/saturn_native_build.py --output build/saturn-native --jobs $(nproc) --no-disc
```

## Contributing

See the [Getting Started](https://github.com/sozud/mmx4/wiki/Getting-Started) page on the wiki.

## Project layout

| Path          | Contents                                  |
|---------------|-------------------------------------------|
| `src/main`    | decompiled game code                      |
| `src/pc`      | PC port platform layer                    |
| `src/saturn`  | Saturn platform layer                     |
| `include`     | shared headers                            |
| `config`      | splat configs, symbol lists               |
| `tests`       | unit tests                                |
| `tools`       | build, matching and testing tools         |

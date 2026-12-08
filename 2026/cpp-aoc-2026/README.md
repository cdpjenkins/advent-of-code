# Advent of Code 2026 in C++

C++23, built with CMake, tested with [doctest](https://github.com/doctest/doctest) (vendored in `third_party/doctest`).

Puzzle inputs are read from `../../advent-of-code-input/2026/` (shared with the Kotlin and Rust solutions).
Override with `-DAOC_INPUT_DIR=/some/path` if needed.

## Building and running

```sh
cmake -S . -B build
cmake --build build
./build/aoc        # run all registered days
./build/aoc 3      # run just day 3
./build/aoc_test   # run all tests (or: ctest --test-dir build)
./build/aoc_test -tc="*Day 03*"   # run tests matching a name
```

## Adding a day

1. Add `src/dayNN.hpp` / `src/dayNN.cpp` (picked up automatically by CMake).
2. Add `test/dayNN_test.cpp` with test cases for the example and real input. Include `test_support.hpp` (rather than `doctest.h`) so failed checks print vectors and strings readably.
3. Register the day in the `days` map in `src/main.cpp`.

## Atari ST build

`atari-build/Makefile` cross-compiles the same sources with the cross-mint toolchain
(`~/opt/crossmint/gcc-15.2.0-mintelf-20250810-bin-macos`, override with `TOOLCHAIN=...`)
and can run the results headlessly in Hatari. It picks up new day files automatically.

```sh
cd atari-build
make              # builds aoc.tos and aoc_test.ttp for a plain 68000
make test         # runs aoc_test.ttp in Hatari; exit status is the test result
make run          # runs aoc.tos (all days) in Hatari
make clean
```

The 68000 build runs on every Atari, including the Falcon and TT, so it's the one to use.
Building for a later CPU (`make CPU=-m68030`) links the toolchain's `m68020-60` libraries,
which need an FPU: on a machine without one (such as a stock Falcon) the program refuses to
start, and `-msoft-float` doesn't avoid this. It isn't faster anyway: day 3 part 2 took
37.5 s built for the 68030 on a 16 MHz Falcon with an FPU, against 35.7 s for the 68000
build (before that day was optimised).

To try the programs on an emulated stock Falcon:

```sh
make test HATARI_MACHINE=falcon HATARI_CPUCLOCK=16
```

`make test` / `make run` copy the program and the puzzle inputs into `atari-build/hd/`,
which Hatari mounts as a GEMDOS drive and autostarts the program from. They use:

| Variable          | Default                                                           |
|-------------------|-------------------------------------------------------------------|
| `HATARI`          | `~/GitProjects/hatari/cmake-build-release/src/Hatari.app/.../Hatari` |
| `TOS`             | `~/Dropbox/AtariST/TOS/emutos-1024k-1.1.1/etos1024k.img`          |
| `HATARI_MACHINE`  | `st`                                                              |
| `HATARI_MEMSIZE`  | `4` (MiB)                                                         |
| `HATARI_CPUCLOCK` | `256` (MHz; needs the custom Hatari build, stock tops out at 32)  |
| `HATARI_MAX_VBLS` | `180000` (safety net: one hour of emulated time)                  |

Output comes back to the terminal via Hatari's `--conout`. When the program finishes it
quits Hatari through NatFeats `NF_EXIT` (`atari-build/src/hatari.cpp`), passing on its exit
code. NatFeats is off by default in Hatari, so on real hardware or in normal interactive use
the programs behave normally: `aoc.tos` waits for RETURN before exiting.

On a real Atari, run the programs from a folder holding the `dayNN.txt` inputs (build with
`AOC_INPUT_DIR=...` to look somewhere else). The binaries are about 1 MB, mostly the C++
standard library (`<iostream>`/`<print>`), so you'll want more than a 1 MB ST to run them.

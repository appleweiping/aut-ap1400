# AUT AP1400-2 — Advanced Programming (C++) Solutions

> Complete, test-verified solutions to the six C++ assignments of
> **AP1400-2 Advanced Programming** (AmirKabir University of Technology), built from the
> official GoogleTest skeletons — part of a [csdiy.wiki](https://csdiy.wiki/) full-catalog build.

![status](https://img.shields.io/badge/status-complete-brightgreen)
![language](https://img.shields.io/badge/C++17%2F20-informational)
![tests](https://img.shields.io/badge/gtests-112%2F112%20passing-brightgreen)
![license](https://img.shields.io/badge/license-MIT-blue)

## Overview

AP1400-2 is AmirKabir University's second-semester C++ course. Each homework ships as a
GoogleTest project with the tests written but the implementation left empty; you complete
`.h`/`.cpp` files until every test turns green. This repository implements all six
assignments and verifies each against its shipped test suite on Windows with MSYS2 g++.

Every homework here builds and its GoogleTest suite passes in full — **112 tests, all green**.

## Results (measured on Windows 11, MSYS2 UCRT64 g++ 14.2.0, CPU)

| # | Assignment | What it does | Result (measured) |
|---|---|---|---|
| HW1 | Linear algebra | `Matrix` library: zeros/ones/random, transpose, minor, determinant, inverse, concatenate, elementary row ops, upper-triangular | **24/24** gtests pass |
| HW2 | Crypto bank | Centralized-server "cryptocurrency": clients with RSA key pairs, signed transactions, pending-tx mempool, proof-of-work `mine()` with 6.25 reward | **15/15** gtests pass |
| HW3 | Binary search tree | Nested `Node`/`BST`, BFS with `std::function`, add/find/delete (leaf/one-child/two-child), `++` operators, copy/move ctors & assignment, variadic `initializer_list` build | **31/31** gtests pass |
| HW4 | Smart pointers | Custom `UniquePtr` (move-only) and `SharedPtr` (reference-counted) with `make_unique`/`make_shared`, `reset`/`release`, `operator*`/`->`/`bool` | **21/21** gtests pass |
| HW5 | Inheritance & polymorphism | Abstract `Ingredient`/`EspressoBased`, 8 ingredients via a `DEFCLASS` macro, `Cappuccino`/`Mocha` with side items, deep copy, virtual `brew()` | **12/12** gtests pass |
| HW6 | STL exercises | `q1` numeric gradient descent, `q2` CSV parse + risk sort, `q3` flights → weighted `priority_queue`, `q4` accuracy-weighted sensor fusion (Kalman) | **9/9** gtests pass |

Raw GoogleTest console output for each is captured under [`results/`](results/)
(`hw1_tests.txt` … `hw6_tests.txt`).

Sample — HW5 `brew()` real output (from `results/hw5_tests.txt`):

```
brewing Mocha ...
========================================
  + Espresso (2 units)
  + Milk (2 units)
  + MilkFoam (1 unit)
  + Chocolate (1 unit)
========================================
Mocha is ready! total price: 60
```

## Implemented assignments

- [x] **HW1 — Linear algebra library** (`algebra` namespace, `Matrix = vector<vector<double>>`)
- [x] **HW2 — Cryptocurrency client/server** (RSA sign/verify via OpenSSL, SHA-256 PoW mining)
- [x] **HW3 — Binary search tree** (full node lifecycle, BFS, deletion, operators, deep/move copy)
- [x] **HW4 — Custom smart pointers** (`UniquePtr`, `SharedPtr` with reference counting)
- [x] **HW5 — Espresso-based coffee hierarchy** (abstract bases, macro-generated ingredients)
- [x] **HW6 — STL problems** (gradient descent, sorting, priority queue, Kalman filter)

> The course also has an optional **HW7 (Python)**; this repo covers the six graded C++ assignments.

## Project structure

```
aut-ap1400/
├── HW1 … HW6/           # one folder per assignment
│   ├── include/         # our headers (the code we wrote)
│   ├── src/             # our .cpp + the shipped unit_test.cpp / main.cpp
│   ├── resources/       # course-provided data/images (HW1, HW5, HW6)
│   └── CMakeLists.txt   # original course build file
├── scripts/
│   ├── get_gtest.sh     # fetch + build GoogleTest 1.12.1 static libs
│   └── build_hw.sh      # build & run one homework's test suite with g++
├── results/             # captured GoogleTest output (evidence)
├── third_party/         # GoogleTest headers + libs (gitignored, regenerated)
└── LICENSE
```

## How to run

Prerequisites: a C++ toolchain (MSYS2 UCRT64 g++ used here; any recent g++/clang works),
`bash`, and — for HW2 — OpenSSL headers/libs. Then:

```bash
# 1. Fetch + build GoogleTest 1.12.1 static libs into third_party/ (once):
bash scripts/get_gtest.sh

# 2. Build and run any homework's GoogleTest suite:
bash scripts/build_hw.sh HW1     # -> 24/24
bash scripts/build_hw.sh HW3     # -> 31/31
bash scripts/build_hw.sh HW6     # -> 9/9  (stages resources next to the binary)

# Build only (no run):
bash scripts/build_hw.sh HW2 build
```

`build_hw.sh` compiles with `g++ -std=c++17` (c++20 for HW2/HW6), links the vendored
GoogleTest static libs, and runs the resulting `main.exe`, which drives `RUN_ALL_TESTS()`
and prints `<<<SUCCESS>>>` on a full pass.

## Verification

Each homework is verified by its **own shipped GoogleTest suite** — the assignments'
tests are the grader. The workflow:

1. `scripts/get_gtest.sh` clones GoogleTest `release-1.12.1` and builds `libgtest.a` /
   `libgmock.a` with plain g++.
2. `scripts/build_hw.sh <HW>` compiles our implementation + the course `unit_test.cpp`,
   then executes every `TEST(...)`.
3. Console output is saved to `results/hw<N>_tests.txt`; all six end in
   `[  PASSED  ] N tests.` and `<<<SUCCESS>>>`.

Totals: **HW1 24 + HW2 15 + HW3 31 + HW4 21 + HW5 12 + HW6 9 = 112/112 passing.**

### Environment notes / deviations

- **Static linking is required on this box.** The MSYS2 UCRT64 `ld` (binutils 2.43.1)
  segfaults producing a dynamically-linked exe that pulls in libstdc++'s iostream/EH
  machinery (as every gtest binary does); `build_hw.sh` links `-static` to avoid it.
- **`-O0`, not `-O2`.** HW4's tests deliberately call an explicit destructor
  (`ptr1.~SharedPtr()`) and then read the object; at `-O2` the optimizer treats the
  destructed object as dead and keeps a stale pointer, breaking the read. The course's
  own CMake build is unoptimized, so we match it.
- **HW2 uses OpenSSL 3.x.** The course `crypto.cpp` uses the (still-present) low-level
  RSA/SHA APIs; deprecation warnings are silenced with `-DOPENSSL_SUPPRESS_DEPRECATED`.
- **HW6 sort direction.** Despite the prose saying "increasing", the shipped HW6 tests
  order patients by *decreasing* risk score (most-likely-cancer first); the code follows
  the tests.

## Tech stack

C++17 / C++20, g++ 14.2.0 (MSYS2 UCRT64), GoogleTest 1.12.1, OpenSSL 3.4 (HW2),
plain `bash` build scripts (no CMake required to reproduce).

## Key ideas / what I learned

- Reference-counted vs. exclusive ownership, and why an explicitly-ended object lifetime
  interacts badly with optimizer assumptions (HW4).
- BST node deletion done in place by manipulating `Node**` so surviving nodes keep their
  addresses (the tests assert pointer identity), plus prefix/postfix `operator++` semantics.
- Polymorphic deep copy without slicing, and using object-layout compatibility so a
  `Mocha*` can be treated as a `Cappuccino*` safely (HW5).
- Digital signatures and SHA-256 proof-of-work as a toy blockchain (HW2).
- Idiomatic STL: `std::function` callbacks, custom `priority_queue` comparators,
  `std::accumulate`-based reductions, and finite-difference gradient descent (HW6, HW3).

## Credits & license

Based on the assignments of **AP1400-2 Advanced Programming** at
**AmirKabir University of Technology (AUT)**, whose official GoogleTest skeletons live at
[github.com/courseworks](https://github.com/courseworks) (`AP1400-2-HW1` … `HW6`). Course
reference on [csdiy.wiki](https://csdiy.wiki/编程入门/cpp/AUT1400/). This repository is an
independent educational reimplementation; all course materials, tests, datasets, and
specifications belong to their original authors. GoogleTest is BSD-3-licensed and is
fetched at build time rather than redistributed here. Original code in this repo is
released under the [MIT License](LICENSE).

# root-analysis

Starting point for a ROOT analysis. A GitHub template repo, not a fork:
"Use this template" (or `gh repo create <name> --template nsb-sw/root-analysis`)
gives a fresh, disconnected git history.

## Using this

0. After cloning, fetch [nsbsw](https://github.com/nsb-sw/nsbsw) (shared
   plotting, fitting, histogram, io and HiForest code) into `external/nsbsw`:
   `git submodule update --init`. Include it as
   `#include "nsbsw/<package>/Foo.h"`; it's header-only, so nothing to build.

1. Rename `project(RootAnalysis)` in `CMakeLists.txt` (and the SCRAM path in
   `BuildFile.xml` if building in a CMSSW area). The library is always
   `libanalysis`, so macros need no edits.
2. Find-replace `Example` with the analysis step's name. Each step is:
   - `include/ExampleEvent.h`: the tree branches to read, one
     `TTreeReaderValue`/`TTreeReaderArray` member each
   - `include/ExampleHists.h` + `src/ExampleHists.cxx`: output THnSparses,
     booked in the constructor, with `Write`/`Read` (plotting macros `Read`
     the same struct back)
   - `include/RunExample.h` + `src/RunExample.cxx`: the event loop; write
     event-level logic inside `while (reader.Next())`
   - `macros/runExample.C`: CLI / interactive entry point
   - `tests/TestExample.cxx`: builds a toy tree, runs, reads back

   Every file in `macros/` becomes its own binary, every file in `tests/` its
   own test; no build-file edits needed.

## Layout

```
include/    declarations, tree-variable structs (FooEvent.h, FooHists.h, RunFoo.h)
src/        implementations, compiled once into libanalysis
macros/     thin dual-mode entry points (compiled binary + interactive macro)
cmake/      CMSSWCompat.cmake + FindVdt.cmake, no edits needed
external/   vendored third-party code
tests/      one binary per tests/*.cxx, run via `ctest`
```

## Build

```sh
cmake -S . -B build
cmake --build build -j
ctest --test-dir build
```

On lxplus, run `cmsenv` first; `CMakeLists.txt` refuses to configure without
it.

## Compiled vs. interpreted

All logic lives in `src/`. Every `macros/*.C` file is a thin entry point that
runs it both ways:

- **Compiled** (processing, condor): `./build/bin/runExample -input in.root
  -output out.root`. `#ifndef __CLING__` supplies `main()`, linked against
  `libanalysis`.
- **Interpreted** (quick edits, plotting, no build needed):
  `root -l -b -q 'macros/runExample.C("in.root", "out.root")'` from the repo
  root. `#ifdef __CLING__` includes the `src/*.cxx` files the macro uses, so
  it always runs the code on disk. A new `src/` file a macro uses gets one
  `#include` line there; a missing one fails at load with an unresolved
  symbol.

`ctest` checks both: `tests/*.cxx` compiled, `tests/*.C` through
`root -l -b -q`.

`-input` takes one `.root` file or a `.txt` list (one file per line, `#`
comments), chained into one `TChain` (`nsbsw/io/Chain.h`) and read with
`TTreeReader`.

`ANALYSIS_DIR` (compile definition, CMake builds) is the repo root, for
reading tracked inputs (e.g. `Form("%s/data/foo.json", ANALYSIS_DIR)`)
regardless of the working directory. Interpreted macros define it as `"."`
(they run from the repo root).

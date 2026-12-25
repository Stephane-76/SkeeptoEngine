# Skeepto Engine

[![Version](https://img.shields.io/badge/version-1.0.1-blue.svg)](https://github.com/Stephane-76/Skeeptoengine/releases/tag/v1.0.1)
[![License: MIT](https://img.shields.io/badge/License-MIT-blue.svg)](./LICENSE)
[![C++](https://img.shields.io/badge/C%2B%2B-20-00599C?logo=cplusplus&logoColor=white)](https://isocpp.org/)
[![CMake](https://img.shields.io/badge/build-CMake-064F8C?logo=cmake&logoColor=white)](https://cmake.org/)
[![WebAssembly](https://img.shields.io/badge/target-WASM-654FF0?logo=webassembly&logoColor=white)](https://webassembly.org/)
[![Functions](https://img.shields.io/badge/worksheet%20functions-344-2ea44f)](#344-worksheet-functions)

**A C++20 spreadsheet engine built to outrun Excel.** Same sources, native or
**WebAssembly** — browser and Node.js. Used by [Skeepto](https://github.com/Stephane-76/Skeepto)
and by [Skeepto Python](https://github.com/Stephane-76/SkeeptoPython) (native
`.xlsx` client, not pandas). The first user is
[sk33p](https://github.com/profullstack/sk33p), by
[Anthony Ettinger](https://github.com/ralyodio) of
[Profullstack, Inc.](https://profullstack.com).

Excel is a desktop product. This is a **calculation core**: sparse cells,
index-based rows and columns, shared formulas, incremental recalc. Inserting
or deleting a row does not rewrite every address. Large workbooks stay
responsive where Excel stalls.

Drive it with a **clear API** (`tApi` in C++, `UISpreadSheet` in JavaScript,
`SpreadSheet` in Python) — workbooks, cells, formulas, format, undo, JSON.
No COM, no VBA, no opaque add-in. The same 344 worksheet functions run in the
grid, in a headless server, under an agent, and from Python.

This repository is the engine only: libraries, unit tests, the WASM React
binding (`SkReactSpreadSheet`), the Excel converter (`SkExcel` — **read and
write** `.xlsx`), and the spreadsheet stress tool (`SkPressureSp`). The UI and
server live in the Skeepto application repo. The Python package lives in
[SkeeptoPython](https://github.com/Stephane-76/SkeeptoPython).

## First user

Thank you to [Anthony Ettinger](https://github.com/ralyodio) and
[Profullstack, Inc.](https://profullstack.com), the first user of this engine.
[sk33p](https://github.com/profullstack/sk33p) is their terminal spreadsheet:
a Rust TUI on this C++20 core, with the same 344 worksheet functions and
`.xlsx` read and write.

## Why this engine

| | What you get |
| --- | --- |
| **Faster than Excel** | Native C++20, not a JavaScript grid. Recalc is a **Kahn** work-queue on the dirty graph (not a full-sheet sweep). Cycles go through **Tarjan SCC** then **Gauss–Seidel**. Shared formulas are pooled. Insert/delete is index-based. Same binary in the browser (WASM) and on the server. |
| **344 worksheet functions** | Math, stats, text, logical, lookup, date, financial, and **dynamic arrays** (`FILTER`, `SORT`, `UNIQUE`, `MAP`, `REDUCE`, `SCAN`, `XLOOKUP`, `LET`, …). Excel-compatible names. |
| **Clear API** | One class to create a workbook, write `A1`, compile `=SUM(A1:A2)`, read the result, format, undo, serialize to JSON. Same surface in C++, JavaScript, and Python. |
| **Larger than Excel** | The grid is not preallocated. Raise `Cst_MaxRow` / `Cst_MaxCol` and rebuild. A MacBook M3 with 128 GB of memory ran a sheet of **50 million rows**. |

```javascript
const ss = new SpreadSheet.UISpreadSheet();
ss.NewWorkBook("demo");
ss.Value("A1", "10", "Sheet1");
ss.Value("A2", "20", "Sheet1");
ss.Value("B1", "=SUM(A1:A2)", "Sheet1");
let B1=ss.GetValue("B1", "Sheet1");   // "30"
```

C++ uses the same idea through `tApi` (`CellValue`, sheets, named ranges,
recalc). WASM exposes ~150 methods on `UISpreadSheet`: cells, fill series,
rows/columns, copy/paste, CSS format, conditional format, named formulas,
floating objects, viewport JSON, cooperative recalc.

## Sheet size

Excel stops at **1,048,576 rows × 16,384 columns** (column `XFD`). Skeepto
uses the same defaults, and they are two constants:

```cpp
// Libraries/SkSpreadSheet/include/SkTools.hpp
const tIndex Cst_MaxRow = 1048576;  // rows
const tIndex Cst_MaxCol = 16384;    // columns
```

Change them, then rebuild. `tIndex` is a 32-bit signed integer, so each limit
must stay at or below **2,147,483,647**. A sheet of 50,000,000 rows is:

```cpp
const tIndex Cst_MaxRow = 50000000;
const tIndex Cst_MaxCol = 16384;
```

Only rows and columns that hold cells are stored. A full-column reference
such as `A:A` still stops at the last used row, so raising the ceiling does
not turn every formula into a scan of empty space.

On a MacBook M3 with 128 GB of memory, a native build with `Cst_MaxRow` set
to 50 million opened and used a sheet of that height. The same binary is the
one that runs under WebAssembly; the browser heap, not the constant, is what
caps a WASM session. `.xlsx` import and export stay on Excel's grid: a sheet
past 1,048,576 rows does not round-trip through Excel.

## 344 worksheet functions

Registered in `Libraries/SkSpreadSheet` (Excel aliases counted separately,
e.g. `STDEV` / `STDEV_S`):

| Family | Count | Highlights |
|--------|------:|------------|
| Math & statistics | 166 | `SUM`, `AVERAGE`, `LINEST`, `FORECAST`, distributions, engineering bases |
| Text | 36 | `TEXTJOIN`, `TEXTSPLIT`, `REGEXEXTRACT`, `REGEXREPLACE` |
| Logical | 35 | `IF`, `IFS`, `SWITCH`, `LET`, `LAMBDA` helpers (`ISOMITTED`) |
| Dynamic arrays | 29 | `FILTER`, `SORT`, `UNIQUE`, `MAP`, `REDUCE`, `SCAN`, `BYROW`, `BYCOL` |
| Lookup / sheet | 29 | `XLOOKUP`, `XMATCH`, `INDEX`, `INDIRECT`, `OFFSET` |
| Date & time | 25 | `NETWORKDAYS_INTL`, `WORKDAY_INTL`, `DATEDIF` |
| Financial | 24 | `PMT`, `XIRR`, `XNPV`, `CUMIPMT` |
| **Total** | **344** | |

Modern Excel is in there: dynamic arrays, `XLOOKUP`, `LET`, higher-order
`MAP` / `REDUCE` / `SCAN`. `SkExcel` **imports and exports** `.xlsx`
(`SkExcel2SpreadSheet` / `SkSpreadSheet2Excel`); formulas keep their names
in both directions.

## How calculation is optimized

Formulas compile once (Lemon **LALR(1)** parser → **RPN** opcodes) and are
**interned**: identical formulas share one `tSharedFormula`. Recalc never
walks the whole sheet. It builds a sparse **calculation path** (`tPath`) of
dirty cells and their dependents, each node carrying an in-degree
(`m_NbDepend`).

| Step | Algorithm | What it does |
|------|-----------|----------------|
| Ready cells | **Kahn’s algorithm** (work-queue topological sort) | Seed every path with in-degree 0, `Resolve`, decrement dependents. Each cell runs once. Linear in the dirty graph — not a restart-from-head scan. |
| Ranges | Range recovery + implicit intersection | Formulas that cover a written range are pulled onto the path. Single-column refs (`SUMIF` on `G:G`) stay O(1) edges, not a full-column expansion. |
| Blocked leftover | Local adjacency from `VectorRef`, then **Kahn** again | When the queue empties but cells remain (range-covered cycles, `SUMIF` columns), rebuild a small graph and try a full topological order. |
| True cycles | **Tarjan’s algorithm** (strongly connected components) | SCCs of the leftover graph. The **condensation DAG** is sorted with Kahn. Acyclic components evaluate once. |
| Cyclic SCC | **Gauss–Seidel** iteration | In-place re-eval of the component until values stabilize (ε = 1e−12, max 40 passes). Divergence (`|x| > 1e15` or non-finite) → `#RECURSIVE`. |
| UI / WASM | Cooperative **time-sliced** `ReduceStep` | Same Kahn + blocked-subgraph path, yielded every few milliseconds so the grid stays interactive. |
| Named formulas | Per-pass eval cache | A named formula is computed once per caller cell in a recalc, not on every reference. |

Spill / dynamic arrays (`FILTER`, `UNIQUE`, `MAP`, …) wait on the origin cell
before dependents of the spilled range run. Financial solvers (`RATE`,
`IRR`, `XIRR`) use **Newton–Raphson** inside the function, not in the graph
scheduler.

The graph lives in `Libraries/SkSpreadSheet/source/SkCalculationPath.cpp`.

## Memory layout, and why the core stays in C++

Calculation speed is only half of the response time. The other half is how
cells, formulas, and ranges sit in memory.

| Choice | What it buys |
| --- | --- |
| **Slab allocator** (`tAllocator`) | Cells, rows, columns, and ranges live in fixed tracks. Allocation is a slot index, with reuse after delete. |
| **4-byte refs** (`tAllocatorRef`) | A cell stores row/col/sheet handles as 32-bit indexes. A 64-bit pointer on every cell would add tens of megabytes on a million-row sheet. |
| **16-byte `tVariant`** | Type tag plus payload stay in one compact value. Numbers, dates, errors, and strings share the same cell slot. |
| **Interned formulas** | Identical formulas share one bytecode object. Pressure sheets with millions of `A2=A1+1` cells do not store millions of formula trees. |
| **Sparse grid** | Empty rows and columns cost nothing. Insert and delete shift indexes on `tColRow`; cells keep their allocator refs. |

`SkPressureSp` is the volume check: Pressure 3 builds **11,534,336** formula
cells on 1,048,576 rows, then recalculates the dirty graph. That run is the
reference for fill time, calculate time, and allocator size.

A spreadsheet graph is mostly sequential. `B2` waits on `B1`, `A2` waits on
`A1`. Kahn’s queue already runs every ready cell; extra threads help only
when a level of the graph holds many independent cells. Long `+1` chains
and column `SUM`s stay on one core because the next cell needs the previous
value.

[sk33p](https://github.com/profullstack/sk33p) already shows the useful split:
a **Rust** terminal UI on this **C++20** core. Rust is a strong host language
for the chrome, the agent, and the CLI. The calculation core keeps the layout
above.

Rewriting that core in idiomatic Rust (`Vec`, `HashMap`, `Rc`, cloned
strings) would rebuild the same workbook with heavier cells and slower
lookups. Matching the current response times would mean porting the slab
allocator, the 4-byte refs, the 16-byte variant, and the Kahn path — the
same design, in another language. Rust’s borrow checker would also push a
shared mutable workbook toward locks, which serializes the recalc that is
already dependency-bound. The C++ core keeps the tuned layout; Rust stays
free to wrap it.

## Layout

```
skeepto-engine/
├── CMakeLists.txt              # superbuild (configure once, build everything)
├── cmake/                      # Emscripten, third-party, wasm flags
├── docs/                       # coding conventions and other notes
├── File/                       # workbook fixtures for a complete native test run
├── Libraries/
│   ├── SkRoot/                 # variants, dates, files, containers
│   ├── SkFormat/               # number/date formats, CSS, styles
│   └── SkSpreadSheet/          # workbook, formulas, calculation path
├── Libraries_test/             # CppUnit suites
├── SkReactSpreadSheet/         # WASM module consumed by Skeepto
├── SkExcel/                    # .xlsx ↔ .sker converter
└── SkPressureSp/               # spreadsheet stress / volume tool
```

Third-party headers and libraries (RapidJSON, RapidXML, CppUnit, pugixml,
libzip) are **cloned and built by CMake** into `third-party/` — they are not
vendored in git. CppUnit is [Ultimaker/CppUnit](https://github.com/Ultimaker/CppUnit)
1.14.2 (CMake port of LibreOffice). The old `dlrdave/cppunit` 1.11 tree is not
C++17-compatible.

## Prerequisites

- **CMake** 3.16 or newer
- A **C++20** compiler (Apple Clang, GCC, or MSVC)
- **Git** (CMake fetches third-party repos on first configure)
- Native Excel converter: **libzip** (Homebrew / `libzip-dev` / vcpkg)
- WebAssembly: [Emscripten](https://emscripten.org/) (`emcc` on `PATH`, or `EMSDK`)

## Build (CMake only)

Use a **separate** `-B` directory per generator.

Each script configures the superbuild, compiles every module, then runs the
SkRoot, SkFormat, and SkSpreadSheet tests. The CMake block under the script is
that same sequence.

### Native (macOS / Linux)

```bash
./compilUnix.sh
```

```bash
cmake -B build-unix
cmake --build build-unix --parallel
cmake --build build-unix --target run-tests
```

Libraries and binaries land in `unix/lib` and `unix/bin`.

Workbook fixtures for a complete native test run live in `File/`
(`Budget.sker`, `Budget-familial.sker`, `AmortBis.sker`, `AmortBis.json`,
`PretBis.sker`, `PretBis.json`, `Calendar.sker`, and
`Calendrier sur 12 mois1.sker`). Override with `SKER_EXCEL_TEST_DIR`.

### Xcode

Debug and Release are both built. Tests run the Debug binaries (`xcode/bin/Debug`).

```bash
./compilXcode.sh
```

```bash
cmake -G Xcode -B build-xcode -DSK_PLATFORM=xcode
cmake --build build-xcode --parallel
cmake --build build-xcode --target run-tests
```

### Windows

Debug and Release are both built. Tests run the Debug binaries (`windows\bin\Debug`).

```bat
compilWindows.cmd
```

```bat
cmake -G "Visual Studio 17 2022" -A x64 -B build-windows -DSK_PLATFORM=windows
cmake --build build-windows --parallel
cmake --build build-windows --target run-tests
```

### WebAssembly

Tests run under Node (`node wasm/bin/SkRoot_test` and the SkFormat / SkSpreadSheet twins).

```bash
./compilWasm.sh
```

```bash
cmake -B build-wasm -DSK_PLATFORM=wasm
cmake --build build-wasm --parallel
cmake --build build-wasm --target run-tests
```

On Windows the default CMake generator is Visual Studio, which cannot drive
Emscripten. The superbuild compiles each module with **Ninja** (from `PATH` or
the Visual Studio C++ CMake tools). If configure reports that no build program
was found, install [Ninja](https://ninja-build.org/) (`winget install Ninja-build.Ninja`)
or the “C++ CMake tools for Windows” workload.

Optional (Ninja for the parent as well, no MSBuild wrapper):

```bat
cmake -G Ninja -B build-wasm -DSK_PLATFORM=wasm
cmake --build build-wasm --parallel
cmake --build build-wasm --target run-tests
```

That produces **two** `SkReactSpreadSheet` modules (they must not share a CMake
tree: Node sets `-DSK_NODE` and `ENVIRONMENT=node`):

| Artifact | Host | Copied to Skeepto |
|----------|------|-------------------|
| `wasm/bin/SkReactSpreadSheet.js` | browser (`ENVIRONMENT=web`) | `public/SkReactSpreadSheet.mjs` |
| `wasm/bin/SkReactSpreadSheetNode.js` | Node (`ENVIRONMENT=node`) | `Node/Server/SkReactSpreadSheet.mjs` |

Pass the app tree with `-DSK_SKEEPTO_DIR=/path/to/skeepto`. If it is empty,
the superbuild uses the sibling `../skeepto` when that folder exists.
`-DSK_SKEEPTO_DIR=NONE` skips the copy (target `skeepto-sync` is omitted).

Release vs debug wasm: `-DSK_COMPIL_MODE=RELEASE` (default) or `DEBUG`.
64-bit Memory64: `-DSK_MEMORY64=OFF` (default, wasm32) or `ON` (artifacts go
to `wasm64/`; the Node module is skipped).

Useful options:

| Option | Default | Meaning |
|--------|---------|---------|
| `SK_BUILD_TESTS` | `ON` | CppUnit executables |
| `SK_BUILD_APPS` | `ON` | `SkExcel` + `SkPressureSp` + `SkReactSpreadSheet` |
| `SK_BUILD_SKEXCEL_LIB` | `ON` | in-process `SkExcelLib.js` (wasm only) |
| `SK_BUILD_REACT_NODE` | `ON` | Node `SkReactSpreadSheetNode.js` (wasm32 only) |
| `SK_SKEEPTO_DIR` | sibling `../skeepto` | Skeepto app root; `NONE` disables copy |
| `SK_FETCH_THIRD_PARTY` | `ON` | git clone missing deps |
| `SK_PLATFORM` | auto | `unix`, `xcode`, `windows`, `wasm` |

Libraries only (no tests, no apps):

```bash
cmake -B build-unix -DSK_BUILD_TESTS=OFF -DSK_BUILD_APPS=OFF
cmake --build build-unix --parallel
```

## Artifacts for Skeepto

With `-DSK_SKEEPTO_DIR` (or a sibling `../skeepto`), the `skeepto-sync` target
copies the **browser** module into `public/` and the **Node** module into
`Node/Server/` (and `Node/Client/` if that folder exists). It does **not**
touch `skeepto/build/` — from Skeepto, sync `public/` → `build/` (`npm run build`
or copy the three browser files) and hard-refresh (**Cmd+Shift+R**).

Manual copy if you skipped the sync:

```bash
cp wasm/bin/SkReactSpreadSheet.js       ../skeepto/public/SkReactSpreadSheet.mjs
cp wasm/bin/SkReactSpreadSheet.wasm     ../skeepto/public/
cp wasm/bin/SkReactSpreadSheet.wasm.map ../skeepto/public/

cp wasm/bin/SkReactSpreadSheetNode.js       ../skeepto/Node/Server/SkReactSpreadSheet.mjs
cp wasm/bin/SkReactSpreadSheetNode.wasm     ../skeepto/Node/Server/SkReactSpreadSheet.wasm
cp wasm/bin/SkReactSpreadSheetNode.wasm.map ../skeepto/Node/Server/SkReactSpreadSheet.wasm.map
```

Do not copy the browser `.wasm` into `Node/Server/` (or the Node `.wasm` into
`public/`): `-DSK_NODE` changes EM_JS layout, so a mismatched `.mjs`/`.wasm`
pair aborts at runtime.

`SkExcel.js` / `SkExcelLib.js` (`.xlsx` import **and** export) and
`SkPressureSp.js` (stress tool) land in the same `wasm/bin/` tree.
`skeepto-sync` also copies `SkExcelLib.js` to `Node/Server/SkExcelLib.cjs`
(and the matching `.wasm`). Electron converts `.xlsx` with that pair, not
with `public/SkReactSpreadSheet.wasm`.

## Coding conventions

C++ naming (`s` = stack, `w` = work, `m_` members, `t` types) and the boxed
types from `SkTypes.hpp` / `SkTypesClass.hpp` are documented in
[`docs/Cpp-Conventions.md`](./docs/Cpp-Conventions.md).

## License

MIT — see [`LICENSE`](./LICENSE).

Copyright © 2026 Stéphane ALLEZ.

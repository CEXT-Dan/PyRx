---
module: PyBrxBim
class: BimNameSpaces
verdict: FINDINGS
pyi: pyrx/PyBrxBim.pyi:509
binding: PyRxCore/PyBrxBimObject.cpp:2455
---
## Findings
- [BLOCKER] SIG_DEF_VS_CPP — PyRxCore/PyBrxBimObject.cpp:2472 (binding `setNameSpaceLabel` with 3-arg `DS.SARGS`) vs PyRxCore/PyBrxBimObject.h:621 and PyRxCore/PyBrxBimObject.cpp:2586-2589 (wrapper `setNameSpaceLabel2`)
  Evidence: pyi says `setNameSpaceLabel(szName: str, szLable: str, db: PyDb.Database = ...)` (pyrx/PyBrxBim.pyi:540) and the `DS.SARGS` at PyRxCore/PyBrxBimObject.cpp:2472 lists three parameters, but the `.def` binds `&PyBrxBimNameSpaces::setNameSpaceLabel1` — the same 2-parameter function already bound at PyRxCore/PyBrxBimObject.cpp:2471 (PyRxCore/PyBrxBimObject.h:620) — instead of `setNameSpaceLabel2`, which exists and calls the 3-argument SDK overload `BimNameSpaces::setNameSpaceLabel(..., pDb)` (M:\Dev\ArxSdk\BRXSDK_PYRX_V27_1_05\inc\BrxSpecific\bim\BuildingElements.h:1701). A 3-argument call therefore fails overload resolution, and `setNameSpaceLabel2` is unreachable.
  Proposed fix: change PyRxCore/PyBrxBimObject.cpp:2472 to bind `&PyBrxBimNameSpaces::setNameSpaceLabel2`.
- [WARNING] SIG_DEF_VS_CPP — PyRxCore/PyBrxBimObject.cpp:2472 (`DS.SARGS` parameter name) vs PyRxCore/PyBrxBimObject.h:621 and M:\Dev\ArxSdk\BRXSDK_PYRX_V27_1_05\inc\BrxSpecific\bim\BuildingElements.h:1701
  Evidence: `.def` doc string says `szLable: str` and the generated pyi repeats it (pyrx/PyBrxBim.pyi:540), but the wrapper parameter is `szLabel` (PyRxCore/PyBrxBimObject.h:620-621, PyRxCore/PyBrxBimObject.cpp:2586) and the SDK parameter is `szLabel` (M:\Dev\ArxSdk\BRXSDK_PYRX_V27_1_05\inc\BrxSpecific\bim\BuildingElements.h:1701). The signature is positional-only (`/`), so this is doc/stub drift only.
  Proposed fix: rename `szLable` to `szLabel` in the `DS.SARGS` at PyRxCore/PyBrxBimObject.cpp:2472 and regenerate the `.pyi`.
- [WARNING] MISSING_BINDING — PyRxCore/PyBrxBimObject.cpp:2465-2466 (binding `createNameSpace` overloads) vs M:\Dev\ArxSdk\BRXSDK_PYRX_V27_1_05\inc\BrxSpecific\bim\BuildingElements.h:1685-1686
  Evidence: only the 1-argument and 4-argument forms are bound (PyRxCore/PyBrxBimObject.cpp:2547-2555) and listed in the pyi (pyrx/PyBrxBim.pyi:514-524, apart from a `*args` catch-all), but the SDK declares defaults `szLabel = nullptr`, `visible = true`, and `pDb = nullptr`, so the 2-argument `(szName, szLabel)` and 3-argument `(szName, szLabel, visible)` forms are callable in C++ yet fail at runtime in Python.
  Proposed fix: add 2- and 3-argument wrappers/bindings for `createNameSpace` (or bind a single overload with `arg()` defaults), and add matching `@overload` entries to the `.pyi`.
- [INFO] TEST_GAP — AI/Data/classes_without_tests.json:616 (BimNameSpaces listed as untested) vs PyRxCore/PyBrxBimObject.cpp:2455 (binding chain)
  Evidence: `BimNameSpaces` appears in `classes_without_tests.json` and is absent from `tested_classes.json`; no CAD test covers this class, including the defective 3-argument `setNameSpaceLabel` binding above.
  Proposed fix: add a CAD test exercising `setNameSpaceLabel` with and without `db` (and the other static helpers).

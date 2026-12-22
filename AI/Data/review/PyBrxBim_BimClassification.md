---
module: PyBrxBim
class: BimClassification
verdict: FINDINGS
pyi: pyrx/PyBrxBim.pyi:240
binding: PyRxCore/PyBrxBimObject.cpp:2053
---
## Findings
- [BLOCKER] OVERLOAD — pyrx/PyBrxBim.pyi:289 vs PyRxCore/PyBrxBimObject.cpp:2077
  Evidence: pyi says `getClassification() -> Any` with no parameters. .def binds two overloads, `getClassification1` (PyBrxBimObject.h:541) and `getClassification2` (PyBrxBimObject.h:542), whose bodies (PyRxCore/PyBrxBimObject.cpp:2244 and :2251) take `PyDbObjectId` / `PyDbDatabase` and return `BimApi::BimElementType`.
  Proposed fix: Replace the pyi entry with two `@staticmethod` `@overload`s: `(id: PyDb.ObjectId) -> PyBrxBim.BimElementType` and `(database: PyDb.Database) -> PyBrxBim.BimElementType`.
- [BLOCKER] SIG_PYI_VS_DEF — pyrx/PyBrxBim.pyi:290 vs PyRxCore/PyBrxBimObject.cpp:2080
  Evidence: pyi says `def getClassificationName(id, localName=False) -> str` with no `@staticmethod` (first parameter is `id`, not `self`). .def binds `getClassificationName1`/`getClassificationName2` (PyBrxBimObject.h:544-545) as static overloads (PyRxCore/PyBrxBimObject.cpp:2080-2081), bodies at PyRxCore/PyBrxBimObject.cpp:2260 and :2267.
  Proposed fix: Add `@staticmethod` in the pyi (preferably as two `@overload`s matching the 1-arg and 2-arg wrappers; the `localName=False` default matches the SDK default at M:\Dev\ArxSdk\BRXSDK_PYRX_V27_1_05\inc\BrxSpecific\bim\BuildingElements.h:1607).
- [WARNING] WRAPPER_BODY — PyRxCore/PyBrxBimObject.cpp:2081 vs PyRxCore/PyBrxBimObject.h:544
  Evidence: The `.def("getClassificationName", &PyBrxBimClassification::getClassificationName2, ...)` chain ends with `.staticmethod("getClassification")`, the name of the sibling `getClassification1`/`getClassification2` (PyRxCore/PyBrxBimObject.h:541-542), not `getClassificationName` (PyRxCore/PyBrxBimObject.h:544-545). Every other `.def(...).staticmethod(...)` in this chain (PyRxCore/PyBrxBimObject.cpp:2055-2119) repeats its own `.def` name.
  Proposed fix: Change to `.staticmethod("getClassificationName")`.
- [BLOCKER] SIG_DEF_VS_CPP — PyRxCore/PyBrxBimObject.cpp:2103 vs PyRxCore/PyBrxBimObject.h:567
  Evidence: .def `DS.SARGS({ "name: str", "db: PyDb.Database" })` and pyi (pyrx/PyBrxBim.pyi:277) say `getAllClassifiedAs(name: str, db)`. The wrapper (PyRxCore/PyBrxBimObject.h:567, body PyRxCore/PyBrxBimObject.cpp:2365) takes `const BimApi::BimElementType objectType` and calls the enum overload at M:\Dev\ArxSdk\BRXSDK_PYRX_V27_1_05\inc\BrxSpecific\bim\BuildingElements.h:1629. The string variant is the separate `getAllClassifiedAsName` binding (PyRxCore/PyBrxBimObject.cpp:2105, body :2372, SDK :1630).
  Proposed fix: Change the DS.SARGS and pyi signature to `objectType: PyBrxBim.BimElementType`.
- [WARNING] SIG_PYI_VS_DEF — pyrx/PyBrxBim.pyi:250 vs PyRxCore/PyBrxBimObject.h:526
  Evidence: pyi says `classifyAs(database: PyDb.database, ...)` (pyrx/PyBrxBim.pyi:250) and `isClassifiedAs(database: PyDb.database, ...)` (pyrx/PyBrxBim.pyi:337); the hand-entered overload doc strings repeat the lowercase type (PyRxCore/PyBrxBimObject.cpp:2021 and :2027). The wrappers take `PyDbDatabase` (PyRxCore/PyBrxBimObject.h:526 and :534; bodies PyRxCore/PyBrxBimObject.cpp:2178 and :2216), and `pyrx/PyDb.pyi:6837` declares only `class Database` — no `database` alias exists.
  Proposed fix: Use `PyDb.Database` in both DS overload strings and regenerate the pyi.
- [WARNING] SIG_PYI_VS_DEF — pyrx/PyBrxBim.pyi:355 vs PyRxCore/PyBrxBimObject.h:518
  Evidence: pyi and DS.SARGS (PyRxCore/PyBrxBimObject.cpp:2056) name the second parameter of `setName` `description: str`. The wrapper parameter is `szName` (PyRxCore/PyBrxBimObject.h:518, body PyRxCore/PyBrxBimObject.cpp:2143) and the SDK parameter is `szName` (M:\Dev\ArxSdk\BRXSDK_PYRX_V27_1_05\inc\BrxSpecific\bim\BuildingElements.h:1587); `description` is the `setDescription` parameter name (PyRxCore/PyBrxBimObject.cpp:2058). Parameters are positional-only, so this is doc-only drift.
  Proposed fix: Rename the DS.SARGS second entry to `name: str` (or `szName: str`) and regenerate the pyi.
- [INFO] TEST_GAP — PyRxCore/PyBrxBimObject.cpp:2053 vs AI/Data/classes_without_tests.json:592
  Evidence: `BimClassification` is listed in `classes_without_tests.json`; no test coverage was found for this class. Context only — not a defect by itself.
  Proposed fix: Add tests for the bound methods in a later pass; do not change bindings on this basis.

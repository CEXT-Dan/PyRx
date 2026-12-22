---
module: PyBrxBim
class: BimBuilding
verdict: FINDINGS
pyi: pyrx/PyBrxBim.pyi:185
binding: PyRxCore/PyBrxBimObject.cpp:504
---
## Findings
- [BLOCKER] WRAPPER_BODY — PyRxCore/PyBrxBimObject.cpp:535 (binding `allStringStoriesFromDb` -> `allStringStoriesFromDb1`) vs PyRxCore/PyBrxBimObject.cpp:645-653 (wrapper body) and pyrx/PyBrxBim.pyi:197
  Evidence: pyi says `allStringStoriesFromDb(db) -> list[str]`; wrapper declares `BimApi::BimStories stories`, calls the `BimStories` SDK overload `BrxBimBuilding::allStories(stories, database.impObj())` (SDK `M:\Dev\ArxSdk\BRXSDK_PYRX_V27_1_05\inc\BrxSpecific\bim\BuildingElements.h:489`, not the `AcStringArray` overload at `:490`), and appends `PyBrxBimStory{ story }`. This is a copy of `allObjectStoriesFromDb1` (PyRxCore/PyBrxBimObject.cpp:623-631), so the 1-arg `allStringStoriesFromDb` returns `BimStory` objects, not strings. The correct pattern is `allStringStories` (PyRxCore/PyBrxBimObject.cpp:748-755) and `allStringStoriesFromDb2` (PyRxCore/PyBrxBimObject.cpp:657-665), which use `AcStringArray` + `wstr_to_utf8`.
  Proposed fix: in `allStringStoriesFromDb1`, use `AcStringArray stories`, call the `AcStringArray` overload, and append `wstr_to_utf8(story)`.
- [WARNING] OVERLOAD — PyRxCore/PyBrxBimObject.cpp:534 and PyRxCore/PyBrxBimObject.cpp:536 (2-arg `*FromDb2` bindings) vs pyrx/PyBrxBim.pyi:192 and pyrx/PyBrxBim.pyi:197
  Evidence: pyi lists only the 1-arg static overloads `allObjectStoriesFromDb(db) -> list[BimStory]` and `allStringStoriesFromDb(db) -> list[str]`; the binding exposes a second overload of each taking `(db, building)`, backed by required-`building` wrappers PyRxCore/PyBrxBimObject.h:183-185 / PyRxCore/PyBrxBimObject.cpp:634 and PyRxCore/PyBrxBimObject.cpp:657. The 2-arg overload set is invisible to type checkers.
  Proposed fix: add `@overload` entries `allObjectStoriesFromDb(db: PyDb.Database, building: str) -> list[PyBrxBim.BimStory]` and `allStringStoriesFromDb(db: PyDb.Database, building: str) -> list[str]` to the `.pyi`.
- [WARNING] DEFAULT — PyRxCore/PyBrxBimObject.cpp:534 and PyRxCore/PyBrxBimObject.cpp:536 (DS.SARGS doc strings) vs PyRxCore/PyBrxBimObject.h:183-185 and PyRxCore/PyBrxBimObject.cpp:634,657
  Evidence: `.def` doc strings claim `"building: str = ..."` (a default), but no `arg("building") = ...` default is supplied and the wrapper functions take a required `const std::string& building`; the SDK default `building = nullptr` (`M:\Dev\ArxSdk\BRXSDK_PYRX_V27_1_05\inc\BrxSpecific\bim\BuildingElements.h:489-490`) is dropped (the 1-arg overloads at PyRxCore/PyBrxBimObject.cpp:532,535 cover the no-building case). The doc string misstates callability of the 2-arg overload.
  Proposed fix: remove `= ...` from the two DS.SARGS strings, or give the 2-arg wrappers a real default and drop the separate 1-arg overloads.
- [WARNING] SIG_PYI_VS_DEF — PyRxCore/PyBrxBimObject.cpp:532 and PyRxCore/PyBrxBimObject.cpp:535 (1-arg `*FromDb1` bindings) vs pyrx/PyBrxBim.pyi:192 and pyrx/PyBrxBim.pyi:197
  Evidence: pyi declares both 1-arg overloads `@staticmethod` (no `self`); the `.def` uses `DS.ARGS(...)`, which prefixes the doc-string signature with `self` (PyRxCore/PyDocString.cpp:18-21), unlike the `DS.SARGS(...)` used for the 2-arg overloads at PyRxCore/PyBrxBimObject.cpp:534,536. The `*FromDb1` functions are static (PyRxCore/PyBrxBimObject.h:182,184).
  Proposed fix: use `DS.SARGS({ "db: PyDb.Database" })` for the 1-arg `allObjectStoriesFromDb` / `allStringStoriesFromDb` bindings.
- [INFO] TEST_GAP — AI/Data/classes_without_tests.json:588 (BimBuilding listed as untested) vs PyRxCore/PyBrxBimObject.cpp:504 (binding chain)
  Evidence: `BimBuilding` appears in `classes_without_tests.json`; no CAD test covers this class, including the defective `allStringStoriesFromDb` above.
  Proposed fix: add a CAD test exercising `allStringStoriesFromDb(db)` (and the 2-arg overloads).

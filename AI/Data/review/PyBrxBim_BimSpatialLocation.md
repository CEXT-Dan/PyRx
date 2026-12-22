---
module: PyBrxBim
class: BimSpatialLocation
verdict: FINDINGS
pyi: pyrx/PyBrxBim.pyi:813
binding: PyRxCore/PyBrxBimObject.cpp:144
---
## Findings
- [BLOCKER] SIG_DEF_VS_CPP — PyRxCore/PyBrxBimObject.cpp:160 (binding `assignedObjects`) vs PyRxCore/PyBrxBimObject.h:87 / PyRxCore/PyBrxBimObject.cpp:259-264 (wrapper) and M:\Dev\ArxSdk\BRXSDK_PYRX_V27_1_05\inc\BrxSpecific\bim\BuildingElements.h:281 (SDK)
  Evidence: pyi says `assignedObjects(self, id: PyDb.ObjectId, /) -> list` at pyrx/PyBrxBim.pyi:817 and the binding doc string repeats `DS.ARGS({ "id: PyDb.ObjectId" })` at PyRxCore/PyBrxBimObject.cpp:160, but the wrapper takes `const PyDbDatabase& database` (PyRxCore/PyBrxBimObject.h:87) and forwards `database.impObj()` as the `const AcDbDatabase*` argument to the SDK `assignedObjects(AcDbObjectIdArray& ids, const AcDbDatabase* database)` at M:\Dev\ArxSdk\BRXSDK_PYRX_V27_1_05\inc\BrxSpecific\bim\BuildingElements.h:281. Passing an `ObjectId` as documented fails overload/type conversion; the parameter is a database, not an object id. The sibling `BimStory.assignedObjects` uses `db: PyDb.Database` at pyrx/PyBrxBim.pyi:849 / PyRxCore/PyBrxBimObject.cpp:316.
  Proposed fix: change the pyi to `assignedObjects(self, db: PyDb.Database, /) -> list` and the binding to `DS.ARGS({ "db: PyDb.Database" })`.
- [BLOCKER] SIG_PYI_VS_DEF — pyrx/PyBrxBim.pyi:835 (`setLongName`) vs PyRxCore/PyBrxBimObject.cpp:155 (binding, no `DS.ARGS`) and PyRxCore/PyBrxBimObject.h:82 / PyRxCore/PyBrxBimObject.cpp:234-237 (wrapper) / M:\Dev\ArxSdk\BRXSDK_PYRX_V27_1_05\inc\BrxSpecific\bim\BuildingElements.h:270 (SDK)
  Evidence: pyi declares `setLongName(self, /) -> None` with no parameter, but the wrapper takes `const std::string& szLongName` and forwards `AsWStr(szLongName)` to the SDK `setLongName(const ACHAR* szLongName)`. The binding at PyRxCore/PyBrxBimObject.cpp:155 supplies no `DS.ARGS` at all, so the required string argument is undocumented in both the stub and the doc string (unlike `setName`/`setDescription` at PyRxCore/PyBrxBimObject.cpp:151,153 and the sibling `BimStory.setLongName(name: str)` at pyrx/PyBrxBim.pyi:874 / PyRxCore/PyBrxBimObject.cpp:313).
  Proposed fix: change the pyi to `setLongName(self, name: str, /) -> None` and bind with `DS.ARGS({ "name: str" })`.
- [INFO] TEST_GAP — AI/Data/classes_without_tests.json:642-645 vs PyRxCore/PyBrxBimObject.cpp:144 (binding chain)
  Evidence: `BimSpatialLocation` is listed in `classes_without_tests.json` and has no entry in `tested_classes.json`; no CAD test covers this class, including the defective `assignedObjects`/`setLongName` signatures above.
  Proposed fix: add a CAD test exercising `assignedObjects(db)`, `setLongName(name)`, and the other bound methods.

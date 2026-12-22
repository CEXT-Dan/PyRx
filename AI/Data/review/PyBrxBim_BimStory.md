---
module: PyBrxBim
class: BimStory
verdict: FINDINGS
pyi: pyrx/PyBrxBim.pyi:841
binding: PyRxCore/PyBrxBimObject.cpp:306
---
## Findings
- [WARNING] SIG_PYI_VS_DEF — PyRxCore/PyBrxBimObject.cpp:325 (binding `getStory`) vs pyrx/PyBrxBim.pyi:867-868 and PyRxCore/PyBrxBimObject.h:130
  Evidence: pyi declares `@staticmethod def getStory(db: PyDb.Database, buildingName: str, storyName: str, /) -> BimStory` with no `self`, and the wrapper is static (PyRxCore/PyBrxBimObject.h:130); the `.def` at PyRxCore/PyBrxBimObject.cpp:325 uses `DS.ARGS(...)` (plus `.staticmethod("getStory")`) instead of `DS.SARGS(...)` used by the other statics at PyRxCore/PyBrxBimObject.cpp:323-324,326-330. `DS.ARGS` prefixes the doc-string signature with `self` (PyRxCore/PyDocString.cpp:18-21), so the generated doc string reads `(self, db: PyDb.Database, buildingName: str, storyName: str)` for a static method. The wrapper body at PyRxCore/PyBrxBimObject.cpp:423-428 correctly calls the static SDK `BrxBimStory::getStory(BrxBimStory&, const AcDbDatabase*, const ACHAR*, const ACHAR*)` (M:\Dev\ArxSdk\BRXSDK_PYRX_V27_1_05\inc\BrxSpecific\bim\BuildingElements.h:381) in order.
  Proposed fix: change `DS.ARGS` to `DS.SARGS` on the `getStory` `.def` at PyRxCore/PyBrxBimObject.cpp:325.
- [INFO] TEST_GAP — PyRxCore/PyBrxBimObject.cpp:306 (binding side) vs AI/Data/classes_without_tests.json:646-649 (C++/SDK side)
  Evidence: `BimStory` is listed in `AI/Data/classes_without_tests.json:646-649` and has no entry in `AI/Data/tested_classes.json`; context only, not a defect by itself. The binding otherwise matches: the 23 `.def`s at PyRxCore/PyBrxBimObject.cpp:308-330 match the declarations at pyrx/PyBrxBim.pyi:845-876 and PyRxCore/PyBrxBimObject.h:111-137, and the wrapper bodies at PyRxCore/PyBrxBimObject.cpp:354-497 forward in SDK order (including `BimApi::BimStories` for `allStories` vs `AcStringArray` for `allStoryNames` at PyRxCore/PyBrxBimObject.cpp:437-457 vs M:\Dev\ArxSdk\BRXSDK_PYRX_V27_1_05\inc\BrxSpecific\bim\BuildingElements.h:387-388).
  Proposed fix: add a CAD test exercising `BimStory` (e.g. `createNewStory`/`getStory`/`allStories`/`allStoryNames`/`assignedStory`, plus `isNull`/`setNull`, `name`/`setName`, `elevation`/`setElevation`, and `getBuilding`).

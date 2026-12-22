---
module: PySm
class: ProjectPointLocations
verdict: FINDINGS
pyi: pyrx/PySm.pyi:218
binding: PyRxCore/PySmSheetSetMgr.cpp:1545
---
## Findings
- [WARNING] MISSING_BINDING — PyRxCore/PySmSheetSetMgr.cpp:1545 (binding side) vs PyRxCore/PySmSheetSetMgr.h:540 (C++/SDK side)
  Evidence: The `class_<PySmProjectPointLocations>` chain at PyRxCore/PySmSheetSetMgr.cpp:1545-1552 binds only `init<>`, `getLocation`, `removeLocation`, `addNewLocation`, `cast`, and `className`, and pyrx/PySm.pyi:218-229 likewise omits the method. C++ declares `boost::python::list getProjectPointLocations() const` at PyRxCore/PySmSheetSetMgr.h:540, implemented at PyRxCore/PySmSheetSetMgr.cpp:1591-1599 via `PySmProjectPointLocationsImpl::GetProjectPointLocations()` at PyRxCore/PySmSheetSetMgrImpl.cpp:1450-1459, which enumerates the SDK `IAcSmProjectPointLocations::GetEnumerator` at M:\Dev\ArxSdk\ARX2005\samples\misc\SheetSet\AcSmComponents16.h:839-840. The other bound methods were verified to match: `getLocation` (PyRxCore/PySmSheetSetMgr.cpp:1547,1570-1573 vs PyRxCore/PySmSheetSetMgrImpl.cpp:1425-1430 vs AcSmComponents16.h:827-829), `removeLocation` (PyRxCore/PySmSheetSetMgr.cpp:1548,1575-1578 vs PyRxCore/PySmSheetSetMgrImpl.cpp:1433-1435 vs AcSmComponents16.h:830-831), `addNewLocation` (PyRxCore/PySmSheetSetMgr.cpp:1549,1580-1589 vs PyRxCore/PySmSheetSetMgrImpl.cpp:1438-1448 vs AcSmComponents16.h:832-838, argument order `name, url, folder, username, password` preserved), `cast`/`className` (PyRxCore/PySmSheetSetMgr.cpp:1550-1551,1601-1609 vs PyRxCore/PySmSheetSetMgr.h:542-543), with `DS.ARGS` names matching the `.pyi`.
  Proposed fix: Add `.def("getProjectPointLocations", &PySmProjectPointLocations::getProjectPointLocations, DS.ARGS())` to the chain at PyRxCore/PySmSheetSetMgr.cpp:1545-1552 and regenerate/add `def getProjectPointLocations(self, /) -> list[ProjectPointLocation]: ...` to pyrx/PySm.pyi:218-229.
- [INFO] TEST_GAP — PyRxCore/PySmSheetSetMgr.cpp:1545 (binding side) vs AI/Data/classes_without_tests.json:2354-2357 (C++/SDK side)
  Evidence: `PySm.ProjectPointLocations` is listed in `AI/Data/classes_without_tests.json` at AI/Data/classes_without_tests.json:2354-2357 and has no entry in `AI/Data/tested_classes.json`; context only, not a defect by itself.
  Proposed fix: Add a CAD test exercising `getLocation`, `removeLocation`, `addNewLocation`, `cast`, and `className` at PyRxCore/PySmSheetSetMgr.cpp:1545-1552 (and `getProjectPointLocations` once bound).

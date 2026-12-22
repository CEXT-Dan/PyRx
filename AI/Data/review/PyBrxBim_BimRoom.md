---
module: PyBrxBim
class: BimRoom
verdict: FINDINGS
pyi: pyrx/PyBrxBim.pyi:620
binding: PyRxCore/PyBrxBimObject.cpp:806
---
## Findings
- [BLOCKER] WRAPPER_BODY — PyRxCore/PyBrxBimObject.cpp:837 (binding side) vs PyRxCore/PyBrxBimObject.cpp:1055-1057 (C++/SDK side)
  Evidence: `.def("setRoomDepartment", &PyBrxBimRoom::setRoomDepartment, DS.ARGS({ "val: str" }))` at PyRxCore/PyBrxBimObject.cpp:837 matches `setRoomDepartment(self, val: str, /)` at pyrx/PyBrxBim.pyi:723 and the header declaration at PyRxCore/PyBrxBimObject.h:233, but the wrapper body at PyRxCore/PyBrxBimObject.cpp:1055-1057 calls `impObj()->setRoomRepresentation(AsWStr(department))` instead of `setRoomDepartment`. The SDK declares both separately: `setRoomRepresentation(const ACHAR* representation)` at M:\Dev\ArxSdk\BRXSDK_PYRX_V27_1_05\inc\BrxSpecific\bim\BuildingElements.h:611 and `setRoomDepartment(const ACHAR* department)` at M:\Dev\ArxSdk\BRXSDK_PYRX_V27_1_05\inc\BrxSpecific\bim\BuildingElements.h:616. Calling `setRoomDepartment` therefore overwrites the representation and leaves the department unchanged.
  Proposed fix: Change PyRxCore/PyBrxBimObject.cpp:1057 to `PyThrowBadBim(impObj()->setRoomDepartment(AsWStr(department)));`.
- [BLOCKER] WRAPPER_BODY — PyRxCore/PyBrxBimObject.cpp:875 (binding side) vs PyRxCore/PyBrxBimObject.cpp:1274-1279 (C++/SDK side)
  Evidence: `.def("getRoomDepartmentS", &PyBrxBimRoom::getRoomDepartmentS, DS.SARGS({ "id: PyDb.ObjectId" }))` at PyRxCore/PyBrxBimObject.cpp:875 matches `getRoomDepartmentS(id: PyDb.ObjectId, /) -> str` at pyrx/PyBrxBim.pyi:688-690 and the header declaration at PyRxCore/PyBrxBimObject.h:276, but the wrapper body at PyRxCore/PyBrxBimObject.cpp:1274-1279 calls `BrxBimRoom::getRoomRepresentation(id.m_id, department)` instead of `getRoomDepartment`. The SDK declares both separately: `getRoomRepresentation(const AcDbObjectId& id, AcString& representation)` at M:\Dev\ArxSdk\BRXSDK_PYRX_V27_1_05\inc\BrxSpecific\bim\BuildingElements.h:725 and `getRoomDepartment(const AcDbObjectId& id, AcString& department)` at M:\Dev\ArxSdk\BRXSDK_PYRX_V27_1_05\inc\BrxSpecific\bim\BuildingElements.h:730. `getRoomDepartmentS` therefore returns the room representation, not the department.
  Proposed fix: Change PyRxCore/PyBrxBimObject.cpp:1277 to `PyThrowBadBim(BrxBimRoom::getRoomDepartment(id.m_id, department));`.
- [INFO] TEST_GAP — PyRxCore/PyBrxBimObject.cpp:806 (binding side) vs AI/Data/classes_without_tests.json:634-637 (C++/SDK side)
  Evidence: `BimRoom` is listed in `AI/Data/classes_without_tests.json:634-637` and has no entry in `AI/Data/tested_classes.json`; context only, not a defect by itself. Apart from the two `WRAPPER_BODY` findings above, the `class_<PyBrxBimRoom>` chain at PyRxCore/PyBrxBimObject.cpp:806-879 matches the `.pyi` slice at pyrx/PyBrxBim.pyi:620-742 and the header at PyRxCore/PyBrxBimObject.h:196-284, including the six `getAllRoomsS` overloads (`getAllRooms1`-`getAllRooms6` at PyRxCore/PyBrxBimObject.cpp:854-859, 1147-1187) against the SDK `getAllRooms` overloads at M:\Dev\ArxSdk\BRXSDK_PYRX_V27_1_05\inc\BrxSpecific\bim\BuildingElements.h:664-666, with no properties or defaults in this class's own chain.
  Proposed fix: Add a CAD test exercising `BimRoom` department/representation round-trips (`setRoomDepartment`/`getRoomDepartment` and `setRoomDepartmentS`/`getRoomDepartmentS`) plus `getAllRoomsS` overloads.

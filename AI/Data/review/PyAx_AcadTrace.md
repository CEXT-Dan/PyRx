---
module: PyAx
class: AcadTrace
verdict: FINDINGS
pyi: pyrx/PyAx.pyi:6413
binding: PyRxCore/PyAcadEntity.cpp:4394
---
## Findings
- [WARNING] MISSING_BINDING — PyRxCore/PyAcadEntity.cpp:4394 (binding side) vs PyRxCore/PyAcadEntity.h:1110 (C++/SDK side)
  Evidence: The `class_<...>` chain at PyRxCore/PyAcadEntity.cpp:4394-4403 has no `.def` for `coordinate` and pyrx/PyAx.pyi:6413-6429 has no corresponding method, but the wrapper declares `AcGePoint3d coordinate(int index) const` at PyRxCore/PyAcadEntity.h:1110, implements it at PyRxCore/PyAcadEntity.cpp:4441-4444 via `GetCoordinate(index)` at PyRxCore/PyAcadEntityImpl.cpp:4439-4446, and the SDK declares `get_Coordinate(int Index, VARIANT *pVal)` at M:\Dev\ArxSdk\ARX2002\inc\acad15.h:42075-42077. Sibling classes bind the same accessor, e.g. `PyAcadLeader::coordinate` at PyRxCore/PyAcadEntity.cpp:2577.
  Proposed fix: Bind `coordinate` in the chain as `.def("coordinate", &PyAcadTrace::coordinate, DS.ARGS({ "index:int" }))` and add `def coordinate(self, index: int, /) -> PyGe.Point3d: ...` to pyrx/PyAx.pyi.
- [WARNING] MISSING_BINDING — PyRxCore/PyAcadEntity.cpp:4394 (binding side) vs PyRxCore/PyAcadEntity.h:1111 (C++/SDK side)
  Evidence: The `class_<...>` chain at PyRxCore/PyAcadEntity.cpp:4394-4403 has no `.def` for `setCoordinate` and pyrx/PyAx.pyi:6413-6429 has no corresponding method, but the wrapper declares `void setCoordinate(int index, const AcGePoint3d& val) const` at PyRxCore/PyAcadEntity.h:1111, implements it at PyRxCore/PyAcadEntity.cpp:4446-4449 via `SetCoordinate(index, val)` at PyRxCore/PyAcadEntityImpl.cpp:4448-4453, and the SDK declares `put_Coordinate(int Index, VARIANT newVal)` at M:\Dev\ArxSdk\ARX2002\inc\acad15.h:42079-42081. Sibling classes bind the same accessor, e.g. `PyAcadLeader::setCoordinate` at PyRxCore/PyAcadEntity.cpp:2578.
  Proposed fix: Bind `setCoordinate` in the chain as `.def("setCoordinate", &PyAcadTrace::setCoordinate, DS.ARGS({ "index:int", "point:PyGe.Point3d" }))` and add `def setCoordinate(self, index: int, point: PyGe.Point3d, /) -> None: ...` to pyrx/PyAx.pyi.
- [INFO] TEST_GAP — PyRxCore/PyAcadEntity.cpp:4394 (binding side) vs AI/Data/classes_without_tests.json:366-369 (C++/SDK side)
  Evidence: `PyAx.AcadTrace` is listed in AI/Data/classes_without_tests.json:366-369 and has no entry in AI/Data/tested_classes.json; context only, not a defect by itself.
  Proposed fix: Add a CAD test exercising `coordinates`/`setCoordinates`, `normal`/`setNormal`, `thickness`/`setThickness`, `cast`, and `className`.

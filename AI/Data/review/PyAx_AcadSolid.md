---
module: PyAx
class: AcadSolid
verdict: FINDINGS
pyi: pyrx/PyAx.pyi:5659
binding: PyRxCore/PyAcadEntity.cpp:3628
---
## Findings
- [WARNING] MISSING_BINDING — PyRxCore/PyAcadEntity.cpp:3628 (binding side) vs PyRxCore/PyAcadEntity.h:934 (C++/SDK side)
  Evidence: The `class_<...>` chain at PyRxCore/PyAcadEntity.cpp:3628-3637 and the pyi slice at pyrx/PyAx.pyi:5659-5675 bind only `coordinates`, `setCoordinates`, `normal`, `setNormal`, `thickness`, `setThickness`, `cast`, and `className`; neither has `coordinate` or `setCoordinate`. The wrapper already declares `PyAcadSolid::coordinate(int)` and `PyAcadSolid::setCoordinate(int, const AcGePoint3d&)` at PyRxCore/PyAcadEntity.h:934-935, implemented at PyRxCore/PyAcadEntity.cpp:3675-3683 forwarding to `PyIAcadSolidImpl::GetCoordinate`/`SetCoordinate` at PyRxCore/PyAcadEntityImpl.h:810-811 and PyRxCore/PyAcadEntityImpl.cpp:3630-3644, which call SDK `IAcadSolid::get_Coordinate(int, VARIANT*)`/`put_Coordinate(int, VARIANT)` at M:\Dev\ArxSdk\BRXSDK18\inc-win32\ax_bricscaddb.h:37431-37437. All eight bound methods otherwise match across pyi, `.def`/`DS.ARGS` (PyRxCore/PyAcadEntity.cpp:3629-3636), wrapper bodies (PyRxCore/PyAcadEntity.cpp:3645-3693), Impl bodies (PyRxCore/PyAcadEntityImpl.cpp:3586-3628), and the SDK `get_/put_Coordinates`/`get_/put_Normal`/`get_/put_Thickness` declarations at M:\Dev\ArxSdk\BRXSDK18\inc-win32\ax_bricscaddb.h:37413-37429, with no swapped arguments, wrong receivers, or `DS.ARGS` drift.
  Proposed fix: Bind the existing wrappers in `makePyAcadSolidWrapper` as `.def("coordinate", &PyAcadSolid::coordinate, DS.ARGS({ "index:int" }))` and `.def("setCoordinate", &PyAcadSolid::setCoordinate, DS.ARGS({ "index:int", "point:PyGe.Point3d" }))`, mirroring `Acad3DFace` at PyRxCore/PyAcadEntity.cpp:824-825, and regenerate the pyi as `def coordinate(self, index: int, /) -> PyGe.Point3d: ...` and `def setCoordinate(self, index: int, point: PyGe.Point3d, /) -> None: ...`.
- [INFO] TEST_GAP — PyRxCore/PyAcadEntity.cpp:3628 (binding side) vs AI/Data/classes_without_tests.json:326-329 (C++/SDK side)
  Evidence: `AcadSolid` is listed in `AI/Data/classes_without_tests.json:326-329` and has no entry in `AI/Data/tested_classes.json`; context only, not a defect by itself.
  Proposed fix: Add a CAD test exercising `coordinates`/`setCoordinates`, `normal`/`setNormal`, and `thickness`/`setThickness` (and `coordinate`/`setCoordinate` once bound).

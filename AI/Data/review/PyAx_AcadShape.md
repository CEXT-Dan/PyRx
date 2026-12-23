---
module: PyAx
class: AcadShape
verdict: FINDINGS
pyi: pyrx/PyAx.pyi:5631
binding: PyRxCore/PyAcadEntity.cpp:3498
---
## Findings
- [INFO] TEST_GAP — PyRxCore/PyAcadEntity.cpp:3498 (binding side) vs AI/Data/classes_without_tests.json:322-325 (C++/SDK side)
  Evidence: `PyAx.AcadShape` is listed in `AI/Data/classes_without_tests.json:322-325` and has no entry in `AI/Data/tested_classes.json`; context only, not a defect by itself. Apart from this gap, the binding matches across layers: `class_<PyAcadShape, bases<PyAcadEntity>>("AcadShape", boost::python::no_init)` at PyRxCore/PyAcadEntity.cpp:3498 matches the non-instantiable `__init__` at pyrx/PyAx.pyi:5632-5636; all 18 `.def` bindings at PyRxCore/PyAcadEntity.cpp:3499-3516 match the 18 methods at pyrx/PyAx.pyi:5638-5657 as a set, including names, arity, and `DS.ARGS` arg names/types (`point:PyGe.Point3d`, `shape_name:str`, `height_value:float`, `angle:float`, `factor:float`, `vector:PyGe.Vector3d`, `thickness_value:float`, `other_object: PyAx.AcadObject`), with no overloads or defaults; each wrapper in PyRxCore/PyAcadEntity.h:894-912 / PyRxCore/PyAcadEntity.cpp:3525-3613 forwards to the matching `PyIAcadShapeImpl` getter/setter at PyRxCore/PyAcadEntityImpl.cpp:3466-3568, which calls the corresponding SDK `IAcadShape` `get_`/`put_` property at M:\Dev\ArxSdk\ARX2022\inc-x64\axdb.h:39089-39135; static `cast` and `className` (returning `"AcadShape"` at PyRxCore/PyAcadEntity.cpp:3610-3613) are bound with `.staticmethod` at PyRxCore/PyAcadEntity.cpp:3515-3516.
  Proposed fix: Add a CAD test exercising the getters/setters (`insertionPoint`/`setInsertionPoint`, `name`/`setName`, `height`/`setHeight`, `rotation`/`setRotation`, `scaleFactor`/`setScaleFactor`, `obliqueAngle`/`setObliqueAngle`, `normal`/`setNormal`, `thickness`/`setThickness`), static `cast`, and static `className()`.

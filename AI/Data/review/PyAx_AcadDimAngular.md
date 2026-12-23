---
module: PyAx
class: AcadDimAngular
verdict: FINDINGS
pyi: pyrx/PyAx.pyi:2643
binding: PyRxCore/PyAcadDimension.cpp:1210
---
## Findings
- [WARNING] SIG_DEF_VS_CPP — PyRxCore/PyAcadDimension.cpp:1212 vs PyRxCore/PyAcadDimension.h:243
  Evidence: All four point setters use the nonexistent type `PyGe.GePoint3d` in both user-facing layers: `.def` DS.ARGS at PyRxCore/PyAcadDimension.cpp:1212, :1214, :1216, :1218 (`setExtLine1StartPoint`, `setExtLine1EndPoint`, `setExtLine2StartPoint`, `setExtLine2EndPoint`) and pyi at pyrx/PyAx.pyi:2708, :2710, :2712, :2714. C++ takes `const AcGePoint3d&` at PyRxCore/PyAcadDimension.h:243, :245, :247, :249 (wrapper bodies PyRxCore/PyAcadDimension.cpp:1305, :1315, :1325, :1335 forwarding to `PyIAcadDimAngularImpl`, which converts via `AcGePoint3dToVariant` at PyRxCore/PyAcadDimensionImpl.cpp:1231, :1247, :1263, :1279 for the SDK `VARIANT` `put_ExtLine*` properties at M:\Dev\ArxSdk\ARX2028\inc-x64\axdb.h:79662, :79668, :79674, :79680). `AcGePoint3d` is bound as Python name `"Point3d"` at PyRxCore/PyAcGe.cpp:1906 (class `Point3d` at pyrx/PyGe.pyi:3609; no `GePoint3d` class exists), and the getters in this same class return `PyGe.Point3d` at pyrx/PyAx.pyi:2672, :2674, :2676, :2678. Runtime Boost conversion is unaffected, so this is DS.ARGS/pyi-only drift.
  Proposed fix: Change the DS.ARGS annotations at PyRxCore/PyAcadDimension.cpp:1212, :1214, :1216, :1218 to `PyGe.Point3d` and regenerate/fix pyrx/PyAx.pyi:2708, :2710, :2712, :2714 to `PyGe.Point3d`.
- [INFO] TEST_GAP — PyRxCore/PyAcadDimension.cpp:1210 vs AI/Data/classes_without_tests.json:90
  Evidence: `PyAx.AcadDimAngular` is listed in AI/Data/classes_without_tests.json:90-93 and has no entry in AI/Data/tested_classes.json; context only, not a defect by itself. Apart from the finding above, the chain at PyRxCore/PyAcadDimension.cpp:1210-1291 matches pyrx/PyAx.pyi:2643-2734, the wrapper bodies at PyRxCore/PyAcadDimension.cpp:1300-1711 forward each method to the same-named `PyIAcadDimAngularImpl` call, and the impl at PyRxCore/PyAcadDimensionImpl.cpp:1219-1724 forwards each call to the matching SDK `get_`/`put_` property on `IAcadDimAngular` (M:\Dev\ArxSdk\ARX2028\inc-x64\axdb.h:79659-79894); `measurement` is correctly read-only.
  Proposed fix: Add a CAD test exercising the `AcadDimAngular` getters/setters (e.g. via `addDimAngular`) and record the class in `AI/Data/tested_classes.json`.

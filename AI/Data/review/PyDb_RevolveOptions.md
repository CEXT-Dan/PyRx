---
module: PyDb
class: RevolveOptions
verdict: FINDINGS
pyi: pyrx/PyDb.pyi:25671
binding: PyRxCore/PyDb3dSolid.cpp:713
---
## Findings
- [INFO] TEST_GAP — PyRxCore/PyDb3dSolid.cpp:713 (binding side) vs AI/Data/classes_without_tests.json:1642-1645 (C++/SDK side)
  Evidence: `PyDb.RevolveOptions` is listed in `classes_without_tests.json` at AI/Data/classes_without_tests.json:1642-1645 and has no entry in `tested_classes.json`; context only, not a defect by itself. The binding itself matches across layers: `init<>` at PyRxCore/PyDb3dSolid.cpp:714 matches `__init__(self, /)` at pyrx/PyDb.pyi:25672 and `PyDbRevolveOptions()` at PyRxCore/PyDb3dSolid.h:149; `draftAngle`/`setDraftAngle`, `twistAngle`/`setTwistAngle`, and `closeToAxis`/`setCloseToAxis` at PyRxCore/PyDb3dSolid.cpp:715-720 match pyrx/PyDb.pyi:25694-25725 and the header declarations at PyRxCore/PyDb3dSolid.h:152-157, with wrapper bodies at PyRxCore/PyDb3dSolid.cpp:736-764 forwarding each argument to the same-named SDK method (e.g. `impObj()->draftAngle()` at PyRxCore/PyDb3dSolid.cpp:738, `impObj()->setTwistAngle(ang)` at PyRxCore/PyDb3dSolid.cpp:753) and DS ids 8293-8298 assigned alphabetically by method name, so `twistAngle` (8298) and `setTwistAngle` (8297) at PyRxCore/PyDb3dSolid.cpp:717-718 are not swapped. `checkRevolveCurve` overloads at PyRxCore/PyDb3dSolid.cpp:721-722 match the single signature with `displayErrorMessages: bool = False` at pyrx/PyDb.pyi:25680-25687: `checkRevolveCurve1` at PyRxCore/PyDb3dSolid.cpp:766-769 delegates with `false`, and `checkRevolveCurve2` at PyRxCore/PyDb3dSolid.cpp:771-781 passes out-params in SDK order `closed, endPointsOnAxis, planar` (SDK `M:\Dev\ArxSdk\ARX2026\inc\dbRevolveOptions.h:52-55`) and returns `make_tuple(closed, endPointsOnAxis, planar)`.
  Proposed fix: Add a CAD test exercising `RevolveOptions()`, `draftAngle`/`setDraftAngle`, `twistAngle`/`setTwistAngle`, `closeToAxis`/`setCloseToAxis`, and `checkRevolveCurve` with and without `displayErrorMessages`.

---
module: PyEd
class: Util
verdict: FINDINGS
pyi: pyrx/PyEd.pyi:2700
binding: PyRxCore/EdCore.cpp:96
---
## Findings
- [BLOCKER] WRAPPER_BODY — PyRxCore/EdCore.cpp:108 (binding side) vs M:\Dev\ArxSdk\ARX2028\inc\acutads.h:40 (C++/SDK side)
  Evidence: pyi declares `angle(pt1: PyGe.Point3d, pt2: PyGe.Point3d) -> float` at pyrx/PyEd.pyi:2704, the `.def` binds `&Util::angle` with `pt1`, `pt2` at PyRxCore/EdCore.cpp:98, and the header declares `angle(const AcGePoint3d& pt1, const AcGePoint3d& pt2)` at PyRxCore/EdCore.h:24, but the wrapper body at PyRxCore/EdCore.cpp:108 calls `acutAngle(asDblArray(pt1), asDblArray(pt1))`, passing `pt1` twice and ignoring `pt2`. The SDK declares `acutAngle(const ads_point pt1, const ads_point pt2)` at M:\Dev\ArxSdk\ARX2028\inc\acutads.h:40, so the angle is always computed from a point to itself.
  Proposed fix: Change the second argument at PyRxCore/EdCore.cpp:108 to `asDblArray(pt2)`.
- [INFO] TEST_GAP — PyRxCore/EdCore.cpp:96 (binding side) vs AI/Data/classes_without_tests.json:1898-1901 (C++/SDK side)
  Evidence: `PyEd.Util` is listed in `classes_without_tests.json` and has no entry in `tested_classes.json`; context only, not a defect by itself.
  Proposed fix: Add a CAD test exercising `angle`, `cvUnit`, `distance`, `polar`, and `wcMatch` with distinct arguments (in particular `angle` with `pt1 != pt2`).

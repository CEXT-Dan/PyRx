---
module: PyEd
class: InputPoint
verdict: FINDINGS
pyi: pyrx/PyEd.pyi:2456
binding: PyRxCore/PyEdInput.cpp:245
---
## Findings
- [BLOCKER] SIG_PYI_VS_DEF — pyrx/PyEd.pyi:2463 (binding side) vs PyRxCore/PyEdInput.cpp:394-402 (C++/SDK side)
  Evidence: pyi says `alignmentPaths(self, /) -> list[PyGe.Curve]`, but no `PyGe.Curve` class exists in pyrx/PyGe.pyi. The wrapper body at PyRxCore/PyEdInput.cpp:399-400 appends `PyGeCurve3d(item)` for each `AcGeCurve3d*` from the SDK `AcEdInputPoint::alignmentPaths()` (M:\Dev\ArxSdk\ARX2028\inc\acedinpt.h:315), and `PyGeCurve3d` is bound as `"Curve3d"` at PyRxCore/PyGeCurve3d.cpp:21, so the runtime elements are `PyGe.Curve3d`, not `PyGe.Curve`.
  Proposed fix: Change pyrx/PyEd.pyi:2463 to `-> list[PyGe.Curve3d]` (and the hand-entered `list[PyGe.Curve]` entry for `PyEd::InputPoint::alignmentPaths` in pyrx/doc_utils/resources/return_types.json:314-316), then regenerate the pyi.
- [WARNING] MISSING_BINDING — PyRxCore/PyEdInput.cpp:245-266 (binding side) vs M:\Dev\ArxSdk\ARX2028\inc\acedinpt.h:292,296 (C++/SDK side)
  Evidence: The `class_<PyEdInputPoint>` chain binds 20 of the 22 public `AcEdInputPoint` accessors and the wrapper class at PyRxCore/PyEdInput.h:110-134 declares no corresponding methods, but the SDK also declares `customOsnapModes()` (acedinpt.h:292) and `customOsnapOverrides()` (acedinpt.h:296), each returning `const AcArray<AcDbCustomOsnapMode*>&`. No `PyDbCustomOsnapMode` wrapper exists in PyRxCore, so both accessors are unreachable from Python.
  Proposed fix: Add a wrapper for `AcDbCustomOsnapMode`, then add `customOsnapModes`/`customOsnapOverrides` wrappers to `PyEdInputPoint` (PyRxCore/PyEdInput.h:110-134), bind them in the chain at PyRxCore/PyEdInput.cpp:245, and add matching entries to pyrx/PyEd.pyi.
- [INFO] TEST_GAP — PyRxCore/PyEdInput.cpp:245 (binding side) vs AI/Data/classes_without_tests.json:1854-1857 (C++/SDK side)
  Evidence: `InputPoint` is listed in AI/Data/classes_without_tests.json:1854-1857 and has no entry in AI/Data/tested_classes.json (context only; not a defect by itself).
  Proposed fix: Add a dedicated CAD test exercising all 20 bound accessors from a monitor/filter callback.

---
module: PyGe
class: Tol
verdict: FINDINGS
pyi: pyrx/PyGe.pyi:4562
binding: PyRxCore/PyAcGe.cpp:441
---
## Findings
- [INFO] TEST_GAP — PyRxCore/PyAcGe.cpp:441 (binding side) vs AI/Data/classes_without_tests.json:2107-2109 (C++/SDK side)
  Evidence: `Tol` is listed in `classes_without_tests.json` and has no entry in `tested_classes.json`; context only, not a defect by itself. The binding itself matches across layers: `init<>` at PyRxCore/PyAcGe.cpp:442, `equalPoint`/`equalVector` at PyRxCore/PyAcGe.cpp:443-444, and `setEqualPoint`/`setEqualVector` at PyRxCore/PyAcGe.cpp:445-446 match `pyrx/PyGe.pyi:4563-4570` and the SDK `AcGeTol()` / `equalPoint()` / `equalVector()` / `setEqualPoint(double)` / `setEqualVector(double)` at M:\Dev\ArxSdk\ARX2027\inc\getol.h:65,69-75; `setGlobalTol` at PyRxCore/PyAcGe.cpp:447 and `current` at PyRxCore/PyAcGe.cpp:448 match the helpers `setGlobalTol`/`getTol` at PyRxCore/PyAcGe.cpp:428-436 (assigning to / returning `AcGeContext::gTol`, declared `static AcGeTol gTol` at M:\Dev\ArxSdk\ARX2027\inc\gegbl.h:36) and `pyrx/PyGe.pyi:4571-4572`.
  Proposed fix: Add a CAD test exercising `Tol()`, `equalPoint()`/`equalVector()`, `setEqualPoint()`/`setEqualVector()`, `Tol.current()`, and `Tol.setGlobalTol()`.

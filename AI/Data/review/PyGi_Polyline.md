---
module: PyGi
class: Polyline
verdict: FINDINGS
pyi: pyrx/PyGi.pyi:888
binding: PyRxCore/PyGiParameter.cpp:191
---
## Findings
- [BLOCKER] SIG_DEF_VS_CPP — PyRxCore/PyGiParameter.cpp:191 (and variant :193) vs PyRxCore/PyGiParameter.h:80-83
  Evidence: The two `bases<>` guards are swapped relative to the header and to the SDK. Under `_BRXTARGET270` the binding declares `bases<PyGiParameter>` (PyRxCore/PyGiParameter.cpp:191) but the C++ class derives from `PyRxObject` (PyRxCore/PyGiParameter.h:81) and the SDK `AcGiPolyline` derives from `AcRxObject` (M:\Dev\ArxSdk\BRXSDK_PYRX_V27_1_05\inc\AcGi\AcGiPolyline.h:12); in the `#else` branch the binding declares `bases<PyRxObject>` (PyRxCore/PyGiParameter.cpp:193) but the C++ class derives from `PyGiParameter` (PyRxCore/PyGiParameter.h:83) and the SDK `AcGiPolyline` derives from `AcGiParameter` (M:\Dev\ArxSdk\ARX2026\inc\acgi.h:1625). The delegating constructor follows the header, not the binding (PyRxCore/PyGiParameter.cpp:209 vs :211). The `.pyi` base `PyRx.RxObject` (pyrx/PyGi.pyi:886) matches the 270 header but contradicts the 270 binding, and matches the non-270 binding but contradicts the non-270 header — so `.pyi` == `.def` on non-270 builds still contradicts the C++ class.
  Proposed fix: Swap the two `bases<>` entries in `makePyGiPolylineWrapper` — `_BRXTARGET270` → `bases<PyRxObject>`, `#else` → `bases<PyGiParameter>` — to match PyRxCore/PyGiParameter.h:80-83, then regenerate `pyrx/PyGi.pyi` (expect `PyRx.RxObject` on 270 builds and `PyGi.Parameter` on non-270 builds).
- [INFO] TEST_GAP — PyRxCore/PyGiParameter.cpp:191 (binding side) vs AI/Data/classes_without_tests.json:2163 (C++/SDK side)
  Evidence: `PyGi` / `Polyline` is listed in AI/Data/classes_without_tests.json:2163-2165 and has no entry in AI/Data/tested_classes.json (the `Polyline` entry at AI/Data/tested_classes.json:393-397 is `PyDb`, a near-miss). The binding chain at PyRxCore/PyGiParameter.cpp:191-199 is therefore untested; context only, not a defect by itself.
  Proposed fix: Add a CAD test exercising `Polyline()` construction and the static `cast`/`className`/`desc` bindings, including the inherited-base behaviour on both `_BRXTARGET270` and non-270 builds.

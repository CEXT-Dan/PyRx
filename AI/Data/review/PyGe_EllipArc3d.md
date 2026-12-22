---
module: PyGe
class: EllipArc3d
verdict: FINDINGS
pyi: pyrx/PyGe.pyi:1999
binding: PyRxCore/PyGeCurve3d.cpp:1472
---
## Findings
- [BLOCKER] WRAPPER_BODY — PyRxCore/PyGeCurve3d.cpp:1513 (binding side) vs M:\Dev\ArxSdk\ARX2028\inc\geell3d.h:33 (C++/SDK side)
  Evidence: `.def("className", &PyGeEllipArc3d::className, ...)` at PyRxCore/PyGeCurve3d.cpp:1513 calls the wrapper at PyRxCore/PyGeCurve3d.cpp:1747-1750, which returns `"AcGeCompositeCurve3d"`; the SDK class is `AcGeEllipArc3d` (also `M:\Dev\ArxSdk\BRXSDK_PYRX_V27_1_05\inc\AcGe\AcGeEllipArc3d.h:11`). The returned string is the one from the preceding `PyGeCompositeCurve3d::className()` at PyRxCore/PyGeCurve3d.cpp:1411-1413 — a copy-paste error. The `.pyi` signature at pyrx/PyGe.pyi:2049-2050 (`-> str`) does not expose the wrong value.
  Proposed fix: Return `"AcGeEllipArc3d"` from `PyGeEllipArc3d::className()`.
- [WARNING] OVERLOAD — PyRxCore/PyGeCurve3d.cpp:1474 (binding side) vs pyrx/PyGe.pyi:2006 (C++/SDK side)
  Evidence: The `CircArc3d` constructor overload is unconditionally advertised in the `.pyi` (`def __init__(self, carc: PyGe.CircArc3d, /)` at pyrx/PyGe.pyi:2006-2010), but the binding is excluded under `#if !defined(_BRXTARGET270)` at PyRxCore/PyGeCurve3d.cpp:1474-1476 (mirrored in the header at PyRxCore/PyGeCurve3d.h:183-186 and the wrapper at PyRxCore/PyGeCurve3d.cpp:1527-1537). The SDK declares `AcGeEllipArc3d(const AcGeCircArc3d&)` for both ARX (`M:\Dev\ArxSdk\ARX2028\inc\geell3d.h:41`) and BRX V27 (`M:\Dev\ArxSdk\BRXSDK_PYRX_V27_1_05\inc\AcGe\AcGeEllipArc3d.h:15`), and the analogous `set(CircArc3d)` overload (`set3`) is not guarded (PyRxCore/PyGeCurve3d.cpp:1509, 1732-1735), so the `PyGeCircArc3d` path is available on `_BRXTARGET270`.
  Proposed fix: Remove the `#if !defined(_BRXTARGET270)` guard around the `CircArc3d` constructor (and the unused `const AcGeEllipArc3d&` constructor if it is not needed), or document the actual build constraint that requires the guard.
- [INFO] TEST_GAP — PyRxCore/PyGeCurve3d.cpp:1472 (binding side) vs AI/Data/classes_without_tests.json:1958 (C++/SDK side)
  Evidence: `PyGe.EllipArc3d` is listed in `classes_without_tests.json` at AI/Data/classes_without_tests.json:1958-1961; no test coverage was found for the binding chain at PyRxCore/PyGeCurve3d.cpp:1472-1514. This is context only, not a defect by itself.
  Proposed fix: Add CAD tests covering the constructors, `set` overloads, accessors, setters, and `className()` once the findings above are fixed.

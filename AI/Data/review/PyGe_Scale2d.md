---
module: PyGe
class: Scale2d
verdict: FINDINGS
pyi: pyrx/PyGe.pyi:4272
binding: PyRxCore/PyAcGe.cpp:397
---
## Findings
- [WARNING] OVERLOAD — PyRxCore/PyAcGe.cpp:413-414 (binding side) vs M:\Dev\ArxSdk\ARX2027\inc\gescl2d.h:44-45,49-50 (C++/SDK side)
  Evidence: The `.def` chain binds `__mul__`/`__imul__` for `const AcGeScale2d&` at PyRxCore/PyAcGe.cpp:413-414 (DS.ARGS `val: PyGe.Scale2d`, `return_self<>()` for `__imul__`), matching the SDK `operator * (const AcGeScale2d& sclVec) const`, `operator *= (const AcGeScale2d& scl)` at M:\Dev\ArxSdk\ARX2027\inc\gescl2d.h:44-45 alongside the `double` overloads at M:\Dev\ArxSdk\ARX2027\inc\gescl2d.h:49-50 bound at PyRxCore/PyAcGe.cpp:411-412. The `.pyi` lists only the `float` overloads, `__imul__(self, val: float, /)` at pyrx/PyGe.pyi:4276 and `__mul__(self, val: float, /)` at pyrx/PyGe.pyi:4286, with no `@overload` for a `PyGe.Scale2d` argument and no `*args` fallback, so `Scale2d * Scale2d` / `*= Scale2d` fail type checking despite working at runtime.
  Proposed fix: Add `@overload def __mul__(self, val: PyGe.Scale2d, /) -> Scale2d` and `@overload def __imul__(self, val: PyGe.Scale2d, /) -> Scale2d` to pyrx/PyGe.pyi:4276 and pyrx/PyGe.pyi:4286 (regenerate from the binding).
- [WARNING] OVERLOAD — PyRxCore/PyAcGe.cpp:401-406 (binding side) vs M:\Dev\ArxSdk\BRXSDK_PYRX_V27_1_05\inc\AcGe\AcGeScale2d.h:26-27,30-31 (C++/SDK side)
  Evidence: `preMultBy`, `postMultBy`, and both `setToProduct` overloads are excluded under `#if !defined(_BRXTARGET270)` at PyRxCore/PyAcGe.cpp:401-406, so they are absent on BricsCAD V27 (`_BRXTARGET270`) builds, yet the `.pyi` advertises them unconditionally at pyrx/PyGe.pyi:4290-4297. The BRX V27 SDK declares all four with the same signatures as the ARX SDK (`preMultBy`/`postMultBy` at M:\Dev\ArxSdk\BRXSDK_PYRX_V27_1_05\inc\AcGe\AcGeScale2d.h:26-27 and `setToProduct` at M:\Dev\ArxSdk\BRXSDK_PYRX_V27_1_05\inc\AcGe\AcGeScale2d.h:30-31; cf. M:\Dev\ArxSdk\ARX2027\inc\gescl2d.h:46-48,51), so no SDK justification for the guard is visible.
  Proposed fix: Remove the `#if !defined(_BRXTARGET270)` / `#endif` guard around PyRxCore/PyAcGe.cpp:402-405, or document the build constraint that requires it.

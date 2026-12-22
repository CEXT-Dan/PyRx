---
module: PyGe
class: Sphere
verdict: FINDINGS
pyi: pyrx/PyGe.pyi:4338
binding: PyRxCore/PyGeSurface.cpp:1076
---
## Findings
- [BLOCKER] WRAPPER_BODY — PyRxCore/PyGeSurface.cpp:1232-1239 (binding side) vs M:\Dev\ArxSdk\ARX2027\inc\gesphere.h:90-92 (C++/SDK side)
  Evidence: pyi says `intersectWith(self, val: PyGe.LinearEnt3d, tol: PyGe.Tol = ...) -> tuple[int, PyGe.Point3d, PyGe.Point3d]` at pyrx/PyGe.pyi:4380-4382 and `.def` at PyRxCore/PyGeSurface.cpp:1096 binds `PyGeSphere::intersectWith1` (PyRxCore/PyGeSurface.h:321), but the body at PyRxCore/PyGeSurface.cpp:1232-1239 never calls `impObj()->intersectWith(...)` and unconditionally returns `make_tuple(intn, p1, p2)` with `intn = 0` and default-constructed `p1`/`p2`, ignoring `ent`. The SDK declares `Adesk::Boolean intersectWith(const AcGeLinearEnt3d&, int& intn, AcGePoint3d& p1, AcGePoint3d& p2, const AcGeTol& tol = AcGeContext::gTol) const` at M:\Dev\ArxSdk\ARX2027\inc\gesphere.h:90-92.
  Proposed fix: Call `impObj()->intersectWith(*ent.impObj(), intn, p1, p2)` (default tol) and return its result together with `intn, p1, p2`, mirroring `PyGeCircArc3d::intersectWith1` at PyRxCore/PyGeCurve3d.cpp:785-792.
- [BLOCKER] WRAPPER_BODY — PyRxCore/PyGeSurface.cpp:1241-1248 (binding side) vs M:\Dev\ArxSdk\ARX2027\inc\gesphere.h:90-92 (C++/SDK side)
  Evidence: `.def` at PyRxCore/PyGeSurface.cpp:1097 binds `PyGeSphere::intersectWith2` (PyRxCore/PyGeSurface.h:322), but the body at PyRxCore/PyGeSurface.cpp:1241-1248 never calls `impObj()->intersectWith(...)`, ignores the linear entity and `tol` for computation, and returns `make_tuple(intn, p1, p2, tol)` with `intn = 0` and default-constructed points — i.e. it echoes the input `tol` as the fourth element instead of returning the SDK `Adesk::Boolean` result declared at M:\Dev\ArxSdk\ARX2027\inc\gesphere.h:90-92.
  Proposed fix: Call `impObj()->intersectWith(*ent.impObj(), intn, p1, p2, tol)` and return `make_tuple(result, intn, p1, p2)`, mirroring `PyGeCircArc3d::intersectWith2` at PyRxCore/PyGeCurve3d.cpp:794-801.
- [BLOCKER] SIG_PYI_VS_DEF — pyrx/PyGe.pyi:4380-4382 (binding side) vs PyRxCore/PyGeSurface.cpp:1096-1097 (C++/SDK side)
  Evidence: The single `.pyi` signature returns `tuple[int, PyGe.Point3d, PyGe.Point3d]` for both overloads, but the two `.def` overloads at PyRxCore/PyGeSurface.cpp:1096-1097 have different return arities — `intersectWith1` returns a 3-tuple (PyRxCore/PyGeSurface.cpp:1238) while `intersectWith2` returns a 4-tuple (PyRxCore/PyGeSurface.cpp:1247) — and neither includes the SDK `Adesk::Boolean` result declared at M:\Dev\ArxSdk\ARX2027\inc\gesphere.h:90-92.
  Proposed fix: Split the `.pyi` entry into `@overload`s both returning `tuple[bool, int, PyGe.Point3d, PyGe.Point3d]` (one with `tol` optional), once the wrapper bodies are fixed to return the SDK result.
- [WARNING] WRAPPER_BODY — PyRxCore/PyGeSurface.cpp:1213-1230 (binding side) vs M:\Dev\ArxSdk\BRXSDK_PYRX_V27_1_05\inc\AcGe\AcGeSphere.h:21-22 (C++/SDK side)
  Evidence: Both `set` overloads bound at PyRxCore/PyGeSurface.cpp:1094-1095 throw `PyNotimplementedByHost()` under `#if defined(_BRXTARGET270)` at PyRxCore/PyGeSurface.cpp:1215-1216 and :1225-1226, but the BRX V27 SDK declares both `AcGeSphere& set(double, const AcGePoint3d&)` and the 8-argument `set(...)` at M:\Dev\ArxSdk\BRXSDK_PYRX_V27_1_05\inc\AcGe\AcGeSphere.h:21-22, matching the ARX declarations at M:\Dev\ArxSdk\ARX2027\inc\gesphere.h:76-83; no build/link constraint justifying the guard is documented in the code.
  Proposed fix: Remove the `_BRXTARGET270` guard from `set1`/`set2` so they call `impObj()->set(...)` on all hosts, or document the actual build constraint that requires the guard.
- [INFO] TEST_GAP — PyRxCore/PyGeSurface.cpp:1076 (binding side) vs AI/Data/classes_without_tests.json:2086-2089 (C++/SDK side)
  Evidence: `Sphere` is listed in `AI/Data/classes_without_tests.json:2086-2089` and has no entry in `AI/Data/tested_classes.json`; context only, not a defect by itself.
  Proposed fix: Add a CAD test covering the constructors, accessors, `set`/`setRadius`/`setAnglesInU`/`setAnglesInV`, `isClosed`/`isOuterNormal`, `intersectWith` overloads (once implemented), `cast`/`copycast`, and `className`.

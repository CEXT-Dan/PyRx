---
module: PyGe
class: LineSeg3d
verdict: FINDINGS
pyi: pyrx/PyGe.pyi:2668
binding: PyRxCore/PyGeLinearEnt3d.cpp:435
---
## Findings
- [BLOCKER] WRAPPER_BODY — PyRxCore/PyGeLinearEnt3d.cpp:543 (binding side) vs M:\Dev\ArxSdk\ARX2027\inc\gelnsg3d.h:27 (C++/SDK side)
  Evidence: `PyGeLineSeg3d::className()` returns `"AcGeLineSeg2d"` at PyRxCore/PyGeLinearEnt3d.cpp:545, bound as `className` at PyRxCore/PyGeLinearEnt3d.cpp:452. The SDK class is `AcGeLineSeg3d` at M:\Dev\ArxSdk\ARX2027\inc\gelnsg3d.h:27; the 2d value is correct only in `PyGeLineSeg2d::className()` at PyRxCore/PyGeLinearEnt2d.cpp:456-459, and the siblings return their own names (`"AcGeLine3d"` at PyRxCore/PyGeLinearEnt3d.cpp:382-385, `"AcGeRay3d"` at PyRxCore/PyGeLinearEnt3d.cpp:670-673).
  Proposed fix: Return `"AcGeLineSeg3d"` at PyRxCore/PyGeLinearEnt3d.cpp:545.
- [BLOCKER] SIG_PYI_VS_DEF — pyrx/PyGe.pyi:2692 (binding side) vs PyRxCore/PyGeLinearEnt3d.cpp:488 (C++/SDK side)
  Evidence: pyi says `def baryComb(self, /) -> Point3d` with no argument at pyrx/PyGe.pyi:2692, and the binding at PyRxCore/PyGeLinearEnt3d.cpp:440 uses `DS.ARGS()` with no argument name. C++ does `AcGePoint3d PyGeLineSeg3d::baryComb(double blendCoeff)` at PyRxCore/PyGeLinearEnt3d.cpp:488-491, declared at PyRxCore/PyGeLinearEnt3d.h:89, forwarding to the SDK `AcGePoint3d baryComb(double blendCoeff) const` at M:\Dev\ArxSdk\ARX2027\inc\gelnsg3d.h:41. A call per the stub, `baryComb()`, matches no overload at runtime. The 2d sibling binds the same method with `DS.ARGS({ "blendCoeff: float" })` at PyRxCore/PyGeLinearEnt2d.cpp:321.
  Proposed fix: Change the binding at PyRxCore/PyGeLinearEnt3d.cpp:440 to `DS.ARGS({ "blendCoeff: float" })` and regenerate pyrx/PyGe.pyi:2692 as `def baryComb(self, blendCoeff: float, /) -> Point3d: ...`.
- [WARNING] MISSING_BINDING — PyRxCore/PyGeLinearEnt3d.cpp:447 (binding side) vs M:\Dev\ArxSdk\ARX2027\inc\gelnsg3d.h:55 (C++/SDK side)
  Evidence: The chain binds only `set` via `set1` (Point3d, Vector3d) and `set2` (Point3d, Point3d) at PyRxCore/PyGeLinearEnt3d.cpp:447-448 (declared at PyRxCore/PyGeLinearEnt3d.h:96-97, mirrored at pyrx/PyGe.pyi:2710-2715). The SDK also declares `set(const AcGeCurve3d&, const AcGeCurve3d&, double& param1, double& param2, Adesk::Boolean& success)` and `set(const AcGeCurve3d&, const AcGePoint3d&, double& param, Adesk::Boolean& success)` at M:\Dev\ArxSdk\ARX2027\inc\gelnsg3d.h:55-61, and the 2d sibling binds both curve-based forms as `set3`/`set4` at PyRxCore/PyGeLinearEnt2d.cpp:316-319 and :378-402.
  Proposed fix: Add `set3`/`set4` wrappers and `.def("set", ...)` overloads for the two curve-based SDK forms (following the 2d pattern of discarding the out-params and throwing on `!success`), then regenerate the `set` overloads in pyrx/PyGe.pyi.

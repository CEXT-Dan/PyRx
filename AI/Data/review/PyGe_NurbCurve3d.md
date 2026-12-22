---
module: PyGe
class: NurbCurve3d
verdict: FINDINGS
pyi: pyrx/PyGe.pyi:3174
binding: PyRxCore/PyGeSplineEnt3d.cpp:305
---
## Findings
- [BLOCKER] WRAPPER_BODY — PyRxCore/PyGeSplineEnt3d.cpp:390 (binding side) vs M:\Dev\ArxSdk\ARX2027\inc\genurb3d.h:57-62 (C++/SDK side)
  Evidence: The wrapper declaration at PyRxCore/PyGeSplineEnt3d.h:83-84 and the `init<>` at PyRxCore/PyGeSplineEnt3d.cpp:314 take `startTangentDefined` then `endTangentDefined`, matching the SDK `AcGeNurbCurve3d(fitPoints, startTangent, endTangent, startTangentDefined, endTangentDefined, fitTolerance)` at genurb3d.h:57-62, but the body at PyRxCore/PyGeSplineEnt3d.cpp:390 passes `endTangentDefined, endTangentDefined`, dropping `startTangentDefined`.
  Proposed fix: Change the first `endTangentDefined` at PyRxCore/PyGeSplineEnt3d.cpp:390 to `startTangentDefined`.
- [BLOCKER] WRAPPER_BODY — PyRxCore/PyGeSplineEnt3d.cpp:396 (binding side) vs M:\Dev\ArxSdk\ARX2027\inc\genurb3d.h:65-71 (C++/SDK side)
  Evidence: The wrapper declaration at PyRxCore/PyGeSplineEnt3d.h:85-86 and the `init<>` at PyRxCore/PyGeSplineEnt3d.cpp:315 take `startTangentDefined` then `endTangentDefined`, matching the SDK `AcGeNurbCurve3d(fitPoints, startTangent, endTangent, startTangentDefined, endTangentDefined, knotParam, fitTolerance)` at genurb3d.h:65-71, but the body at PyRxCore/PyGeSplineEnt3d.cpp:396 passes `endTangentDefined, endTangentDefined`, dropping `startTangentDefined`.
  Proposed fix: Change the first `endTangentDefined` at PyRxCore/PyGeSplineEnt3d.cpp:396 to `startTangentDefined`.
- [BLOCKER] WRAPPER_BODY — PyRxCore/PyGeSplineEnt3d.cpp:406 (binding side) vs M:\Dev\ArxSdk\ARX2027\inc\genurb3d.h:76-79 (C++/SDK side)
  Evidence: The wrapper declaration at PyRxCore/PyGeSplineEnt3d.h:88 and the `init<>` at PyRxCore/PyGeSplineEnt3d.cpp:313 take `fitPoints` then `fitTangents`, matching the SDK `AcGeNurbCurve3d(fitPoints, fitTangents, fitTolerance, isPeriodic)` at genurb3d.h:76-79, but the body at PyRxCore/PyGeSplineEnt3d.cpp:406 converts `fitPoints` with `PyListToVector3dArray` (PyRxCore/PyConverter.cpp:219-230, expecting `AcGeVector3d`) and never uses the `fitTangents` parameter.
  Proposed fix: Change `PyListToVector3dArray(fitPoints)` at PyRxCore/PyGeSplineEnt3d.cpp:406 to `PyListToVector3dArray(fitTangents)`.
- [WARNING] SIG_PYI_VS_DEF — PyRxCore/PyGeSplineEnt3d.cpp:305-315 (binding side) vs M:\Dev\ArxSdk\ARX2027\inc\genurb3d.h:82-83 (C++/SDK side)
  Evidence: The `.pyi` declares a single-argument `__init__(self, src: PyGe.Curve3d, /)` at pyrx/PyGe.pyi:3180-3184 and the hand-entered `DS.CTOR` string repeats it at PyRxCore/PyGeSplineEnt3d.cpp:283, but no `init<>` in the chain at PyRxCore/PyGeSplineEnt3d.cpp:306-315 takes a lone `PyGeCurve3d` (the only curve constructor is `init<const PyGeCurve3d&, double>()` at PyRxCore/PyGeSplineEnt3d.cpp:309, and the wrapper header at PyRxCore/PyGeSplineEnt3d.h:89 likewise requires `epsilon`); the SDK only offers `AcGeNurbCurve3d(const AcGeCurve3d&, double epsilon = AcGeContext::gTol.equalPoint())` at genurb3d.h:82-83.
  Proposed fix: Add an `init<const PyGeCurve3d&>()` forwarding the SDK default `AcGeContext::gTol.equalPoint()`, or remove the `src: PyGe.Curve3d` overload from pyrx/PyGe.pyi:3180-3184 and from the `DS.CTOR` string at PyRxCore/PyGeSplineEnt3d.cpp:283.
- [WARNING] DEFAULT — PyRxCore/PyGeSplineEnt3d.cpp:306-315 (binding side) vs M:\Dev\ArxSdk\ARX2027\inc\genurb3d.h:44-46,54-55,57-62,65-71,73-79,82-83 (C++/SDK side)
  Evidence: All ten `init<>` bindings at PyRxCore/PyGeSplineEnt3d.cpp:306-315 (mirrored at pyrx/PyGe.pyi:3175-3263) require every trailing parameter, but the SDK defaults `isPeriodic = Adesk::kFalse` (genurb3d.h:44-46, 54-55, 76-79), `startTangentDefined`/`endTangentDefined = Adesk::kTrue` and `fitTolerance = AcGeContext::gTol` (genurb3d.h:57-62, 73-74), and `epsilon = AcGeContext::gTol.equalPoint()` (genurb3d.h:82-83). No shorter overload is bound, so the SDK defaults are unreachable from Python.
  Proposed fix: Add the shorter `init<>` overloads (or `arg()` defaults on the existing `init<>`s) forwarding the SDK defaults, then regenerate pyrx/PyGe.pyi.
- [WARNING] SIG_PYI_VS_DEF — PyRxCore/PyGeSplineEnt3d.cpp:357 (binding side) vs PyRxCore/PyGeSplineEnt3d.h:152 (C++/SDK side)
  Evidence: The binding at PyRxCore/PyGeSplineEnt3d.cpp:357 uses `DS.SARGS({ "otherObject: PyGe.Entity3d" })` and the `.pyi` therefore declares `className(otherObject: PyGe.Entity3d, /)` at pyrx/PyGe.pyi:3275-3276, but the wrapper declaration at PyRxCore/PyGeSplineEnt3d.h:152 and body at PyRxCore/PyGeSplineEnt3d.cpp:669-672 take no parameter (`std::string className()`, returning `"AcGeNurbCurve3d"`); `DS.SARGS` affects only the doc/stub, not the Boost signature, so a call per the stub fails at runtime.
  Proposed fix: Change the binding at PyRxCore/PyGeSplineEnt3d.cpp:357 to `DS.SARGS()` and regenerate pyrx/PyGe.pyi:3275-3276 as `def className() -> str: ...`.
- [INFO] TEST_GAP — PyRxCore/PyGeSplineEnt3d.cpp:305 (binding side) vs AI/Data/classes_without_tests.json:2010-2013 (C++/SDK side)
  Evidence: `NurbCurve3d` is listed in AI/Data/classes_without_tests.json:2010-2013 and has no entry in AI/Data/tested_classes.json; context only, not a defect by itself. No CAD test exercises the constructors, including the three defective ones above.
  Proposed fix: Add a CAD test covering all constructor overloads, including `startTangentDefined`/`endTangentDefined` combinations and a distinct `fitTangents` list.

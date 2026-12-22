---
module: PyGe
class: NurbCurve2d
verdict: FINDINGS
pyi: pyrx/PyGe.pyi:3001
binding: PyRxCore/PyGeSplineEnt2d.cpp:292
---
## Findings
- [BLOCKER] WRAPPER_BODY — PyRxCore/PyGeSplineEnt2d.cpp:374-378 (binding side) vs M:\Dev\ArxSdk\ARX2027\inc\genurb2d.h:57-62 (C++/SDK side)
  Evidence: The wrapper declaration at PyRxCore/PyGeSplineEnt2d.h:93-94 and the `init<>` at PyRxCore/PyGeSplineEnt2d.cpp:301 take `startTangentDefined` then `endTangentDefined`, matching the SDK `AcGeNurbCurve2d(fitPoints, startTangent, endTangent, startTangentDefined, endTangentDefined, fitTolerance)` at genurb2d.h:57-62, but the body at PyRxCore/PyGeSplineEnt2d.cpp:376 passes `endTangentDefined, endTangentDefined`, dropping `startTangentDefined`.
  Proposed fix: Change the first `endTangentDefined` at PyRxCore/PyGeSplineEnt2d.cpp:376 to `startTangentDefined`.
- [BLOCKER] WRAPPER_BODY — PyRxCore/PyGeSplineEnt2d.cpp:380-383 (binding side) vs M:\Dev\ArxSdk\ARX2027\inc\genurb2d.h:65-71 (C++/SDK side)
  Evidence: The wrapper declaration at PyRxCore/PyGeSplineEnt2d.h:90-91 and the `init<>` at PyRxCore/PyGeSplineEnt2d.cpp:302 take `startTangentDefined` then `endTangentDefined`, matching the SDK `AcGeNurbCurve2d(fitPoints, startTangent, endTangent, startTangentDefined, endTangentDefined, knotParam, fitTolerance)` at genurb2d.h:65-71, but the body at PyRxCore/PyGeSplineEnt2d.cpp:382 passes `endTangentDefined, endTangentDefined`, dropping `startTangentDefined`.
  Proposed fix: Change the first `endTangentDefined` at PyRxCore/PyGeSplineEnt2d.cpp:382 to `startTangentDefined`.
- [BLOCKER] WRAPPER_BODY — PyRxCore/PyGeSplineEnt2d.cpp:391-393 (binding side) vs M:\Dev\ArxSdk\ARX2027\inc\genurb2d.h:76-79 (C++/SDK side)
  Evidence: The wrapper declaration at PyRxCore/PyGeSplineEnt2d.h:88 and the `init<>` at PyRxCore/PyGeSplineEnt2d.cpp:300 take `fitPoints` then `fitTangents`, matching the SDK `AcGeNurbCurve2d(fitPoints, fitTangents, fitTolerance, isPeriodic)` at genurb2d.h:76-79, but the body at PyRxCore/PyGeSplineEnt2d.cpp:392 converts `fitPoints` with `PyListToVector2dArray` (PyRxCore/PyConverter.cpp:232-243, expecting `AcGeVector2d`) and never uses the `fitTangents` parameter.
  Proposed fix: Change `PyListToVector2dArray(fitPoints)` at PyRxCore/PyGeSplineEnt2d.cpp:392 to `PyListToVector2dArray(fitTangents)`.
- [WARNING] SIG_PYI_VS_DEF — PyRxCore/PyGeSplineEnt2d.cpp:293-302 (binding side) vs M:\Dev\ArxSdk\ARX2027\inc\genurb2d.h:90-91 (C++/SDK side)
  Evidence: The `.pyi` declares a single-argument `__init__(self, src: PyGe.Curve2d, /)` at pyrx/PyGe.pyi:3007-3011 and the hand-entered `DS.CTOR` string repeats it at PyRxCore/PyGeSplineEnt2d.cpp:273, but no `init<>` in the chain at PyRxCore/PyGeSplineEnt2d.cpp:293-302 takes a lone `PyGeCurve2d` (the only curve constructor is `init<const PyGeCurve2d&, double>()` at PyRxCore/PyGeSplineEnt2d.cpp:296), matching the SDK, which only offers `AcGeNurbCurve2d(const AcGeCurve2d&, double epsilon)` at genurb2d.h:90-91.
  Proposed fix: Remove the `src: PyGe.Curve2d` overload from pyrx/PyGe.pyi:3007-3011 and from the `DS.CTOR` string at PyRxCore/PyGeSplineEnt2d.cpp:273, then regenerate the stub.
- [WARNING] DEFAULT — PyRxCore/PyGeSplineEnt2d.cpp:297-302 (binding side) vs M:\Dev\ArxSdk\ARX2027\inc\genurb2d.h:44-46 (C++/SDK side)
  Evidence: All six multi-argument `init<>` bindings at PyRxCore/PyGeSplineEnt2d.cpp:297-302 (mirrored at pyrx/PyGe.pyi:3023-3094) require every trailing parameter, but the SDK defaults `isPeriodic = Adesk::kFalse` (genurb2d.h:44-46, 54-55, 76-79), `startTangentDefined`/`endTangentDefined = Adesk::kTrue` and `fitTolerance = AcGeContext::gTol` (genurb2d.h:57-62, 65-71, 73-74), and `epsilon = AcGeContext::gTol.equalPoint()` (genurb2d.h:90-91). No shorter overload is bound, so the SDK defaults are unreachable from Python.
  Proposed fix: Add the shorter `init<>` overloads (or `arg()` defaults on the existing `init<>`s) forwarding the SDK defaults, then regenerate pyrx/PyGe.pyi.
- [INFO] TEST_GAP — PyRxCore/PyGeSplineEnt2d.cpp:292 (binding side) vs AI/Data/classes_without_tests.json:2006-2009 (C++/SDK side)
  Evidence: `NurbCurve2d` is listed in `AI/Data/classes_without_tests.json:2006-2009` and has no entry in `AI/Data/tested_classes.json`; context only, not a defect by itself. No CAD test exercises the constructors, including the three defective ones above.
  Proposed fix: Add a CAD test covering all constructor overloads, including `startTangentDefined`/`endTangentDefined` combinations and a distinct `fitTangents` list.

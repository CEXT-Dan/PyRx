---
module: PyGe
class: CompositeCurve2d
verdict: FINDINGS
pyi: pyrx/PyGe.pyi:734
binding: PyRxCore/PyGeCurve2d.cpp:1306
---
## Findings
- [BLOCKER] SIG_PYI_VS_DEF — pyrx/PyGe.pyi:796 vs PyRxCore/PyGeCurve2d.cpp:1310 and M:\Dev\ArxSdk\ARX2027\inc\gecomp2d.h:39
  Evidence: pyi says `getCurveList(self, /) -> list[PyGe.Curve3d]` at pyrx/PyGe.pyi:796; the `.def` at PyRxCore/PyGeCurve2d.cpp:1310 binds `&PyGeCompositeCurve2d::getCurveList`, whose body at PyRxCore/PyGeCurve2d.cpp:1347-1354 appends `PyGeCurve2d(static_cast<const AcGeCurve2d*>(item))` for each entry from `impObj()->getCurveList(curveList)`. The SDK declaration at M:\Dev\ArxSdk\ARX2027\inc\gecomp2d.h:39 is `AcGeCompositeCurve2d::getCurveList(AcGeVoidPointerArray&) const` on a `AcGeCurve2d` subclass (M:\Dev\ArxSdk\ARX2027\inc\gecomp2d.h:28), i.e. component curves are 2d, not 3d.
  Proposed fix: Change the pyi return type to `list[PyGe.Curve2d]` (regenerate the `.pyi` from the binding); the C++ binding and wrapper body are correct.
- [INFO] TEST_GAP — PyRxCore/PyGeCurve2d.cpp:1306 vs AI/Data/classes_without_tests.json:1924
  Evidence: The `class_<PyGeCompositeCurve2d>` chain at PyRxCore/PyGeCurve2d.cpp:1306 has no entry in `AI/Data/tested_classes.json`, and `AI/Data/classes_without_tests.json:1924` lists `PyGe.CompositeCurve2d` as untested. Context only, not a defect by itself.
  Proposed fix: Add tests covering the constructors, `getCurveList`/`setCurveList` overloads, `globalToLocalParam`/`localToGlobalParam`, `cast`/`copycast`, and pickling.

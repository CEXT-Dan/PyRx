---
module: PyGe
class: Point2d
verdict: FINDINGS
pyi: pyrx/PyGe.pyi:3513
binding: PyRxCore/PyAcGe.cpp:828
---
## Findings
- [BLOCKER] SIG_PYI_VS_DEF — pyrx/PyGe.pyi:3534 (binding side) vs PyRxCore/PyAcGe.cpp:853 (C++/SDK side)
  Evidence: pyi says `__sub__(self, val: PyGe.Point2d, /) -> Point2d` at pyrx/PyGe.pyi:3534 (the `*args` fallback at pyrx/PyGe.pyi:3536 also says `-> Point2d`), while the `.def` at PyRxCore/PyAcGe.cpp:853 binds `AcGeVector2d(AcGePoint2d::*)(const AcGePoint2d&)const` (`operator-`), matching the SDK declaration `AcGeVector2d operator - (const AcGePoint2d& pnt) const` at M:\Dev\ArxSdk\ARX2027\inc\gepnt2d.h:68. Only the `Vector2d` overload (PyRxCore/PyAcGe.cpp:852, SDK M:\Dev\ArxSdk\ARX2027\inc\gepnt2d.h:62) returns `AcGePoint2d`, matching pyi:3532.
  Proposed fix: Change the `Point2d` overload return type to `Vector2d` in the `.pyi` (regenerate from the binding), keeping the `Vector2d` overload as `-> Point2d`.
- [WARNING] DEFAULT — PyRxCore/PyAcGe.cpp:833 (binding side) vs M:\Dev\ArxSdk\ARX2027\inc\gepnt2d.h:45-46 (C++/SDK side)
  Evidence: pyi says `rotateBy(self, val: float, pt: PyGe.Point2d = PyGe.Point2d.kOrgin, /)` at pyrx/PyGe.pyi:3543 and the `.def` DS.ARGS at PyRxCore/PyAcGe.cpp:833 repeats `kOrgin`, but no `kOrgin` attribute exists — the static property is `kOrigin` at PyRxCore/PyAcGe.cpp:843 (helper at PyRxCore/PyAcGe.cpp:535-538 returning `AcGePoint2d::kOrigin`, SDK M:\Dev\ArxSdk\ARX2027\inc\gepnt2d.h:38), and the SDK default is `AcGePoint2d::origin()` at M:\Dev\ArxSdk\ARX2027\inc\gepnt2d.h:45-46. Runtime callability is preserved by `arg("AcGePoint2d") = AcGePoint2dkOrigin()` at PyRxCore/PyAcGe.cpp:833, so this is DS.ARGS/pyi-only drift.
  Proposed fix: Change the DS.ARGS default at PyRxCore/PyAcGe.cpp:833 to `PyGe.Point2d.kOrigin` and regenerate pyrx/PyGe.pyi:3543.
- [WARNING] DEFAULT — PyRxCore/PyAcGe.cpp:835 (binding side) vs M:\Dev\ArxSdk\ARX2027\inc\gepnt2d.h:48-49 (C++/SDK side)
  Evidence: pyi says `scaleBy(self, val: float, pt: PyGe.Point2d = PyGe.Point2d.kOrgin, /)` at pyrx/PyGe.pyi:3544 and the `.def` DS.ARGS at PyRxCore/PyAcGe.cpp:835 repeats `kOrgin`, but no `kOrgin` attribute exists — the static property is `kOrigin` at PyRxCore/PyAcGe.cpp:843 (helper at PyRxCore/PyAcGe.cpp:535-538 returning `AcGePoint2d::kOrigin`, SDK M:\Dev\ArxSdk\ARX2027\inc\gepnt2d.h:38), and the SDK default is `AcGePoint2d::origin()` at M:\Dev\ArxSdk\ARX2027\inc\gepnt2d.h:48-49. Runtime callability is preserved by `arg("AcGePoint2d") = AcGePoint2dkOrigin()` at PyRxCore/PyAcGe.cpp:835, so this is DS.ARGS/pyi-only drift.
  Proposed fix: Change the DS.ARGS default at PyRxCore/PyAcGe.cpp:835 to `PyGe.Point2d.kOrigin` and regenerate pyrx/PyGe.pyi:3544.
- [WARNING] SIG_DEF_VS_CPP — PyRxCore/PyAcGe.cpp:833,835,840 (binding side) vs M:\Dev\ArxSdk\ARX2027\inc\gepnt2d.h:45-46,48-49,79-80 (C++/SDK side)
  Evidence: The `.def` calls use `arg("AcGePoint2d") = AcGePoint2dkOrigin()` for `rotateBy`/`scaleBy` (PyRxCore/PyAcGe.cpp:833,835) and `arg("AcGeTol") = getTol()` for `isEqualTo` (PyRxCore/PyAcGe.cpp:840), renaming the defaulted last parameter to the type name, while the DS.ARGS/pyi name those parameters `pt` (pyrx/PyGe.pyi:3543,3544) and `tol` (pyrx/PyGe.pyi:3540) respectively, matching the SDK parameter names `wrtPoint` (M:\Dev\ArxSdk\ARX2027\inc\gepnt2d.h:45,48) and `tol` (M:\Dev\ArxSdk\ARX2027\inc\gepnt2d.h:79-80). Keyword calls using the documented names therefore do not match the runtime argument names.
  Proposed fix: Use `arg("pt") = AcGePoint2dkOrigin()` at PyRxCore/PyAcGe.cpp:833,835 and `arg("tol") = getTol()` at PyRxCore/PyAcGe.cpp:840, matching DS.ARGS/pyi.

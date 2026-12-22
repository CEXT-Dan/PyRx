---
module: PyGe
class: Point3d
verdict: FINDINGS
pyi: pyrx/PyGe.pyi:3609
binding: PyRxCore/PyAcGe.cpp:1906
---
## Findings
- [BLOCKER] DEFAULT — PyRxCore/PyAcGe.cpp:1919 vs M:\Dev\ArxSdk\ARX2027\inc\gepnt3d.h:49-50
  Evidence: pyi says `scaleBy(self, factor: float, pnt: PyGe.Point3d = "orgin", /)` at pyrx/PyGe.pyi:3685 (string literal, typo); `.def` DS.ARGS at PyRxCore/PyAcGe.cpp:1919 says `pnt: PyGe.Point3d='orgin'`, while the runtime `arg("AcGePoint3d") = AcGePoint3dkOrigin()` (PyRxCore/PyAcGe.cpp:1919, helper at PyRxCore/PyAcGe.cpp:1453-1456 returning `AcGePoint3d::kOrigin`) and the SDK `scaleBy(double scaleFactor, const AcGePoint3d& wrtPoint = AcGePoint3d::origin())` both use the origin point (0,0,0). The runtime `arg()` name `AcGePoint3d` also differs from the DS.ARGS/pyi name `pnt`.
  Proposed fix: Change the DS.ARGS default to `PyGe.Point3d.kOrigin` (and rename the runtime `arg()` to match the documented parameter name), then regenerate the `.pyi`.
- [BLOCKER] SIG_PYI_VS_DEF — pyrx/PyGe.pyi:3635 vs PyRxCore/PyAcGe.cpp:1940 and M:\Dev\ArxSdk\ARX2027\inc\gepnt3d.h:64
  Evidence: pyi says `__sub__(self, val: PyGe.Vector3d, /) -> Vector3d` at pyrx/PyGe.pyi:3635 (and the `*args` fallback at pyrx/PyGe.pyi:3637 also says `-> Vector3d`); `.def` at PyRxCore/PyAcGe.cpp:1940 binds `AcGePoint3d(AcGePoint3d::*)(const AcGeVector3d&)const` (`operator-`), whose SDK declaration at M:\Dev\ArxSdk\ARX2027\inc\gepnt3d.h:64 returns `AcGePoint3d`. Only the `Point3d` overload (PyRxCore/PyAcGe.cpp:1939, SDK M:\Dev\ArxSdk\ARX2027\inc\gepnt3d.h:70) returns `AcGeVector3d`, matching pyi:3633.
  Proposed fix: Change the `Vector3d` overload return type to `Point3d` in the `.pyi` (regenerate from the binding), keeping the `Point3d` overload as `-> Vector3d`.
- [WARNING] WRAPPER_BODY — PyRxCore/PyAcGe.cpp:1757-1760 vs M:\Dev\ArxSdk\ARX2027\inc\gepnt3d.h:48
  Evidence: `AcGePoint3dMirror` takes a non-const `AcGePoint3d& pnt` and returns `pnt.mirror(*plane.impObj())` by value; the SDK `mirror(const AcGePlane&)` at M:\Dev\ArxSdk\ARX2027\inc\gepnt3d.h:48 is non-const and returns `AcGePoint3d&`, mutating `*this`. The caller therefore receives a distinct object while the original point is also mutated in place. The binding at PyRxCore/PyAcGe.cpp:1918 has no `return_self<>`, unlike the sibling `mirror` bindings at PyRxCore/PyAcGe.cpp:834, 999 and 2118, and pyi:3662-3665 describes a return-only operation.
  Proposed fix: Copy the receiver before mirroring (take `const AcGePoint3d&`, mirror a copy and return it), or make the helper return `AcGePoint3d&` and bind with `return_self<>` like the sibling `mirror` methods.
- [WARNING] SIG_DEF_VS_CPP — PyRxCore/PyAcGe.cpp:1916 vs M:\Dev\ArxSdk\ARX2027\inc\gepnt3d.h:46-47
  Evidence: `.def("rotateBy", ..., arg("AcGePoint3d") = AcGePoint3dkOrigin(), ...)` sets the runtime keyword name of the third parameter to `AcGePoint3d`, while the SDK declaration `rotateBy(double angle, const AcGeVector3d& vec, const AcGePoint3d& wrtPoint = AcGePoint3d::origin())` and the DS.ARGS/pyi name it `wrtPoint` (pyrx/PyGe.pyi:3677-3679). Keyword calls using `wrtPoint=` therefore do not match the runtime argument name.
  Proposed fix: Use `arg("wrtPoint") = AcGePoint3dkOrigin()`.
- [WARNING] SIG_DEF_VS_CPP — PyRxCore/PyAcGe.cpp:1926 vs M:\Dev\ArxSdk\ARX2027\inc\gepnt3d.h:86-87
  Evidence: `.def("isEqualTo", ..., arg("AcGeTol") = getTol())` sets the runtime keyword name of the second parameter to `AcGeTol`, while the SDK declaration `isEqualTo(const AcGePoint3d& pnt, const AcGeTol& tol = AcGeContext::gTol)` and the DS.ARGS/pyi name it `tol` (pyrx/PyGe.pyi:3655). Keyword calls using `tol=` therefore do not match the runtime argument name.
  Proposed fix: Use `arg("tol") = getTol()`.

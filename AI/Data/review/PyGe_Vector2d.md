---
module: PyGe
class: Vector2d
verdict: FINDINGS
pyi: pyrx/PyGe.pyi:4587
binding: PyRxCore/PyAcGe.cpp:987
---
## Findings
- [BLOCKER] SIG_PYI_VS_DEF — pyrx/PyGe.pyi:4617 (binding side) vs M:\Dev\ArxSdk\ARX2027\inc\gevec2d.h:123-124 (C++/SDK side)
  Evidence: pyi says `isEqualTo(self, vec: PyGe.Vector3d, tol: PyGe.Tol = ..., /)` at pyrx/PyGe.pyi:4617 and the `.def` DS.ARGS at PyRxCore/PyAcGe.cpp:1014 repeats `vec: PyGe.Vector3d`, but the untemplated `.def` binds `AcGeVector2d::isEqualTo`, whose SDK declaration takes `const AcGeVector2d& vec` (M:\Dev\ArxSdk\ARX2027\inc\gevec2d.h:123-124). `Vector3d` is a copy-paste from `Vector3d.isEqualTo`; runtime dispatch is correct, the documented/pyi type is wrong.
  Proposed fix: Change the DS.ARGS at PyRxCore/PyAcGe.cpp:1014 to `vec: PyGe.Vector2d` and regenerate pyrx/PyGe.pyi:4617.
- [BLOCKER] OVERLOAD — PyRxCore/PyAcGe.cpp:996 (binding side) vs M:\Dev\ArxSdk\ARX2027\inc\gevec2d.h:50 (C++/SDK side)
  Evidence: pyi says the Matrix overload `setToProduct(self, xform: PyGe.Matrix2d, vec: PyGe.Vector3d, /)` at pyrx/PyGe.pyi:4636 and `setToProductOverloads` at PyRxCore/PyAcGe.cpp:978-980 repeats `vec: PyGe.Vector3d`, but the `.def` template at PyRxCore/PyAcGe.cpp:996 binds `setToProduct(const AcGeMatrix2d&, const AcGeVector2d&)`, matching the SDK declaration `setToProduct(const AcGeMatrix2d& mat, const AcGeVector2d& vec)` at M:\Dev\ArxSdk\ARX2027\inc\gevec2d.h:50. `Vector3d` is a copy-paste error; the first overload at PyRxCore/PyAcGe.cpp:995 (SDK M:\Dev\ArxSdk\ARX2027\inc\gevec2d.h:60) is correct.
  Proposed fix: Change `vec: PyGe.Vector3d` to `vec: PyGe.Vector2d` in `setToProductOverloads` at PyRxCore/PyAcGe.cpp:980 and regenerate pyrx/PyGe.pyi:4636.
- [BLOCKER] WRAPPER_BODY — PyRxCore/PyConverter.cpp:66-69 (binding side) vs PyRxCore/PyAcGe.cpp:965-969 (C++/SDK side)
  Evidence: `PyListToAcGeVector2d` constructs `AcGeVector2d(boost::python::extract<double>(iterable), boost::python::extract<double>(iterable))` at PyRxCore/PyConverter.cpp:66-69 — both components extract the whole `iterable` instead of `iterable[0]` / `iterable[1]`, unlike the sibling `PyListToAcGePoint2d` at PyRxCore/PyConverter.cpp:32-35. This breaks the iterable path of `PyGeVector2dInitTuple` at PyRxCore/PyAcGe.cpp:965-969 (bound as the `__init__` `make_constructor` at PyRxCore/PyAcGe.cpp:1039), which must supply two `double` components to `AcGeVector2d(double x, double y)` (M:\Dev\ArxSdk\ARX2027\inc\gevec2d.h:33).
  Proposed fix: Use `boost::python::extract<double>(iterable[0])` and `boost::python::extract<double>(iterable[1])` at PyRxCore/PyConverter.cpp:67-68.
- [WARNING] OVERLOAD — PyRxCore/PyAcGe.cpp:1027 (binding side) vs pyrx/PyGe.pyi:4611 (C++/SDK side)
  Evidence: The binding has a binary `__sub__` overload `AcGeVector2d(AcGeVector2d::*)(const AcGeVector2d&)const` at PyRxCore/PyAcGe.cpp:1027 (SDK M:\Dev\ArxSdk\ARX2027\inc\gevec2d.h:68), but the pyi lists only the unary `__sub__(self, /)` at pyrx/PyGe.pyi:4611 (SDK M:\Dev\ArxSdk\ARX2027\inc\gevec2d.h:71). The binary `.def` DS.ARGS at PyRxCore/PyAcGe.cpp:1027 also marks the required argument as `"vec: PyGe.Vector2d = ..."`, but no `arg()` default is bound, so `vec` is required at runtime.
  Proposed fix: Add an `@overload __sub__(self, vec: PyGe.Vector2d, /)` to pyrx/PyGe.pyi and remove `= ...` from the DS.ARGS at PyRxCore/PyAcGe.cpp:1027.
- [WARNING] MISSING_BINDING — PyRxCore/PyAcGe.cpp:987 (binding side) vs M:\Dev\ArxSdk\ARX2027\inc\gevec2d.h:76 (C++/SDK side)
  Evidence: The SDK declares `AcGeVector2d perpVector() const` at M:\Dev\ArxSdk\ARX2027\inc\gevec2d.h:76, but no `.def("perpVector", ...)` appears in the `class_<AcGeVector2d>` chain at PyRxCore/PyAcGe.cpp:987-1040 and no `perpVector` appears in the pyi slice pyrx/PyGe.pyi:4587-4647.
  Proposed fix: Add `.def("perpVector", &AcGeVector2d::perpVector, DS.ARGS())` to the chain at PyRxCore/PyAcGe.cpp:987 and regenerate pyrx/PyGe.pyi.
- [WARNING] SIG_DEF_VS_CPP — PyRxCore/PyAcGe.cpp:1004,1005,1008,1009,1010,1011,1012,1014 (binding side) vs M:\Dev\ArxSdk\ARX2027\inc\gevec2d.h:85-86,91-92,96-97,102-103,108-109,123-124 (C++/SDK side)
  Evidence: The `.def` calls use `arg("AcGeTol") = getTol()` for `normal`, `normalize`, `isUnitLength`, `isZeroLength`, `isParallelTo`, `isCodirectionalTo`, `isPerpendicularTo`, and `isEqualTo`, renaming the defaulted parameter to the type name, while DS.ARGS/pyi name that parameter `tol` (pyrx/PyGe.pyi:4616-4621,4617,4629-4630), matching the SDK parameter name `tol` at M:\Dev\ArxSdk\ARX2027\inc\gevec2d.h:85-86,91-92,96-97,102-103,108-109,123-124. Keyword calls using the documented name `tol` therefore do not match the runtime argument name.
  Proposed fix: Use `arg("tol") = getTol()` instead of `arg("AcGeTol")` at PyRxCore/PyAcGe.cpp:1004,1005,1008,1009,1010,1011,1012,1014.

---
module: PyDb
class: Ellipse
verdict: FINDINGS
pyi: pyrx/PyDb.pyi:13085
binding: PyRxCore/PyDbEllipse.cpp:25
---
## Findings
- [WARNING] MISSING_BINDING — PyRxCore/PyDbEllipse.cpp:25 (binding side) vs PyRxCore/PyDbEllipse.h:59-60 and PyRxCore/PyDbEllipse.cpp:219-231 (C++/SDK side)
  Evidence: The `class_<PyDbEllipse, bases<PyDbCurve>>` chain at PyRxCore/PyDbEllipse.cpp:25-59 binds no `getAcGeCurve`, so `Ellipse` inherits the base `PyDbCurve` overloads at PyRxCore/PyDbCurve.cpp:58-59 returning `PyGeCurve3d`, and the `.pyi` slice at pyrx/PyDb.pyi:13085-13338 likewise exposes only the inherited `getAcGeCurve(self, tol: PyGe.Tol = ..., /) -> PyGe.Curve3d` at pyrx/PyDb.pyi:6351. Yet the wrapper declares `PyGeEllipArc3d getAcGeCurve1() const` and `PyGeEllipArc3d getAcGeCurve2(const AcGeTol& tol) const` at PyRxCore/PyDbEllipse.h:59-60 and implements them correctly at PyRxCore/PyDbEllipse.cpp:219-231, forwarding to the SDK `AcDbCurve::getAcGeCurve(AcGeCurve3d*&, const AcGeTol& tol = AcGeContext::gTol) const` at M:\Dev\ArxSdk\ARX2027\inc\dbcurve.h:122-123. Sibling `Arc` binds its equivalent override at PyRxCore/PyDbEnts.cpp:2116-2117. The Ellipse-specific wrappers are therefore dead code and `Ellipse.getAcGeCurve()` never returns a `PyGe.EllipArc3d`.
  Proposed fix: Add `.def("getAcGeCurve", &PyDbEllipse::getAcGeCurve1)` and `.def("getAcGeCurve", &PyDbEllipse::getAcGeCurve2, DS.ARGS({ "tol: PyGe.Tol = ..." }, 2775))` to the chain at PyRxCore/PyDbEllipse.cpp:25-59 and add a `getAcGeCurve(self, tol: PyGe.Tol = ..., /) -> PyGe.EllipArc3d` override to pyrx/PyDb.pyi:13085-13338; or delete the unbound declarations/definitions at PyRxCore/PyDbEllipse.h:59-60 and PyRxCore/PyDbEllipse.cpp:219-231 if the generic `Curve` return type is intended.

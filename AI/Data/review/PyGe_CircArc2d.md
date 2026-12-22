---
module: PyGe
class: CircArc2d
verdict: FINDINGS
pyi: pyrx/PyGe.pyi:411
binding: PyRxCore/PyGeCurve2d.cpp:574
---
## Findings
- [BLOCKER] SIG_PYI_VS_DEF — pyrx/PyGe.pyi:511 vs PyRxCore/PyGeCurve2d.cpp:601 and PyRxCore/PyGeCurve2d.cpp:787-790
  Evidence: pyi says `def setRefVec(self, /) -> None: ...` with no parameter, and the binding at PyRxCore/PyGeCurve2d.cpp:601 uses `DS.ARGS()` with no arguments, while the wrapper declaration (PyRxCore/PyGeCurve2d.h:113) and body (PyRxCore/PyGeCurve2d.cpp:787-790) take `const AcGeVector2d& vec` and forward it to `impObj()->setRefVec(vec)`, matching the SDK `setRefVec(const AcGeVector2d& vec)` at M:\Dev\ArxSdk\ARX2027\inc\gearc2d.h:90. Calling `setRefVec()` as the pyi shows would fail at runtime.
  Proposed fix: Change the pyi to `def setRefVec(self, vec: PyGe.Vector2d, /) -> None: ...` and set `DS.ARGS({ "vec: PyGe.Vector2d" })` on the binding.
- [BLOCKER] SIG_PYI_VS_DEF — pyrx/PyGe.pyi:515-517 vs PyRxCore/PyGeCurve2d.cpp:700 and PyRxCore/PyGeCurve2d.cpp:713
  Evidence: pyi says `tangent(...) -> tuple[bool, PyGe.Line3d, PyGe.AcGeError]`, while both wrapper bodies return `make_tuple(flag, PyGeLine2d(line), err)` and the SDK declares `tangent(const AcGePoint2d& pnt, AcGeLine2d& line, ...)` at M:\Dev\ArxSdk\ARX2027\inc\gearc2d.h:62-65 (`PyGeLine2d` is bound as `"Line2d"` at PyRxCore/PyGeLinearEnt2d.cpp:180).
  Proposed fix: Change the pyi return type to `tuple[bool, PyGe.Line2d, PyGe.AcGeError]`.
- [WARNING] MISSING_BINDING — pyrx/PyGe.pyi:482-506 and PyRxCore/PyGeCurve2d.cpp:602-607 vs M:\Dev\ArxSdk\ARX2027\inc\gearc2d.h:92-96
  Evidence: Neither the pyi `set` overload set nor the binding `set1`-`set6` exposes the 4-argument form `set(cent, radius, startAngle, endAngle)`, although the SDK `set` at gearc2d.h:92-96 defaults `refVec = AcGeVector2d::kXAxis` and `isClockWise = Adesk::kFalse`; the constructor already exposes the equivalent 4-argument form (pyi:424-426, PyRxCore/PyGeCurve2d.cpp:577), so a 4-argument `set` call currently requires supplying `refVec` and `isClockWise` explicitly.
  Proposed fix: Add a `set` wrapper forwarding `(cent, radius, ang1, ang2)` to the SDK `set` with the default `refVec`/`isClockWise`, and add the matching pyi overload.
- [INFO] WRAPPER_BODY — PyRxCore/PyGeCurve2d.cpp:543 vs PyRxCore/PyGeCurve2d.cpp:528
  Evidence: `PyGeCircArc2dpickle::setstate` reports `"Invalid state for CircArc3d"` at PyRxCore/PyGeCurve2d.cpp:543, a copy-paste of the CircArc3d pickle error (PyRxCore/PyGeCurve3d.cpp:665), although the struct at PyRxCore/PyGeCurve2d.cpp:528 is for `CircArc2d` and the state layout/order is otherwise correct.
  Proposed fix: Change the message to `"Invalid state for CircArc2d"`.
- [INFO] TEST_GAP — PyRxCore/PyGeCurve2d.cpp:574 vs AI/Data/tested_classes.json:472-474
  Evidence: The class is listed only as `REVIEW_NEARMISS` with evidence file `test_PyGe/test_CircArc3d.py` (the CircArc3d test), and `AI/Data/classes_without_tests.md:658` notes the same near-miss; no dedicated `test_CircArc2d.py` covers this binding chain.
  Proposed fix: Add a dedicated CircArc2d test covering the constructors, `set`/`setRefVec`, `tangent`, and `intersectWith` overloads.

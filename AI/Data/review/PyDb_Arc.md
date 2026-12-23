---
module: PyDb
class: Arc
verdict: FINDINGS
pyi: pyrx/PyDb.pyi:2669
binding: PyRxCore/PyDbEnts.cpp:2094
---
## Findings
- [BLOCKER] WRAPPER_BODY — PyRxCore/PyDbEnts.cpp:2099 (binding side) vs PyRxCore/PyDbEnts.cpp:2140-2148 (C++/SDK side)
  Evidence: The `.def(init<const AcGePoint3d&, const AcGePoint3d&, const AcGePoint3d&>())` at PyRxCore/PyDbEnts.cpp:2099 matches `__init__(self, p1: PyGe.Point3d, p2: PyGe.Point3d, p3: PyGe.Point3d, /)` at pyrx/PyDb.pyi:2676 and the declaration at PyRxCore/PyDbEnts.h:445, but the body at PyRxCore/PyDbEnts.cpp:2140-2148 builds `AcGeCircArc3d tmp(p1, p2, p3)` and copies only `tmp.center()`, `tmp.radius()`, `tmp.startAng()` and `tmp.endAng()` into a default-constructed `AcDbArc`; it never calls `setNormal(tmp.normal())`. `AcGeCircArc3d` exposes `normal()` (M:\Dev\ArxSdk\ARX2026\inc\gearc3d.h:90-95, 3-point constructor at M:\Dev\ArxSdk\ARX2026\inc\gearc3d.h:40) and `AcDbArc::setNormal(const AcGeVector3d&)` returns `Acad::ErrorStatus` (M:\Dev\ArxSdk\ARX2026\inc\dbents.h:828-831), so for three points not in the XY plane the resulting arc keeps the default (0,0,1) normal while carrying angles measured in `tmp`'s plane frame, and does not pass through the given points. The existing tests only use z=0 points (tests/test_core/test_PyDb/test_Arc.py:10-16, 123-131), where the default normal coincides with `tmp.normal()`, so they do not expose this. The body also discards the `Acad::ErrorStatus` returns of `setCenter`/`setRadius`/`setStartAngle`/`setEndAngle` (M:\Dev\ArxSdk\ARX2026\inc\dbents.h:806, 810, 814, 818), unlike the other `PyDbArc` setters at PyRxCore/PyDbEnts.cpp:2175-2238 which use `PyThrowBadEs`.
  Proposed fix: In `PyDbArc::PyDbArc(const AcGePoint3d& p1, const AcGePoint3d& p2, const AcGePoint3d& p3)` at PyRxCore/PyDbEnts.cpp:2140-2148, add `PyThrowBadEs(impObj()->setNormal(tmp.normal()));` and wrap the other four setter calls in `PyThrowBadEs(...)`, mirroring the sibling setters.

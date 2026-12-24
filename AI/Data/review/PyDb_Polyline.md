---
module: PyDb
class: Polyline
verdict: FINDINGS
pyi: pyrx/PyDb.pyi:23541
binding: PyRxCore/PyDbEnts.cpp:3021
---
## Findings
- [BLOCKER] DEFAULT — PyRxCore/PyDbEnts.cpp:3051 (binding side) vs PyRxCore/PyDbEnts.h:638 (C++/SDK side)
  Evidence: pyi says `addVertexAt(self, index, point2d, bulge: float = 0.0, startWidth: float = -1.0, endWidth: float = -1.0)` at pyrx/PyDb.pyi:23741-23748 and `DS.ARGS` repeats those defaults at PyRxCore/PyDbEnts.cpp:3051, but `DS.ARGS` only builds a doc string (PyRxCore/PyDocString.cpp:18-31) and the `.def` registers no `arg()` defaults. The wrapper `addVertexAt2` requires all five parameters (PyRxCore/PyDbEnts.h:638, body PyRxCore/PyDbEnts.cpp:3325-3327) and `addVertexAt1` accepts only two (PyRxCore/PyDbEnts.cpp:3320-3322), so 3- and 4-argument Python calls match no overload and raise `TypeError`, although the SDK `addVertexAt` defaults `bulge = 0.`, `startWidth = -1.`, `endWidth = -1.` at M:\Dev\ArxSdk\ARX2028\inc\dbpl.h:96-101.
  Proposed fix: Bind `addVertexAt2` with `arg("bulge") = 0.0, arg("startWidth") = -1.0, arg("endWidth") = -1.0` (or add 3- and 4-argument overloads), keeping `addVertexAt1` for the 2-argument form; the pyi already states the intended defaults.
- [BLOCKER] WRAPPER_BODY — PyRxCore/PyDbEnts.cpp:3219 (binding side) vs M:\Dev\ArxSdk\ARX2028\inc\dbpl.h:75 (C++/SDK side)
  Evidence: SDK declares `onSegAt(unsigned int index, const AcGePoint2d& pt2d, double& param) const` (M:\Dev\ArxSdk\ARX2028\inc\dbpl.h:75-76), an in/out parameter set to the point's location on the segment, but the wrapper takes `double param` by value (PyRxCore/PyDbEnts.h:620), copies it to the local `_param`, passes `_param` by reference to the SDK call and returns only the Boolean (PyRxCore/PyDbEnts.cpp:3219-3223). The computed parameter is discarded, so the documented behavior at pyrx/PyDb.pyi:23909-23916 ("param is set to the location of the point on the segment") is unreachable from Python; the pyi signature returns only `-> bool` (pyrx/PyDb.pyi:23909).
  Proposed fix: Return the computed parameter, e.g. change the wrapper to return `std::pair<Adesk::Boolean, double>` (bound as a `tuple[bool, float]`) or use a mutable out-parameter holder, and update the `.def`/`DS.ARGS` and pyi accordingly.
- [WARNING] MISSING_BINDING — PyRxCore/PyDbEnts.cpp:3026 (binding side) vs PyRxCore/PyDbEnts.cpp:3119 (C++/SDK side)
  Evidence: The single `init<const boost::python::list&>()` at PyRxCore/PyDbEnts.cpp:3026 dispatches on the first element's type and accepts `AcGePoint2d` (PyRxCore/PyDbEnts.cpp:3129-3137), `AcGePoint3d` (PyRxCore/PyDbEnts.cpp:3139-3148), tuples (PyRxCore/PyDbEnts.cpp:3150-3162) and nested lists (PyRxCore/PyDbEnts.cpp:3164-3176), but the pyi declares only `__init__(self, pnts: list[PyGe.Point3d], /)` at pyrx/PyDb.pyi:23586-23587 and the hand-entered `ctords` repeats only that form at PyRxCore/PyDbEnts.cpp:3013. Runtime accepts the other element kinds (exercised by tests/test_core/test_PyDb/test_Ployline.py:18-98); only the stub/ctor doc is incomplete.
  Proposed fix: Add `@overload` entries for `list[PyGe.Point2d]`, `list[tuple[float, float]]` and `list[list[float]]` (or an equivalent widened list form) to pyrx/PyDb.pyi:23586 and to the `ctords` string at PyRxCore/PyDbEnts.cpp:3013; no C++ change needed.

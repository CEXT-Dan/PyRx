---
module: PyDb
class: ObjectContextCollection
verdict: FINDINGS
pyi: pyrx/PyDb.pyi:21724
binding: PyRxCore/PyDbObjectContext.cpp:13
---
## Findings
- [BLOCKER] WRAPPER_BODY — PyRxCore/PyDbObjectContext.cpp:25 (binding side) vs PyRxCore/PyDbObjectContext.cpp:114 (C++/SDK side)
  Evidence: `.def("toList", &PyDbObjectContextCollection::toList2, ...)` at PyRxCore/PyDbObjectContext.cpp:25 binds `toList2` (PyRxCore/PyDbObjectContext.cpp:101-123), which accepts a context only on exact class equality `pObjectContext->isA() == pclass` (PyRxCore/PyDbObjectContext.cpp:114). The 0-arg sibling `toList1` (PyRxCore/PyDbObjectContext.cpp:86-99) returns every context from `newIterator()` unfiltered. So `toList(PyDb.ObjectContext)` drops derived contexts such as `AcDbAnnotationScale`, while `toList()` includes them; the `AcDbAnnotationScale` special case at PyRxCore/PyDbObjectContext.cpp:116-117 is reachable only when the requested class is exactly `AcDbAnnotationScale::desc()`.
  Proposed fix: Filter with derived-inclusive matching, e.g. `pObjectContext->isA()->isDerivedFrom(pclass)` (or `pObjectContext->isKindOf(pclass)`), and construct `PyDbAnnotationScale` based on the instance's own class rather than on `pclass`, so `toList(PyDb.ObjectContext)` returns all contexts and `toList(PyDb.AnnotationScale)` returns only annotation scales.
- [WARNING] OVERLOAD — PyRxCore/PyDbObjectContext.cpp:24-25 (binding side) vs pyrx/PyDb.pyi:21752 (C++/SDK side)
  Evidence: The binding exposes two `toList` overloads: `.def("toList", &PyDbObjectContextCollection::toList1)` with no argument (and no `DS.ARGS`) at PyRxCore/PyDbObjectContext.cpp:24, and `.def("toList", &PyDbObjectContextCollection::toList2, ...)` taking a required `PyRxClass` (PyRxCore/PyDbObjectContext.h:33) at PyRxCore/PyDbObjectContext.cpp:25. The `.pyi` presents a single `def toList(self, desc: PyRx.RxClass = PyDb.ObjectContext, /)` at pyrx/PyDb.pyi:21752 with no `@overload` set, implying `toList()` is `toList(PyDb.ObjectContext)` when the two dispatch to different bodies with different filtering.
  Proposed fix: Split the `.pyi` entry into two `@overload` definitions — `toList(self, /)` and `toList(self, desc: PyRx.RxClass, /)` — matching PyRxCore/PyDbObjectContext.cpp:24-25, or make `toList2` the single overload with a real default.
- [WARNING] DEFAULT — PyRxCore/PyDbObjectContext.cpp:25 (binding side) vs PyRxCore/PyDbObjectContext.h:33 (C++/SDK side)
  Evidence: The `DS.ARGS({ "desc:PyRx.RxClass=PyDb.ObjectContext" })` string at PyRxCore/PyDbObjectContext.cpp:25 (repeated as a default at pyrx/PyDb.pyi:21752) claims a default, but `DS.ARGS` returns only a `const char*` docstring (PyRxCore/PyDocString.cpp:18-31) and the `.def` supplies no `arg(...)` default; `toList2(const PyRxClass& _class)` at PyRxCore/PyDbObjectContext.h:33 requires the argument. The 0-arg call works only because the separate `toList1` overload at PyRxCore/PyDbObjectContext.cpp:24 covers the reduced arity, dispatching to the unfiltered body rather than to `toList2` with `PyDb.ObjectContext`.
  Proposed fix: Give `toList2` a real `arg(...)` default (removing the separate `toList1` overload), or drop the `= PyDb.ObjectContext` default claim from the `DS.ARGS` string at PyRxCore/PyDbObjectContext.cpp:25 and from pyrx/PyDb.pyi:21752 and document the two overloads explicitly.
- [INFO] TEST_GAP — PyRxCore/PyDbObjectContext.cpp:13 (binding side) vs AI/Data/classes_without_tests.json:1494-1497 (C++/SDK side)
  Evidence: `PyDb.ObjectContextCollection` is listed in `AI/Data/classes_without_tests.json` at AI/Data/classes_without_tests.json:1494-1497 and has no entry in `AI/Data/tested_classes.json`. Context only, not a defect by itself.
  Proposed fix: Add CAD tests covering the `toList` overloads at PyRxCore/PyDbObjectContext.cpp:24-25, including `toList()` vs `toList(PyDb.ObjectContext)` vs `toList(PyDb.AnnotationScale)` on a collection containing a derived context.

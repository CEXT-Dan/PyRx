---
module: PyDb
class: ErrorStatusException
verdict: FINDINGS
pyi: pyrx/PyDb.pyi:14914
binding: PyRxCore/PyException.cpp:306
---
## Findings
- [BLOCKER] WRAPPER_BODY — PyRxCore/PyException.cpp:318-322 (binding side) vs pyrx/PyDb.pyi:14915-14917 (C++/SDK side)
  Evidence: pyi declares `code`, `message`, and `fullmessage` as instance attributes (no `ClassVar`) at pyrx/PyDb.pyi:14915-14917, and the accessors match those names/types (`code()` returns `Acad::ErrorStatus`, `message()`/`fullmessage()` return `std::string` at PyRxCore/PyException.h:141-144; bodies at PyRxCore/PyException.cpp:293-301 and 325-328, with `code` bound as `PyDb.ErrorStatus` at PyRxCore/PyAcDb.cpp:1444). But `translatePyErrorStatusException` builds `exc_t` from the borrowed exception *type* object (`PyErrorStatusExceptionType`) and assigns `exc_t.attr("code"/"message"/"fullmessage")` at PyRxCore/PyException.cpp:318-321, then `PyErr_SetString(...)` at PyRxCore/PyException.cpp:322 creates a fresh instance. The values therefore become shared class attributes, not per-instance attributes: every caught instance reads the most recently translated values, a stored exception changes when a later `ErrorStatusException` is raised, and `ErrorStatusException.code` is visible on the class itself.
  Proposed fix: Instantiate the exception first, set `code`/`message`/`fullmessage` on that instance, then raise it with `PyErr_SetObject` (instead of assigning attributes to the type object before `PyErr_SetString`).
- [INFO] TEST_GAP — PyRxCore/PyException.cpp:306 (binding side) vs AI/Data/classes_without_tests.json:1282-1285 (C++/SDK side)
  Evidence: `PyDb.ErrorStatusException` is listed in `classes_without_tests.json` at AI/Data/classes_without_tests.json:1282-1285 and has no entry in `tested_classes.json`; context only, not a defect by itself. The registration itself matches: `PyErr_NewException("PyDb.ErrorStatusException", PyExc_RuntimeError, 0)` at PyRxCore/PyException.cpp:307-308 matches `class ErrorStatusException(RuntimeError)` at pyrx/PyDb.pyi:14914, and `makePyErrorStatusExceptionWrapper` registers the translator at PyRxCore/PyException.cpp:335-339 when called from the `PyDb` module init at PyRxCore/PyAcDb.cpp:374.
  Proposed fix: Add a CAD test that triggers an `Acad::ErrorStatus` failure and asserts the caught `ErrorStatusException` exposes the correct per-instance `code`, `message`, and `fullmessage`.

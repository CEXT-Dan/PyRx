---
module: PyRx
class: stderr
verdict: FINDINGS
pyi: pyrx/PyRx.pyi:258
binding: PyRxCore/PyAcRx.cpp:166
---
## Findings
- [BLOCKER] SIG_PYI_VS_DEF — pyrx/PyRx.pyi:264 (binding side) vs PyRxCore/PyAcRx.cpp:168 (C++/SDK side)
  Evidence: pyi says `def write(self, /) -> None` at pyrx/PyRx.pyi:264, but the binding `.def("write", &stderr_redirector::write)` at PyRxCore/PyAcRx.cpp:168 exposes `py_redirector<eStderr>::write(const std::string& text)` at PyRxCore/PyAcRx.cpp:110, which requires one positional `str` argument and returns `void`. A call per the stub, `stderr.write()`, supplies no argument and fails at runtime; the return type (`None` vs `void`) agrees.
  Proposed fix: Change pyrx/PyRx.pyi:264 to `def write(self, text: str, /) -> None` (and optionally add `arg("text")` to the `.def` at PyRxCore/PyAcRx.cpp:168), then regenerate the `.pyi`.
- [BLOCKER] SIG_DEF_VS_CPP — PyRxCore/PyAcRx.cpp:171 (binding side) vs PyRxCore/PyAcRx.cpp:141 (C++/SDK side)
  Evidence: The `stderr` chain binds `.def("isatty", &stdout_redirector::isatty)` at PyRxCore/PyAcRx.cpp:171, i.e. the member of `py_redirector<eStdout>` (typedef at PyRxCore/PyAcRx.cpp:140), into `class_<stderr_redirector>` whose typedef is `py_redirector<eStderr>` at PyRxCore/PyAcRx.cpp:141 — a copy-paste from the `stdout` chain at PyRxCore/PyAcRx.cpp:164. The two template instantiations are distinct types, so the bound member pointer does not belong to the bound class. The underlying body at PyRxCore/PyAcRx.cpp:134-137 ignores `Direction` and returns `false` for both instantiations, so the defect is the wrong-instantiation binding, not a differing return value; `fileno` at PyRxCore/PyAcRx.cpp:170 is correctly bound to `&stderr_redirector::fileno` and returns `2` at PyRxCore/PyAcRx.cpp:128-129.
  Proposed fix: Change PyRxCore/PyAcRx.cpp:171 to `.def("isatty", &stderr_redirector::isatty)`.
- [INFO] TEST_GAP — PyRxCore/PyAcRx.cpp:166 (binding side) vs AI/Data/classes_without_tests.json:2286-2289 (C++/SDK side)
  Evidence: `PyRx.stderr` is listed in AI/Data/classes_without_tests.json:2286-2289 and has no entry in AI/Data/tested_classes.json; no test exercises its bindings (context only; not a defect by itself).
  Proposed fix: Add a dedicated CAD test class for `PyRx.stderr` covering the default constructor, `write`, `flush`, `fileno` (expecting `2`), and `isatty`.

---
module: PyRx
class: stdout
verdict: FINDINGS
pyi: pyrx/PyRx.pyi:266
binding: PyRxCore/PyAcRx.cpp:159
---
## Findings
- [BLOCKER] SIG_PYI_VS_DEF — pyrx/PyRx.pyi:272 (binding side) vs PyRxCore/PyAcRx.cpp:161 (C++/SDK side)
  Evidence: pyi says `def write(self, /) -> None` at pyrx/PyRx.pyi:272, but the binding `.def("write", &stdout_redirector::write)` at PyRxCore/PyAcRx.cpp:161 exposes `py_redirector<eStdout>::write(const std::string& text)` at PyRxCore/PyAcRx.cpp:110, which requires one positional `str` argument and returns `void`. A call per the stub, `stdout.write()`, supplies no argument and fails at runtime; the return type (`None` vs `void`) agrees.
  Proposed fix: Change pyrx/PyRx.pyi:272 to `def write(self, text: str, /) -> None` (and optionally add `arg("text")` to the `.def` at PyRxCore/PyAcRx.cpp:161), then regenerate the `.pyi`.
- [BLOCKER] SIG_DEF_VS_CPP — PyRxCore/PyAcRx.cpp:163 (binding side) vs PyRxCore/PyAcRx.cpp:126 (C++/SDK side)
  Evidence: The `stdout` chain binds `.def("fileno", &stderr_redirector::fileno)` at PyRxCore/PyAcRx.cpp:163, i.e. the member of `py_redirector<eStderr>` (typedef at PyRxCore/PyAcRx.cpp:141), into `class_<stdout_redirector>` whose typedef is `py_redirector<eStdout>` at PyRxCore/PyAcRx.cpp:140. `py_redirector::fileno()` at PyRxCore/PyAcRx.cpp:126-132 returns `2` when `Direction == eStderr` (lines 128-129) and `1` otherwise (lines 130-131), so `stdout.fileno()` returns `2` (stderr's descriptor) instead of `1`. The two template instantiations are distinct types, so the bound member pointer does not belong to the bound class. The sibling `stderr` chain correctly binds `&stderr_redirector::fileno` at PyRxCore/PyAcRx.cpp:170, and `stdout`'s `write`/`flush`/`isatty` bindings at PyRxCore/PyAcRx.cpp:161-164 use `&stdout_redirector::` correctly.
  Proposed fix: Change PyRxCore/PyAcRx.cpp:163 to `.def("fileno", &stdout_redirector::fileno)`.
- [INFO] TEST_GAP — PyRxCore/PyAcRx.cpp:159 (binding side) vs AI/Data/classes_without_tests.json:2290-2293 (C++/SDK side)
  Evidence: `PyRx.stdout` is listed in AI/Data/classes_without_tests.json:2290-2293 and has no entry in AI/Data/tested_classes.json; no test exercises its bindings (context only; not a defect by itself).
  Proposed fix: Add a dedicated CAD test class for `PyRx.stdout` covering the default constructor, `write`, `flush`, `fileno` (expecting `1`), and `isatty`.

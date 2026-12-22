---
module: PyGs
class: KernelDescriptor
verdict: FINDINGS
pyi: pyrx/PyGs.pyi:110
binding: PyRxCore/PyGsView.cpp:10
---
## Findings
- [BLOCKER] SIG_PYI_VS_DEF — pyrx/PyGs.pyi:117 (binding side) vs PyRxCore/PyGsView.h:14 and PyRxCore/PyGsView.cpp:21-24 (C++/SDK side)
  Evidence: pyi says `def addSupport(self, /) -> None: ...` (pyrx/PyGs.pyi:117) with no parameter, but the `.def("addSupport", &PyGsKernelDescriptor::addSupport)` at PyRxCore/PyGsView.cpp:11 binds `void addSupport(const std::string& capability) const` (PyRxCore/PyGsView.h:14), implemented at PyRxCore/PyGsView.cpp:21-24 forwarding `AcUniqueString::Intern(utf8_to_wstr(capability).c_str())` to `impObj()->addSupport(...)`, matching the SDK `void addSupport(const AcUniqueString::value capability)` at M:\Dev\ArxSdk\ARX2026\inc\gs.h:1187. Calling `addSupport()` with no argument per the stub fails at runtime; the required positional `capability` string is missing from the stub.
  Proposed fix: Change pyrx/PyGs.pyi:117 to `def addSupport(self, capability: str, /) -> None: ...` (regenerating the stub from the binary if it is generated), and optionally add `arg("capability")` to the `.def` at PyRxCore/PyGsView.cpp:11.
- [INFO] TEST_GAP — PyRxCore/PyGsView.cpp:10 (binding side) vs AI/Data/classes_without_tests.json:2214-2217 (C++/SDK side)
  Evidence: `PyGs` / `KernelDescriptor` is listed in AI/Data/classes_without_tests.json:2214-2217 and has no entry in AI/Data/tested_classes.json; context only, not a defect by itself.
  Proposed fix: Add a CAD test exercising `KernelDescriptor.addSupport(capability)` and `KernelDescriptor.className()`.

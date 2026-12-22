---
module: PyBr
class: Shell
verdict: FINDINGS
pyi: pyrx/PyBr.pyi:614
binding: PyRxCore/PyBrEntity.cpp:761
---
## Findings
- [INFO] TEST_GAP — PyRxCore/PyBrEntity.cpp:761 (binding side) vs AI/Data/classes_without_tests.json:498-501 (C++/SDK side)
  Evidence: `Shell` is listed in AI/Data/classes_without_tests.json:498-501 and has no entry in AI/Data/tested_classes.json; context only, not a defect by itself. The bindings themselves match across layers: `init<>` at PyRxCore/PyBrEntity.cpp:762 matches the no-arg `__init__` at pyrx/PyBr.pyi:615, with the owning constructor delegating with `, true` at PyRxCore/PyBrEntity.cpp:770-773; `getComplex`/`getType` at PyRxCore/PyBrEntity.cpp:763-764 match pyrx/PyBr.pyi:629-630, the declarations at PyRxCore/PyBrEntity.h:206-207, and the wrapper bodies at PyRxCore/PyBrEntity.cpp:790-802 forwarding to the SDK `AcBrShell::getComplex(AcBrComplex&) const` / `getType(AcBr::ShellType&) const` at M:\Dev\ArxSdk\BRXSDK_PYRX_V27_1_05\utils\brep\inc\AcBr\AcBrShell.h:20-21 (with `ShellType` values 0/1/2 at M:\Dev\ArxSdk\BRXSDK_PYRX_V27_1_05\utils\brep\inc\AcBr\AcBrGlobal.h:104-109 matching pyrx/PyBr.pyi:676-679); `className`/`desc` at PyRxCore/PyBrEntity.cpp:765-766 are static and return `"AcBrShell"` / `AcBrShell::desc()` at PyRxCore/PyBrEntity.cpp:804-812.
  Proposed fix: Add a CAD test exercising `Shell()`, `getComplex()`/`getType()`, and static `className()`/`desc()`.

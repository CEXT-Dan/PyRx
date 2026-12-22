---
module: PyBr
class: ComplexShellTraverser
verdict: FINDINGS
pyi: pyrx/PyBr.pyi:90
binding: PyRxCore/PyBrTraverser.cpp:612
---
## Findings
- [BLOCKER] WRAPPER_BODY — PyRxCore/PyBrTraverser.cpp:620 vs M:\Dev\ArxSdk\ARX2028\utils\brep\inc\brcstrav.h:106
  Evidence: `.def("className", ...)` at PyRxCore/PyBrTraverser.cpp:620 binds `PyBrComplexShellTraverser::className()` at PyRxCore/PyBrTraverser.cpp:684-687, which returns `std::string{ "AcBrBrComplexShellTraverser" }` (duplicated `Br`). The SDK class is `AcBrComplexShellTraverser` at M:\Dev\ArxSdk\ARX2028\utils\brep\inc\brcstrav.h:106, and `desc()` at PyRxCore/PyBrTraverser.cpp:679-682 correctly forwards to `AcBrComplexShellTraverser::desc()`. The `.pyi` at pyrx/PyBr.pyi:93-94 only types the return as `str`, so the wrong name is not caught there.
  Proposed fix: Change the returned literal at PyRxCore/PyBrTraverser.cpp:686 to `"AcBrComplexShellTraverser"`.
- [BLOCKER] WRAPPER_BODY — PyRxCore/PyBrTraverser.cpp:625-632 vs PyRxCore/PyRxObject.cpp:36-38
  Evidence: The owning constructors at PyRxCore/PyBrTraverser.cpp:625-632 delegate with `new AcBrComplexShellTraverser()` / `new AcBrComplexShellTraverser(src)` and omit `, true`, so they resolve to the single-argument `const AcRxObject*` constructor at PyRxCore/PyBrTraverser.cpp:635-638, which delegates to `PyBrTraverser(const AcRxObject*)` at PyRxCore/PyBrTraverser.cpp:28-31 and then to `PyRxObject(const AcRxObject*)` at PyRxCore/PyRxObject.cpp:36-38, which wraps the pointer with `PyRxObjectDeleter(false, false)` (non-owning). Every heap-allocated traverser created via `init<>` at PyRxCore/PyBrTraverser.cpp:613 (and via the copy constructor) is therefore never deleted. All sibling traversers in the same file pass `, true`, e.g. `PyBrEdgeLoopTraverser` at PyRxCore/PyBrTraverser.cpp:715-717.
  Proposed fix: Add `, true` to both delegating constructors at PyRxCore/PyBrTraverser.cpp:626 and PyRxCore/PyBrTraverser.cpp:631, e.g. `: PyBrComplexShellTraverser(new AcBrComplexShellTraverser(), true)`.
- [INFO] TEST_GAP — PyRxCore/PyBrTraverser.cpp:612 (binding side) vs AI/Data/classes_without_tests.json:410-413 (C++/SDK side)
  Evidence: `ComplexShellTraverser` is listed in AI/Data/classes_without_tests.json:410-413 and has no entry in AI/Data/tested_classes.json; context only, not a defect by itself. The remaining bindings match across layers: `init<>` at PyRxCore/PyBrTraverser.cpp:613 matches the no-arg `__init__` at pyrx/PyBr.pyi:91; `setComplexAndShell`/`setComplexTraverser`/`setComplex`/`getComplex`/`setShell`/`getShell` at PyRxCore/PyBrTraverser.cpp:614-619 match pyrx/PyBr.pyi:105-110, the declarations at PyRxCore/PyBrTraverser.h:188-193, and the wrapper bodies at PyRxCore/PyBrTraverser.cpp:645-677 forwarding to the SDK `AcBrComplexShellTraverser` methods at M:\Dev\ArxSdk\ARX2028\utils\brep\inc\brcstrav.h:118-123 (including the two `setComplex` overloads, distinguished as `setComplexTraverser` for the `AcBrBrepComplexTraverser` overload).
  Proposed fix: Add a CAD test covering the constructor, `getComplex`/`getShell`, `setComplex`/`setComplexAndShell`/`setComplexTraverser`/`setShell`, and static `className()`/`desc()`.

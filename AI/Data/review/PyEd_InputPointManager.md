---
module: PyEd
class: InputPointManager
verdict: FINDINGS
pyi: pyrx/PyEd.pyi:2507
binding: PyRxCore/PyEdInput.cpp:15
---
## Findings
- [BLOCKER] SIG_DEF_VS_CPP — PyRxCore/PyEdInput.cpp:29 (binding side) vs PyRxCore/PyEdInput.h:34 (C++/SDK side)
  Evidence: pyi says `enableMultiSubentPathSelection(self, /) -> None` at pyrx/PyEd.pyi:2516 and the `.def` at PyRxCore/PyEdInput.cpp:29 uses `DS.ARGS()` with no parameter, but the wrapper takes `bool bEnable` at PyRxCore/PyEdInput.h:34, forwards it at PyRxCore/PyEdInput.cpp:103-105, and the SDK declares `void enableMultiSubentPathSelection(bool bEnable) = 0` at M:\Dev\ArxSdk\ARX2028\inc\acedinpt.h:178 with no default. A zero-argument call as advertised in the pyi therefore fails at runtime.
  Proposed fix: Add `bEnable : bool` to `DS.ARGS` at PyRxCore/PyEdInput.cpp:29, then regenerate pyrx/PyEd.pyi:2516 so the stub shows the required parameter.
- [WARNING] MISSING_BINDING — PyRxCore/PyEdInput.cpp:24 (binding side) vs M:\Dev\ArxSdk\ARX2028\inc\acedinpt.h:153 (C++/SDK side)
  Evidence: The chain binds `turnOffForcedPick` at PyRxCore/PyEdInput.cpp:24 (wrapper at PyRxCore/PyEdInput.h:29) and pyrx/PyEd.pyi:2525, but there is no `turnOnForcedPick` binding, wrapper declaration at PyRxCore/PyEdInput.h:21-34, or pyi entry; the SDK declares `virtual Acad::ErrorStatus turnOnForcedPick() = 0` at M:\Dev\ArxSdk\ARX2028\inc\acedinpt.h:153.
  Proposed fix: Add a `bool turnOnForcedPick() const` wrapper mirroring `turnOffForcedPick` (`== eOk`) at PyRxCore/PyEdInput.h:29 and PyRxCore/PyEdInput.cpp:78-81, bind it next to PyRxCore/PyEdInput.cpp:24, and regenerate pyrx/PyEd.pyi.
- [WARNING] MISSING_BINDING — PyRxCore/PyEdInput.cpp:18 (binding side) vs M:\Dev\ArxSdk\ARX2028\inc\acedinpt.h:69 (C++/SDK side)
  Evidence: The chain binds only `hasFilter` at PyRxCore/PyEdInput.cpp:18, whose body at PyRxCore/PyEdInput.cpp:48-51 returns `impObj()->currentPointFilter() != nullptr` as a `bool`; no binding, wrapper declaration at PyRxCore/PyEdInput.h:21-34, or pyi entry returns the active filter itself. The SDK declares `virtual AcEdInputPointFilter* currentPointFilter() const = 0` at M:\Dev\ArxSdk\ARX2028\inc\acedinpt.h:69, so the registered `InputPointFilter` object is unreachable from Python.
  Proposed fix: Add a `currentPointFilter` wrapper and `.def` returning the active `InputPointFilter` (or `None` when there is none), then regenerate pyrx/PyEd.pyi.
- [WARNING] MISSING_BINDING — PyRxCore/PyEdInput.cpp:15 (binding side) vs M:\Dev\ArxSdk\ARX2028\inc\acedinpt.h:97 (C++/SDK side)
  Evidence: The `class_<PyEdInputPointManager>` chain at PyRxCore/PyEdInput.cpp:15-30, the wrapper class at PyRxCore/PyEdInput.h:21-34, and pyrx/PyEd.pyi:2507-2527 contain no `addInputContextReactor`, `removeInputContextReactor`, `addSubSelectFilter`, or `removeSubSelectFilter`, and no PyRxCore wrapper exists for `AcEdInputContextReactor` or `AcEdSubSelectFilter`. The SDK declares all four at M:\Dev\ArxSdk\ARX2028\inc\acedinpt.h:97, M:\Dev\ArxSdk\ARX2028\inc\acedinpt.h:105, M:\Dev\ArxSdk\ARX2028\inc\acedinpt.h:189-190, and M:\Dev\ArxSdk\ARX2028\inc\acedinpt.h:199-200.
  Proposed fix: Add PyRxCore wrappers for `AcEdInputContextReactor` and `AcEdSubSelectFilter`, then add the four wrappers/bindings mirroring `addPointMonitor`/`removePointMonitor` (PyRxCore/PyEdInput.cpp:19-20, 53-61), and regenerate pyrx/PyEd.pyi.
- [INFO] TEST_GAP — PyRxCore/PyEdInput.cpp:15 (binding side) vs AI/Data/classes_without_tests.json:1866-1869 (C++/SDK side)
  Evidence: `InputPointManager` is listed in AI/Data/classes_without_tests.json:1866-1869 and has no entry in AI/Data/tested_classes.json (context only; not a defect by itself).
  Proposed fix: Add a CAD test exercising all 14 bound methods from a document's input point manager, including the `enableMultiSubentPathSelection` argument.

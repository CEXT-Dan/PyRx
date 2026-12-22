---
module: PyGs
class: GraphicsKernel
verdict: FINDINGS
pyi: pyrx/PyGs.pyi:47
binding: PyRxCore/PyGsView.cpp:43
---
## Findings
- [WARNING] MISSING_BINDING — PyRxCore/PyGsView.cpp:43 (binding side) vs PyRxCore/PyGsView.h:32 and PyRxCore/PyGsView.cpp:65-68 (C++/SDK side)
  Evidence: The `class_<PyGsGraphicsKernel>` chain at PyRxCore/PyGsView.cpp:43-47 binds only `addRef`, `delRef`, and `className`, and the `.pyi` slice at pyrx/PyGs.pyi:47-57 likewise omits `isCompatibleWith`. C++ declares `bool isCompatibleWith(const PyGsKernelDescriptor& descriptor) const` at PyRxCore/PyGsView.h:32 and implements it correctly at PyRxCore/PyGsView.cpp:65-68 (`impObj()->isCompatibleWith(*descriptor.impObj())`), matching the SDK `virtual bool isCompatibleWith(const AcGsKernelDescriptor& descriptor) const = 0` at M:\Dev\ArxSdk\ARX2027\inc\gs.h:1252 (BRX V27: M:\Dev\ArxSdk\BRXSDK_PYRX_V27_1_05\inc\AcGs\AcGsGraphicsKernel.h:34). The wrapper is therefore dead code, unreachable from Python.
  Proposed fix: Add `.def("isCompatibleWith", &PyGsGraphicsKernel::isCompatibleWith)` to the chain at PyRxCore/PyGsView.cpp:43-47 and add `def isCompatibleWith(self, descriptor: PyGs.KernelDescriptor, /) -> bool: ...` to pyrx/PyGs.pyi:47-57.
- [INFO] TEST_GAP — PyRxCore/PyGsView.cpp:43 (binding side) vs AI/Data/classes_without_tests.json:2203-2204 (C++/SDK side)
  Evidence: `GraphicsKernel` is listed in `classes_without_tests.json` at AI/Data/classes_without_tests.json:2203-2204 and has no entry in `tested_classes.json`; context only, not a defect by itself.
  Proposed fix: Add a CAD test covering `addRef`/`delRef`/`className` and, once bound, `isCompatibleWith`.

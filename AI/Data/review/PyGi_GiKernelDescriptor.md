---
module: PyGi
class: GiKernelDescriptor
verdict: FINDINGS
pyi: pyrx/PyGi.pyi:810
binding: PyRxCore/PyGiGraphicsKernel.cpp:9
---
## Findings
- [BLOCKER] SIG_PYI_VS_DEF — pyrx/PyGi.pyi:819 (binding side) vs PyRxCore/PyGiGraphicsKernel.cpp:10 (binding side) / PyRxCore/PyGiGraphicsKernel.h:13 (C++/SDK side)
  Evidence: pyi declares `supports(self, /) -> bool` with no parameter, but `.def("supports", &PyGiKernelDescriptor::supports, DS.ARGS(13289))` binds a wrapper declared as `bool supports(const PyGiKernelDescriptor& desc) const` (PyRxCore/PyGiGraphicsKernel.h:13), implemented at PyRxCore/PyGiGraphicsKernel.cpp:20-23 as `impObj()->supports(*desc.impObj())`, matching the SDK overload `bool supports(const AcGiKernelDescriptor& desc) const` at M:\Dev\ArxSdk\ARX2027\inc\acgi.h:698. A caller following the pyi (`supports()`) will fail at runtime; the required `GiKernelDescriptor` argument is missing from the type stub.
  Proposed fix: regenerate/fix the `.pyi` to `def supports(self, desc: GiKernelDescriptor, /) -> bool:` (and give the `.def` an explicit `arg("desc")` if a name is desired); do not change the wrapper, which correctly forwards to the SDK descriptor overload.
- [INFO] TEST_GAP — PyRxCore/PyGiGraphicsKernel.cpp:9 (binding side) vs AI/Data/classes_without_tests.json:2146-2149 (C++/SDK side)
  Evidence: `PyGi` / `GiKernelDescriptor` is listed in `classes_without_tests.json` at AI/Data/classes_without_tests.json:2146-2149 and has no entry in `tested_classes.json`; context only, not a defect by itself. The rest of the binding matches: `no_init` at PyRxCore/PyGiGraphicsKernel.cpp:9 matches the raising `__init__` at pyrx/PyGi.pyi:811-815, static `className` at PyRxCore/PyGiGraphicsKernel.cpp:11 matches pyrx/PyGi.pyi:817-818 and returns `"AcGiKernelDescriptor"` at PyRxCore/PyGiGraphicsKernel.cpp:26-29.
  Proposed fix: Add a CAD test exercising `supports(other_descriptor)` and static `className()` on a descriptor obtained from `GiGraphicsKernel.getDescriptor()`.

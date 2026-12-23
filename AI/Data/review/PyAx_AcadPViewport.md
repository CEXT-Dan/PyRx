---
module: PyAx
class: AcadPViewport
verdict: FINDINGS
pyi: pyrx/PyAx.pyi:4535
binding: PyRxCore/PyAcadEntity.cpp:399
---
## Findings
- [BLOCKER] SIG_PYI_VS_DEF — PyRxCore/PyAcadEntity.cpp:437 and pyrx/PyAx.pyi:4551 (binding side) vs PyRxCore/PyAcadEntity.cpp:666-669 and PyRxCore/PyAcadEntity.h:220 (C++/SDK side)
  Evidence: pyi says `display(self, /) -> None` at pyrx/PyAx.pyi:4551 and `.def("display", &PyAcadPViewport::display, DS.ARGS())` at PyRxCore/PyAcadEntity.cpp:437 declares only `self` in the doc-string. The C++ wrapper is `void display(bool bStatus) const` at PyRxCore/PyAcadEntity.h:220 / PyRxCore/PyAcadEntity.cpp:666-669, forwarding to `PyIAcadPViewportImpl::Display(bool)` at PyRxCore/PyAcadEntityImpl.cpp:632-634, which calls SDK `IAcadPViewport::Display(VARIANT_BOOL bStatus)` at M:\Dev\ArxSdk\ARX2027\inc-x64\axdb.h:48091-48092. A call per the stub, `display()`, therefore lacks the required argument at runtime.
  Proposed fix: Change the binding to `DS.ARGS({ "bStatus:bool" })` and the stub to `def display(self, bStatus: bool, /) -> None: ...`.
- [WARNING] SIG_PYI_VS_DEF — PyRxCore/PyAcadEntity.cpp:416 and pyrx/PyAx.pyi:4580 (binding side) vs PyRxCore/PyAcadEntity.h:199 and PyRxCore/PyAcAx.cpp:492 (C++/SDK side)
  Evidence: `DS.ARGS({ "scale_value:PyAx.AcviewportScale" })` at PyRxCore/PyAcadEntity.cpp:416 and `setStandardScale(self, scale_value: PyAx.AcviewportScale, /)` at pyrx/PyAx.pyi:4580 spell the enum `AcviewportScale` (lowercase `v`). The C++ wrapper takes `PyAcViewportScale` at PyRxCore/PyAcadEntity.h:199, the enum is registered as `"AcViewportScale"` at PyRxCore/PyAcAx.cpp:492, the stub defines `class AcViewportScale` at pyrx/PyAx.pyi:1554, and the getter `standardScale` correctly returns `AcViewportScale` at pyrx/PyAx.pyi:4597. The runtime function pointer is correct, so this is doc/stub-only drift propagated from `DS.ARGS`.
  Proposed fix: Change the `DS.ARGS` entry to `"scale_value:PyAx.AcViewportScale"` and correct pyrx/PyAx.pyi:4580 to `PyAx.AcViewportScale`.
- [INFO] TEST_GAP — PyRxCore/PyAcadEntity.cpp:399 (binding side) vs AI/Data/classes_without_tests.json:214-217 (test inventory side)
  Evidence: `PyAx.AcadPViewport` is listed in AI/Data/classes_without_tests.json:214-217 and has no entry in AI/Data/tested_classes.json; context only, not a defect by itself. Apart from the two findings above, the binding chain at PyRxCore/PyAcadEntity.cpp:399-465 matches the pyi slice at pyrx/PyAx.pyi:4535-4608 and the declarations at PyRxCore/PyAcadEntity.h:176-251, and the wrapper/impl bodies forward to the corresponding `IAcadPViewport` accessors at M:\Dev\ArxSdk\ARX2027\inc-x64\axdb.h:47976-48166.
  Proposed fix: Add a CAD test exercising the getters/setters, `display(bStatus)`, `setStandardScale`, and static `cast`/`className`.

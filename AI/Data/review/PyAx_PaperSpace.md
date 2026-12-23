---
module: PyAx
class: PaperSpace
verdict: FINDINGS
pyi: pyrx/PyAx.pyi:6690
binding: PyRxCore/PyAcadApplication.cpp:860
---
## Findings
- [BLOCKER] SIG_PYI_VS_DEF — pyrx/PyAx.pyi:6697 vs PyRxCore/PyAcadApplication.h:238 (and PyRxCore/PyAcadApplication.cpp:872)
  Evidence: pyi says `def addPViewport(self, /) -> AcadPViewport: ...` with no parameters; the binding at PyRxCore/PyAcadApplication.cpp:861 passes `DS.ARGS()` with no argument list and no `arg()` keywords (doc-string only, see PyRxCore/PyDocString.h:8), while C++ declares `addPViewport(const AcGePoint3d& center, double width, double height)` and implements it forwarding `(center, width, height)` in order to `impObj()->AddPViewport(...)`. The SDK declaration `IAcadPaperSpace::AddPViewport(VARIANT center, double width, double height, IAcadPViewport** pPViewport)` at M:\Dev\ArxSdk\ARX2028\inc-x64\acadi.h:105884 confirms three required parameters and no defaults. Wrapper/Impl forwarding order is correct (PyRxCore/PyAcadApplicationImpl.cpp:821-826); only the published signature/doc is wrong.
  Proposed fix: Change the binding to `DS.ARGS({ "center: PyGe.Point3d", "width: float", "height: float" })` (adding `arg()` names if keyword binding is desired) and regenerate/fix the `.pyi` to `def addPViewport(self, center: PyGe.Point3d, /, width: float, height: float, /) -> AcadPViewport: ...` (matching the C++ order/types).
- [INFO] TEST_GAP — PyRxCore/PyAcadApplication.cpp:860 vs AI/Data/classes_without_tests.json:402
  Evidence: The class is bound at PyRxCore/PyAcadApplication.cpp:860, but AI/Data/classes_without_tests.json:402-405 lists `PyAx.PaperSpace` as having no tests. Context only; not a defect by itself.
  Proposed fix: Add a CAD test exercising `addPViewport` with a center/width/height (which would also expose the signature drift above).

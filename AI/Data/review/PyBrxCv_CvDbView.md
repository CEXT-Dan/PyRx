---
module: PyBrxCv
class: CvDbView
verdict: FINDINGS
pyi: pyrx/PyBrxCv.pyi:3738
binding: PyRxCore/PyBrxCvDbAlignments.cpp:206
---
## Findings
- [BLOCKER] WRAPPER_BODY — PyRxCore/PyBrxCvDbAlignments.cpp:238 (binding side) vs PyRxCore/PyBrxCvDbAlignments.cpp:394-396 (C++/SDK side)
  Evidence: pyi says `desc() -> PyRx.RxClass` at pyrx/PyBrxCv.pyi:3752-3769 and the `.def` at PyRxCore/PyBrxCvDbAlignments.cpp:238 binds `&PyBrxCvDbView::desc`, but the body at PyRxCore/PyBrxCvDbAlignments.cpp:394-396 returns `PyRxClass(BrxCvDbCurve::desc(), false)` instead of `BrxCvDbView::desc()`. `PyBrxCvDbView` derives from `PyBrxCvDbEntity`, not `CvDbCurve` (PyRxCore/PyBrxCvDbAlignments.h:77), and the SDK declares `BrxCvDbView` with `ACDB_DECLARE_MEMBERS(BrxCvDbView)` at M:\Dev\ArxSdk\BRXSDK_PYRX_V27_1_05\inc\BrxSpecific\civil\BrxCvDbAlignments.h:84-87. The sibling `PyBrxCvDbVAlignmentView::desc` at PyRxCore/PyBrxCvDbAlignments.cpp:480-482 and `cloneFrom` at PyRxCore/PyBrxCvDbAlignments.cpp:401 both use their own class's `desc()`.
  Proposed fix: Change PyRxCore/PyBrxCvDbAlignments.cpp:396 to `return PyRxClass(BrxCvDbView::desc(), false);`
- [INFO] TEST_GAP — PyRxCore/PyBrxCvDbAlignments.cpp:206 (binding side) vs AI/Data/classes_without_tests.json:1090-1093 (C++/SDK side)
  Evidence: `CvDbView` is listed in AI/Data/classes_without_tests.json:1090-1093 and has no entry in AI/Data/tested_classes.json; context only, not a defect by itself. Apart from the `desc` finding above, the binding matches across layers: the four `init` overloads at PyRxCore/PyBrxCvDbAlignments.cpp:207-210 match the constructors at PyRxCore/PyBrxCvDbAlignments.h:80-83 and the collapsed signature at pyrx/PyBrxCv.pyi:3739-3745; the 24 methods at PyRxCore/PyBrxCvDbAlignments.cpp:212-235 match pyrx/PyBrxCv.pyi:3747-3790, the declarations at PyRxCore/PyBrxCvDbAlignments.h:87-110, and the SDK `BrxCvDbView` methods at M:\Dev\ArxSdk\BRXSDK_PYRX_V27_1_05\inc\BrxSpecific\civil\BrxCvDbAlignments.h:93-137, with wrapper bodies at PyRxCore/PyBrxCvDbAlignments.cpp:269-387 forwarding the correct receiver, argument, and return; the static `className`/`cloneFrom`/`cast` bindings at PyRxCore/PyBrxCvDbAlignments.cpp:237,239-240 match pyrx/PyBrxCv.pyi:3750-3755,3770-3775 and PyRxCore/PyBrxCvDbAlignments.h:112-115.
  Proposed fix: Add a CAD test exercising `CvDbView` at PyRxCore/PyBrxCvDbAlignments.cpp:206-241 (e.g. `graphCount`/`graphAt`/`addGraph`/`removeGraph`, `origin`/`baseElevation`/`verticalScale`/`horizontalScale`/`length`/`height` getters and setters, `toWCS*`/`fromWCS*`, and static `desc`/`className`/`cloneFrom`/`cast`).

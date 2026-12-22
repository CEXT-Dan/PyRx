---
module: PyEd
class: DrawJig
verdict: FINDINGS
pyi: pyrx/PyEd.pyi:1504
binding: PyRxCore/PyJig.cpp:296
---
## Findings
- [WARNING] MISSING_BINDING — PyRxCore/PyJig.cpp:296 (binding side) vs M:\Dev\ArxSdk\ARX2022\inc\dbjig.h:105 (C++/SDK side)
  Evidence: The `class_<PyDrawJig>` chain at PyRxCore/PyJig.cpp:296-322 and the `PyDrawJig` declaration at PyRxCore/PyJig.h:51-84 bind no `append`, and pyrx/PyEd.pyi:1504-1527 declares none, yet the SDK `AcEdJig::append()` returns `AcDbObjectId` (M:\Dev\ArxSdk\ARX2022\inc\dbjig.h:105) and the sibling `PyJig` binds it via `appendwr` at PyRxCore/PyJig.cpp:22 and PyRxCore/PyJig.cpp:170-173. `PyDrawJig::entity()` returns `this` (PyRxCore/PyJig.cpp:524-527), so `append()` is meaningful for a `DrawJig`.
  Proposed fix: Add a `PyDrawJig::appendwr()` mirroring `PyJig::appendwr` (`PyDbObjectId(this->append())`), declare it in PyRxCore/PyJig.h, bind `.def("append", &PyDrawJig::appendwr, DS.ARGS())`, then regenerate the `.pyi`.
- [WARNING] WRAPPER_BODY — PyRxCore/PyJig.cpp:410-411 (binding side) vs pyrx/PyEd.pyi:1512 (C++/SDK side)
  Evidence: `PyDrawJig::acquireStringWr` returns `boost::python::make_tuple()` (an empty tuple) in the `#else` branch at PyRxCore/PyJig.cpp:410-411, contradicting the declared `tuple[PyEd.DragStatus, str]` at pyrx/PyEd.pyi:1512 and the SDK `acquireString` overloads at M:\Dev\ArxSdk\ARX2022\inc\dbjig.h:114-116. All supported `*_TARGET <= 270` builds take the buffer or `AcString` branches (PyRxCore/PyJig.cpp:399-407, macros defined for `<= 270` at PyRxCore/StdAfx.h:58-108), so the empty-tuple return is a latent defect for a future `> 270` or unrecognized target rather than a live failure on supported builds.
  Proposed fix: Make the `#else` branch use a `wchar_t value[2049]` buffer like the `*_TARGET270` branch at PyRxCore/PyJig.cpp:399-402, or throw instead of returning an empty tuple; do not silently return `make_tuple()`.
- [INFO] TEST_GAP — PyRxCore/PyJig.cpp:296 (binding side) vs AI/Data/classes_without_tests.json:1846-1849 (C++/SDK side)
  Evidence: `PyEd.DrawJig` is listed in `AI/Data/classes_without_tests.json` at AI/Data/classes_without_tests.json:1846-1849 and has no entry in `tested_classes.json`; context only, not a defect by itself.
  Proposed fix: Add a CAD test exercising `DrawJig()` construction, `sampler`/`update` overrides, `acquireAngle`/`acquireDist`/`acquirePoint` (both arities), `acquireString`, `keywordList`/`dispPrompt` round-trips, `specialCursorType`/`userInputControls`, `worldDraw`/`viewportDraw`, and `drag`.

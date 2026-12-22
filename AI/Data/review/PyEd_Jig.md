---
module: PyEd
class: Jig
verdict: FINDINGS
pyi: pyrx/PyEd.pyi:2547
binding: PyRxCore/PyJig.cpp:14
---
## Findings
- [WARNING] WRAPPER_BODY — PyRxCore/PyJig.cpp:207-209 (binding side) vs pyrx/PyEd.pyi:2555 (C++/SDK side)
  Evidence: `PyJig::acquireStringWr` returns `boost::python::make_tuple()` (an empty tuple) in the `#else` branch at PyRxCore/PyJig.cpp:207-209, contradicting the declared `tuple[PyEd.DragStatus, str]` at pyrx/PyEd.pyi:2555 and the SDK `acquireString(AcString &s)` at M:\Dev\ArxSdk\ARX2027\inc\dbjig.h:117. All supported `*_TARGET <= 270` builds take the buffer or `AcString` branches (PyRxCore/PyJig.cpp:198-205, macros defined for `<= 270` at PyRxCore/StdAfx.h:58-108), so the empty-tuple return is a latent defect for a future `> 270` or unrecognized target rather than a live failure on supported builds.
  Proposed fix: Make the `#else` branch use the `AcString` overload like PyRxCore/PyJig.cpp:202-205, or throw instead of returning an empty tuple; do not silently return `make_tuple()`.
- [WARNING] DEFAULT — PyRxCore/PyJig.cpp:18, 29, 31, 33 (binding side) vs PyRxCore/PyJig.h:21, 33, 35, 37 (C++/SDK side)
  Evidence: The `Wr2` `.def` entries for `drag` (PyRxCore/PyJig.cpp:18), `acquireAngle` (PyRxCore/PyJig.cpp:29), `acquireDist` (PyRxCore/PyJig.cpp:31), and `acquirePoint` (PyRxCore/PyJig.cpp:33) claim defaults in `DS.ARGS` (`"style: PyEd.DragStyle = ..."` / `"basePnt: PyGe.Point3d = ..."`), but no `.def` supplies an `arg(...) = ...` default and the wrapper declarations take the parameter as required (PyRxCore/PyJig.h:21, 33, 35, 37). The SDK likewise declares separate 0-argument and 1-argument overloads with no default (M:\Dev\ArxSdk\ARX2027\inc\dbjig.h:104-105, 118-123). The short forms currently work only because the preceding undocumented `Wr1` overloads at PyRxCore/PyJig.cpp:16, 28, 30, 32 cover the reduced arity, and the `.pyi` collapses each pair into a single signature with a default (pyrx/PyEd.pyi:2550-2560).
  Proposed fix: Remove the `= ...` claim from the `Wr2` `DS.ARGS` entries and split the `.pyi` into explicit `@overload`s for the 0-argument and 1-argument forms (or document that the `Wr1` overload supplies the short form), so the DS/pyi default is not claimed by a binding that does not implement it.
- [INFO] OVERLOAD — PyRxCore/PyJig.cpp:17-19 (binding side) vs M:\Dev\ArxSdk\BRXSDK_PYRX_V27_1_05\inc\AcEd\AcEdJig.h:94-95 (C++/SDK side)
  Evidence: The `drag(style)` binding `dragwr2` at PyRxCore/PyJig.cpp:17-19 is guarded by `#if !defined(_BRXTARGET270)`, and `StdAfx.h` defines `_BRXTARGET270` for every `_BRXTARGET <= 270` (PyRxCore/StdAfx.h:93-95), so it is absent on BricsCAD V27 builds. The guard is SDK-justified: the BRX V27 SDK declares only `DragStatus drag()` (M:\Dev\ArxSdk\BRXSDK_PYRX_V27_1_05\inc\AcEd\AcEdJig.h:94-95), with no `drag(const AcEdDragStyle&)` overload (cf. ARX2027 at M:\Dev\ArxSdk\ARX2027\inc\dbjig.h:104-105). The `.pyi` still advertises `drag(style: PyEd.DragStyle = ...)` unconditionally at pyrx/PyEd.pyi:2560.
  Proposed fix: No binding change needed; document the BricsCAD V27 exclusion (or emit a per-host stub) so the `.pyi` does not claim the `style` overload on that host.
- [INFO] TEST_GAP — PyRxCore/PyJig.cpp:14 (binding side) vs AI/Data/classes_without_tests.json:1879-1881 (C++/SDK side)
  Evidence: `PyEd.Jig` is listed in `AI/Data/classes_without_tests.json` at AI/Data/classes_without_tests.json:1879-1881 and has no entry in `tested_classes.json`; context only, not a defect by itself.
  Proposed fix: Add a CAD test exercising `Jig(entity)` construction, `sampler`/`update` overrides, `acquireAngle`/`acquireDist`/`acquirePoint` (both arities), `acquireString`, `append`, `keywordList`/`dispPrompt` round-trips, `specialCursorType`/`userInputControls`, and `drag` (both arities where available).

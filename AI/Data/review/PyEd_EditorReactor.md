---
module: PyEd
class: EditorReactor
verdict: FINDINGS
pyi: pyrx/PyEd.pyi:2328
binding: PyRxCore/PyEditorReactor.cpp:17
---
Reviewed in slices: `PyEditorReactor.cpp:17-110` (binding chain), `112-966` (CAD overrides), `968-2361` (Wr dispatch); `PyEditorReactor.h` in full; SDK `M:\Dev\ArxSdk\ARX2028\inc\aced.h` and `rxevent.h`.

## Findings
- [BLOCKER] WRAPPER_BODY — PyRxCore/PyEditorReactor.cpp:408 vs PyRxCore/PyEditorReactor.cpp:47
  Evidence: `endInsert()` dispatch calls `abortInsertWr(to)`; the `.def("endInsert", &PyEditorReactor::endInsertWr)` binding (line 47) and `endInsertWr` (line 1369) are never reached from the CAD override, so a Python `endInsert` override is never invoked and the `abortInsert` override is invoked instead. `PyEditorReactor.h:54` declares the CAD `endInsert` override.
  Proposed fix: Call `endInsertWr(to)` in `PyEditorReactor::endInsert`.

- [BLOCKER] WRAPPER_BODY — PyRxCore/PyEditorReactor.cpp:1134 vs PyRxCore/PyEditorReactor.cpp:32
  Evidence: `beginDxfOutWr` receives `filename` and `version` (header `PyEditorReactor.h:141`) and the CAD override passes all three (line 240), but dispatches only `pyFunc(db)`. The `.def` at line 32 and pyi `pyrx/PyEd.pyi:2350-2352` advertise `(db, filename, version)`; SDK 3-arg form is at `M:\Dev\ArxSdk\ARX2028\inc\rxevent.h:94-95`.
  Proposed fix: Dispatch `pyFunc(db, filename, version)`.

- [BLOCKER] WRAPPER_BODY — PyRxCore/PyEditorReactor.cpp:1150 vs PyRxCore/PyEditorReactor.cpp:33
  Evidence: `abortDxfOutWr` receives `filename` and `version` (header `PyEditorReactor.h:142`) and the CAD override passes all three (line 250), but dispatches only `pyFunc(db)`. The `.def` at line 33 and pyi `pyrx/PyEd.pyi:2334-2336` advertise `(db, filename, version)`; SDK 3-arg form is at `M:\Dev\ArxSdk\ARX2028\inc\rxevent.h:99-100`.
  Proposed fix: Dispatch `pyFunc(db, filename, version)`.

- [BLOCKER] WRAPPER_BODY — PyRxCore/PyEditorReactor.cpp:1166 vs PyRxCore/PyEditorReactor.cpp:34
  Evidence: `dxfOutCompleteWr` receives `filename` and `version` (header `PyEditorReactor.h:143`) and the CAD override passes all three (line 260), but dispatches only `pyFunc(db)`. The `.def` at line 34 and pyi `pyrx/PyEd.pyi:2386-2388` advertise `(db, filename, version)`; SDK 3-arg form is at `M:\Dev\ArxSdk\ARX2028\inc\rxevent.h:104-105`.
  Proposed fix: Dispatch `pyFunc(db, filename, version)`.

- [WARNING] WRAPPER_BODY — PyRxCore/PyEditorReactor.cpp:1360 vs PyRxCore/PyEditorReactor.h:245
  Evidence: Both the no-override branch (line 1360) and the `catch` branch (line 1364) of `abortInsertWr` set `reg_otherInsert = false` instead of `reg_abortInsert`. The CAD `abortInsert` guard at line 393 uses `reg_abortInsert`, so `abortInsert` is never disabled and `otherInsert` is disabled spuriously.
  Proposed fix: Set `reg_abortInsert = false` in both branches.

- [WARNING] WRAPPER_BODY — PyRxCore/PyEditorReactor.cpp:1686 vs PyRxCore/PyEditorReactor.h:264
  Evidence: The `catch` branch of `abortRestoreWr` sets `reg_endRestore = false` instead of `reg_abortRestore` (the no-override branch at line 1682 is correct). The CAD `abortRestore` guard at line 584 uses `reg_abortRestore`, so an exception leaves `abortRestore` enabled and disables `endRestore` instead.
  Proposed fix: Set `reg_abortRestore = false` in the `catch` branch.

- [WARNING] SIG_DEF_VS_CPP — PyRxCore/PyEditorReactor.cpp:93 vs PyRxCore/PyEditorReactor.h:108
  Evidence: `.def` DS.ARGS and pyi `pyrx/PyEd.pyi:2367-2370` name the first parameter `dbTo`, but the C++ CAD override and `Wr` take the source database (`AcDbDatabase* pFrom`, `PyDbDatabase& pFrom`); SDK `M:\Dev\ArxSdk\ARX2028\inc\rxevent.h:138` confirms `beginWblockObjects` takes the source database.
  Proposed fix: Rename the DS.ARGS/pyi argument from `dbTo` to `dbFrom` (or `pFrom`).

- [WARNING] SIG_DEF_VS_CPP — PyRxCore/PyEditorReactor.cpp:88 vs PyRxCore/PyEditorReactor.h:99
  Evidence: `.def` DS.ARGS and pyi `pyrx/PyEd.pyi:2403` name the first parameter `hwndDocFrame`, but the C++ CAD override and `Wr` take `hwndMainFrame` (SDK `M:\Dev\ArxSdk\ARX2028\inc\aced.h:469`).
  Proposed fix: Rename the DS.ARGS/pyi argument from `hwndDocFrame` to `hwndMainFrame`.

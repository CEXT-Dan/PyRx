---
module: PyAp
class: CmdFlags
verdict: FINDINGS
pyi: pyrx/PyAp.pyi:171
binding: PyRxCore/PyAcAp.cpp:71
---
## Findings
- [INFO] TEST_GAP — PyRxCore/PyAcAp.cpp:71 (binding side) vs AI/Data/classes_without_tests.json:6-9 (C++/SDK side)
  Evidence: `CmdFlags` is listed in AI/Data/classes_without_tests.json:6-9 and has no entry in AI/Data/tested_classes.json; context only, not a defect by itself. The binding itself matches across layers: all 20 `def_readonly` bindings at PyRxCore/PyAcAp.cpp:72-91 match the 20 `int` class attributes at pyrx/PyAp.pyi:172-191 as a set, each binding `CmdFlags::k<NAME>` for the attribute `<NAME>`; the header declares each as `inline static int k<NAME> = ACRX_CMD_<NAME>` at PyRxCore/PyRxModuleLoader.h:7-26, and the SDK defines every `ACRX_CMD_<NAME>` macro at M:\Dev\ArxSdk\ARX2023\inc\accmd-defs.h:31-65 (MODAL, TRANSPARENT, USEPICKSET, REDRAW, NOPERSPECTIVE, NOMULTIPLE, NOTILEMODE, NOPAPERSPACE, NOOEM, UNDEFINED, INPROGRESS, DEFUN, NOINTERNALLOCK, DOCREADLOCK, DOCEXCLUSIVELOCK, SESSION, INTERRUPTIBLE, NOHISTORY, NO_UNDO_MARKER, NOBEDIT), so no constant is swapped or misnamed. The chain at PyRxCore/PyAcAp.cpp:71 has neither `init<>` nor `no_init`, so the default constructor of the trivially-default-constructible struct applies, matching `__init__` at pyrx/PyAp.pyi:192; `DS.ARGS()` with no argument names (PyDocString.h:8, default helpkey -1) is appropriate for parameterless constants.
  Proposed fix: Add a CAD test exercising the `CmdFlags` constants at PyRxCore/PyAcAp.cpp:72-91 (e.g. asserting `PyAp.CmdFlags.MODAL`, `TRANSPARENT`, `NO_UNDO_MARKER`, and `NOBEDIT` have the SDK bit values from M:\Dev\ArxSdk\ARX2023\inc\accmd-defs.h:31-65).

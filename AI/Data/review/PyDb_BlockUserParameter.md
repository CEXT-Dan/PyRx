---
module: PyDb
class: BlockUserParameter
verdict: FINDINGS
pyi: pyrx/PyDb.pyi:4827
binding: PyRxCore/PyDbEval.cpp:952
---
## Findings
- [WARNING] SIG_DEF_VS_CPP — PyRxCore/PyDbEval.cpp:952 (binding side) vs PyRxCore/PyDbEval.h:215 (C++/SDK side)
  Evidence: Binding declares `class_<PyDbDbBlockUserParameter, bases<PyDbEvalExpr>>`, but the C++ class derives from `PyDbEvalConnectable` (which itself derives from `PyDbEvalExpr` at PyRxCore/PyDbEval.h:191), matching SDK `AcDbEvalConnectable : public AcDbEvalExpr` at M:\Dev\ArxSdk\ARX2017\inc\dbeval.h:1967. The `.pyi` at pyrx/PyDb.pyi:4827 mirrors the binding (`PyDb.EvalExpr`) and omits the intermediate `EvalConnectable` base, so `isinstance(..., PyDb.EvalConnectable)` is false for instances.
  Proposed fix: Change the binding to `bases<PyDbEvalConnectable>` and the `.pyi` base to `PyDb.EvalConnectable`.
- [WARNING] OVERLOAD — PyRxCore/PyDbEval.cpp:953-955 (binding side) vs pyrx/PyDb.pyi:4828-4830 (C++/SDK side)
  Evidence: Binding and header (PyRxCore/PyDbEval.h:240-242) expose three `__init__` arities `{0, 1, 2}`: `init<>()`, `init<const PyDbObjectId&>()`, `init<const PyDbObjectId&, AcDb::OpenMode>`. The `.pyi` exposes only a single `__init__(self, id, mode = PyDb.OpenMode.kForRead)`, omitting the no-argument constructor and requiring `id`. The `mode` default on the 2-argument binding at PyRxCore/PyDbEval.cpp:955 is only a `DS.ARGS` doc string (no `arg()` default); a 1-argument call dispatches via `init<const PyDbObjectId&>()` at PyRxCore/PyDbEval.cpp:954, whose constructor opens with `kForRead` at PyRxCore/PyDbEval.cpp:987-991.
  Proposed fix: Expand the `.pyi` to three `@overload` `__init__` forms — `()`, `(id)`, `(id, mode)` — with no default on `mode` in the 3-argument form, matching the binding/header arity set.
- [INFO] WRAPPER_BODY — PyRxCore/PyDbEval.cpp:1083 (binding side) vs PyRxCore/PyDbEval.h:233 (C++/SDK side)
  Evidence: `assocVarId()` uses the hard-coded literal `memoryFiler.seek(19, SEEK_SET)`, while the named constant `kAssocVarId = 19` is used by `setAssocVarId()` at PyRxCore/PyDbEval.cpp:1099. The value is correct; only the inconsistency is noteworthy.
  Proposed fix: Use `kAssocVarId` in `assocVarId()` at PyRxCore/PyDbEval.cpp:1083.
- [INFO] TEST_GAP — PyRxCore/PyDbEval.cpp:952 (binding side) vs AI/Data/classes_without_tests.json:1182-1185 (C++/SDK side)
  Evidence: `PyDb.BlockUserParameter` is listed in `AI/Data/classes_without_tests.json:1182-1185` and has no entry in `AI/Data/tested_classes.json`; context only, not a defect by itself.
  Proposed fix: Add a CAD test constructing/opening a `BlockUserParameter` and round-tripping `name`/`setName`, `showProperties`/`setShowProperties`, `assocVarId`/`setAssocVarId`, `parameterType`/`setParameterType`, and `userVarDescription`/`setUserVarDescription`.

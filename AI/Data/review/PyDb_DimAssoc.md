---
module: PyDb
class: DimAssoc
verdict: FINDINGS
pyi: pyrx/PyDb.pyi:11444
binding: PyRxCore/PyDbDimAssoc.cpp:26
---
## Findings
- [BLOCKER] SIG_PYI_VS_DEF — pyrx/PyDb.pyi:11489 vs PyRxCore/PyDbDimAssoc.cpp:36
  Evidence: pyi `assocFlag(self, ptType: int, /) -> int` at pyrx/PyDb.pyi:11488-11492, but the binding at PyRxCore/PyDbDimAssoc.cpp:36 binds `PyDbDimAssoc::assocFlag2`, declared `bool assocFlag2(int ptType) const` at PyRxCore/PyDbDimAssoc.h:31 and implemented as `return impObj()->assocFlag(ptType);` at PyRxCore/PyDbDimAssoc.cpp:121-124, matching SDK `bool assocFlag(int ptType) const` at M:\Dev\ArxSdk\ARX2028\inc\dbdimassoc.h:85. The no-arg overload correctly returns `int` (pyi:11484 vs SDK `int assocFlag(void)` at dbdimassoc.h:86), so only the `ptType` overload is mistyped.
  Proposed fix: Change the `ptType` overload in pyrx/PyDb.pyi:11489 to `-> bool` (regenerate the stub from the binding if the stub is generated).
- [WARNING] SIG_DEF_VS_CPP — PyRxCore/PyDbDimAssoc.cpp:60 vs PyRxCore/PyDbDimAssoc.cpp:286
  Evidence: The `post` binding's `DS.ARGS` spells the second parameter `isAcive : bool=True` at PyRxCore/PyDbDimAssoc.cpp:60, and the typo is reproduced in pyrx/PyDb.pyi:11542 (`isAcive: bool = True`), but the wrapper parameter is `isActive` at PyRxCore/PyDbDimAssoc.cpp:286 (declared at PyRxCore/PyDbDimAssoc.h:56) and the SDK parameter is `isActive` at M:\Dev\ArxSdk\ARX2028\inc\dbdimassoc.h:104-106. Runtime impact is nil (positional-only `/`, no `arg()` names), so this is a doc/stub-only drift.
  Proposed fix: Correct `isAcive` to `isActive` in the `DS.ARGS` at PyRxCore/PyDbDimAssoc.cpp:60 and regenerate pyrx/PyDb.pyi:11542.
- [INFO] TEST_GAP — PyRxCore/PyDbDimAssoc.cpp:26 vs AI/Data/classes_without_tests.json:1248
  Evidence: `PyDb.DimAssoc` is listed in `classes_without_tests.json` at AI/Data/classes_without_tests.json:1246-1249 and has no entry in `tested_classes.json`; context only, not a defect by itself.
  Proposed fix: Add a CAD test exercising the `DimAssoc` bindings, at minimum `assocFlag(ptType)` (bool return) and `post(id, isActive)`.

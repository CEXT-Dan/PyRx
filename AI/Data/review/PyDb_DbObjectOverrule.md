---
module: PyDb
class: DbObjectOverrule
verdict: FINDINGS
pyi: pyrx/PyDb.pyi:10735
binding: PyRxCore/PyDbOverrule.cpp:15
---
## Findings
- [BLOCKER] WRAPPER_BODY — PyRxCore/PyDbOverrule.cpp:99 (binding side) vs PyRxCore/PyDbOverrule.h:64 (C++/SDK side)
  Evidence: `PyDbObjectOverrule::wblockClone` guards dispatch with `if (!reg_deepClone)` at PyRxCore/PyDbOverrule.cpp:99, a copy of the `deepClone` guard at PyRxCore/PyDbOverrule.cpp:89. It should test the dedicated `reg_wblockClone` flag declared at PyRxCore/PyDbOverrule.h:64 and cleared only by `wblockCloneWr` at PyRxCore/PyDbOverrule.cpp:246 and PyRxCore/PyDbOverrule.cpp:252 (whereas `reg_deepClone` is cleared by `deepCloneWr` at PyRxCore/PyDbOverrule.cpp:216 and PyRxCore/PyDbOverrule.cpp:222). Once any `deepClone` call finds no Python override, `reg_deepClone` becomes false and subsequent `wblockClone` calls go straight to `AcDbObjectOverrule::wblockClone` at PyRxCore/PyDbOverrule.cpp:100, bypassing `wblockCloneWr` at PyRxCore/PyDbOverrule.cpp:101 and any Python `wblockClone` override; the SDK `wblockClone` signature at M:\Dev\ArxSdk\ARX2025\inc\dbobjectoverrule.h:143-147 matches the `wblockCloneWr` call, so only the guard flag is wrong. All other entry points use their own flag (`reg_isApplicable` at PyRxCore/PyDbOverrule.cpp:45, `reg_open` at PyRxCore/PyDbOverrule.cpp:53, `reg_close` at PyRxCore/PyDbOverrule.cpp:62, `reg_cancel` at PyRxCore/PyDbOverrule.cpp:71, `reg_erase` at PyRxCore/PyDbOverrule.cpp:80).
  Proposed fix: Change `if (!reg_deepClone)` at PyRxCore/PyDbOverrule.cpp:99 to `if (!reg_wblockClone)`. No binding or `.pyi` change is needed.
- [INFO] TEST_GAP — PyRxCore/PyDbOverrule.cpp:15 (binding side) vs AI/Data/classes_without_tests.json:1222-1225 (C++/SDK side)
  Evidence: `PyDb` / `DbObjectOverrule` is listed in AI/Data/classes_without_tests.json:1222-1225 and has no entry in AI/Data/tested_classes.json; context only, not a defect by itself.
  Proposed fix: Add a CAD test exercising `DbObjectOverrule()` construction, Python overrides of `isApplicable`/`open`/`close`/`cancel`/`erase`/`deepClone`/`wblockClone`, the `base*` helpers, and `className`/`desc`, including a `wblockClone` override after a `deepClone` call with no override.

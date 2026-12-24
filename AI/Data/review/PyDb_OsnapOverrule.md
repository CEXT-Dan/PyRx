---
module: PyDb
class: OsnapOverrule
verdict: FINDINGS
pyi: pyrx/PyDb.pyi:22200
binding: PyRxCore/PyDbOverrule.cpp:319
---
## Findings
- [BLOCKER] WRAPPER_BODY — PyRxCore/PyDbOverrule.cpp:495 vs PyRxCore/PyDbOverrule.h:148
  Evidence: `PyDbOsnapOverrule::getOsnapPointsWr` catch block sets `reg_isApplicable = false` at PyRxCore/PyDbOverrule.cpp:495, although its dispatcher checks `reg_getOsnapPoints` at PyRxCore/PyDbOverrule.cpp:395 and the flag is declared at PyRxCore/PyDbOverrule.h:148. The correct pattern is in `isApplicableWr` at PyRxCore/PyDbOverrule.cpp:444,450 and `isContentSnappableWr` at PyRxCore/PyDbOverrule.cpp:462,468. After a Python exception, `isApplicable` is permanently disabled while `getOsnapPoints` keeps retrying the failing override.
  Proposed fix: Change PyRxCore/PyDbOverrule.cpp:495 to `reg_getOsnapPoints = false;`.
- [BLOCKER] WRAPPER_BODY — PyRxCore/PyDbOverrule.cpp:518 vs PyRxCore/PyDbOverrule.h:149
  Evidence: `PyDbOsnapOverrule::getOsnapPointsXWr` catch block sets `reg_isApplicable = false` at PyRxCore/PyDbOverrule.cpp:518, although its dispatcher checks `reg_getOsnapPointsXform` at PyRxCore/PyDbOverrule.cpp:421 and the flag is declared at PyRxCore/PyDbOverrule.h:149. The no-override branch correctly sets `reg_getOsnapPointsXform = false` at PyRxCore/PyDbOverrule.cpp:513. After a Python exception, `isApplicable` is permanently disabled while `getOsnapPointsX` keeps retrying the failing override.
  Proposed fix: Change PyRxCore/PyDbOverrule.cpp:518 to `reg_getOsnapPointsXform = false;`.
- [INFO] TEST_GAP — PyRxCore/PyDbOverrule.cpp:319 vs AI/Data/classes_without_tests.json:1519
  Evidence: `PyDb` / `OsnapOverrule` is listed in AI/Data/classes_without_tests.json:1519-1521 and has no entry in AI/Data/tested_classes.json; context only, not a defect by itself.
  Proposed fix: Add a CAD test exercising `OsnapOverrule()` construction, Python overrides of `isApplicable`/`isContentSnappable`/`getOsnapPoints`/`getOsnapPointsX`, `base*` counterparts, and `className`/`desc`.

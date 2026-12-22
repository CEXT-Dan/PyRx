---
module: PyGe
class: Entity3d
verdict: FINDINGS
pyi: pyrx/PyGe.pyi:2131
binding: PyRxCore/PyGeEntity3d.cpp:12
---
## Findings
- [BLOCKER] SIG_PYI_VS_DEF — pyrx/PyGe.pyi:2164 vs PyRxCore/PyGeEntity3d.cpp:28 (C++: PyRxCore/PyGeEntity3d.h:34, PyRxCore/PyGeEntity3d.cpp:178-184)
  Evidence: pyi says `def keepAlive(self, /) -> None` with no parameter, and the binding uses `DS.ARGS()` with no argument list and no `arg()` default, but the wrapper takes a required `bool flag` (`keepAlive(bool flag)` in the header, body forwards `flag` to `setKeepAlive(flag)`). Calling `keepAlive()` as the pyi shows would fail at runtime; `keepAlive(True)`/`keepAlive(False)` work but are undocumented in the pyi. (SDK has no `keepAlive`; this is a wrapper-only API, cf. `PyRxCore/PyEdSelectionSet.cpp:77` and `PyRxCore/PyRxObject.cpp:17`, whose pyi entries do declare `flag: bool`.)
  Proposed fix: Change the pyi to `def keepAlive(self, flag: bool, /) -> None: ...` and the binding at PyRxCore/PyGeEntity3d.cpp:28 to `DS.ARGS({ "flag : bool" })`, then regenerate the `.pyi`.
- [INFO] TEST_GAP — PyRxCore/PyGeEntity3d.cpp:12 vs AI/Data/classes_without_tests.json:1966-1969
  Evidence: `Entity3d` is listed in `classes_without_tests.json` and has no entry in `tested_classes.json`; context only, not a defect by itself.
  Proposed fix: Add a CAD test covering `keepAlive(flag)` and the overload pairs (`isEqualTo`/`rotateBy`/`scaleBy`/`isOn` with and without the trailing argument).

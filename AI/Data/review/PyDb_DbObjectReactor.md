---
module: PyDb
class: DbObjectReactor
verdict: FINDINGS
pyi: pyrx/PyDb.pyi:10798
binding: PyRxCore/PyDbObject.cpp:1461
---
## Findings
- [INFO] TEST_GAP — PyRxCore/PyDbObject.cpp:1461 (binding side) vs AI/Data/classes_without_tests.json:1226-1229 (C++/SDK side)
  Evidence: `DbObjectReactor` is listed in `AI/Data/classes_without_tests.json:1226-1229` and has no entry in `AI/Data/tested_classes.json`; context only, not a defect by itself. The binding itself matches across layers: the `class_<PyDbObjectReactor, bases<PyRxObject>>` chain at PyRxCore/PyDbObject.cpp:1461-1476 matches pyrx/PyDb.pyi:10798-10824 (`__init__`, `cancelled`, `copied`, `erased`, `goodbye`, `openedForModify`, `modified`, `subObjModified`, `modifyUndone`, `modifiedXData`, `unappended`, `reappended`, `objectClosed`, static `desc`, static `className`; `__reduce__` at pyrx/PyDb.pyi:10800 is the generated stub entry, not a separate `.def`), with `DS.ARGS` argument names/types matching the pyi (e.g. `erased` at PyRxCore/PyDbObject.cpp:1465 vs pyrx/PyDb.pyi:10815, `objectClosed` at PyRxCore/PyDbObject.cpp:1474 vs pyrx/PyDb.pyi:10820). Each SDK-facing `PyDbObjectReactorImpl` override at PyRxCore/PyDbObject.cpp:1290-1422 forwards in SDK order against the SDK declarations at M:\Dev\ArxSdk\ARX2027\inc\dbmain.h:2462-2482 (all 12 virtuals, e.g. `copied` :2469-2470, `erased` :2471-2472, `objectClosed` :2482), and each Python-facing wrapper at PyRxCore/PyDbObject.cpp:1485-1697 forwards its arguments in order via `get_override` to the same-named override and clears the matching `reg_*` flag on missing override or exception, matching the declarations at PyRxCore/PyDbObject.h:232-251. `init<>` at PyRxCore/PyDbObject.cpp:1462 matches the default constructor at PyRxCore/PyDbObject.h:235 / PyRxCore/PyDbObject.cpp:1480-1483, `desc()` returns `PyRxClass(AcDbObjectReactor::desc(), false)` at PyRxCore/PyDbObject.cpp:1689-1692, and `className()` returns `"AcDbObjectReactor"` at PyRxCore/PyDbObject.cpp:1694-1697.
  Proposed fix: Add a CAD test subclassing `DbObjectReactor`, overriding the notification methods, registering it via `addReactor`, and verifying each override is dispatched.

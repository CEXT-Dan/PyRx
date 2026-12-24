---
module: PyDb
class: ObjectContextManager
verdict: FINDINGS
pyi: pyrx/PyDb.pyi:21755
binding: PyRxCore/PyDbObjectContext.cpp:148
---
## Findings
- [INFO] TEST_GAP — PyRxCore/PyDbObjectContext.cpp:148 (binding side) vs AI/Data/classes_without_tests.json:1498-1501 (C++/SDK side)
  Evidence: `ObjectContextManager` is listed in AI/Data/classes_without_tests.json:1498-1501 and has no entry in AI/Data/tested_classes.json; context only, not a defect by itself. The binding itself matches across layers: the `class_<PyDbObjectContextManager, bases<PyRxObject>>` chain at PyRxCore/PyDbObjectContext.cpp:148-154 (`no_init`, `registerContextCollection`, `unregisterContextCollection`, `contextCollection`, static `desc`/`className`) matches the `.pyi` slice at pyrx/PyDb.pyi:21755-21778 (`__init__` raising, `contextCollection(name: str) -> ObjectContextCollection`, `registerContextCollection(name: str, collection: PyDb.ObjectContextCollection) -> None`, `unregisterContextCollection(name: str) -> None`, static `desc`/`className`; `__reduce__` is inherited from the base, not this chain) and the declarations at PyRxCore/PyDbObjectContext.h:45-58. Wrapper bodies at PyRxCore/PyDbObjectContext.cpp:162-185 forward in the correct order/receiver to the SDK `AcDbObjectContextManager` at M:\Dev\ArxSdk\ARX2028\inc\dbObjectContextManager.h:88-90 (`registerContextCollection`), :105-106 (`unregisterContextCollection`), and :125-126 (`contextCollection`, `const`), via `utf8_to_wstr(...).c_str()` for the `const AcString&` and `pCollection.impObj()` for the raw collection pointer, with `PyThrowBadEs` converting the `Acad::ErrorStatus` returns to `None`; `desc`/`className` bodies at PyRxCore/PyDbObjectContext.cpp:177-185 return `AcDbObjectContextManager::desc()` / `"AcDbObjectContextManager"`. No defaults, properties, or overloads exist in any layer.
  Proposed fix: Add a CAD test exercising `contextCollection`, `registerContextCollection`, `unregisterContextCollection`, and static `desc`/`className` at PyRxCore/PyDbObjectContext.cpp:149-153.

---
module: PyDb
class: UnderlayLayer
verdict: FINDINGS
pyi: pyrx/PyDb.pyi:33199
binding: PyRxCore/PyDbUnderlayReference.cpp:12
---
## Findings
- [INFO] TEST_GAP — PyRxCore/PyDbUnderlayReference.cpp:12 (binding side) vs AI/Data/classes_without_tests.json:1779-1780 (C++/SDK side)
  Evidence: `PyDb.UnderlayLayer` is listed in AI/Data/classes_without_tests.json:1779-1780 and has no entry in AI/Data/tested_classes.json; context only, not a defect by itself. The binding itself matches across layers: `init<>` at PyRxCore/PyDbUnderlayReference.cpp:13 matches `__init__()` at pyrx/PyDb.pyi:33200 and the default constructor at PyRxCore/PyDbUnderlayReference.h:16; `name`/`state`/`setName`/`setState` at PyRxCore/PyDbUnderlayReference.cpp:14-17 match the signatures at pyrx/PyDb.pyi:33211, 33223, 33215, and 33219 and the declarations at PyRxCore/PyDbUnderlayReference.h:19-22, with `DS.ARGS({ "name : str" }, 16377)` and `DS.ARGS({ "state : bool" }, 16378)` matching the `.pyi` parameter names. Wrapper bodies at PyRxCore/PyDbUnderlayReference.cpp:30-48 call the correct SDK members: `name()` returns `wstr_to_utf8(imp.name())` vs SDK `AcString name() const` at M:\Dev\ArxSdk\ARX2025\inc\dbunderlayhost.h:39; `state()` returns `imp.state() == AcUnderlayLayer::kOn` vs SDK `State state() const` with `kOff=0, kOn=1` at M:\Dev\ArxSdk\ARX2025\inc\dbunderlayhost.h:35-40; `setName()` passes the UTF-8-converted name to `imp.setName(...)` vs SDK `Acad::ErrorStatus setName(const AcString& name)` at M:\Dev\ArxSdk\ARX2025\inc\dbunderlayhost.h:41 (the `const wchar_t*` argument converts via the `AcString(const wchar_t*)` constructor at M:\Dev\ArxSdk\ARX2025\inc\AcString.h:197); and `setState()` maps `bool` to `kOn`/`kOff` vs SDK `Acad::ErrorStatus setState(State state)` at M:\Dev\ArxSdk\ARX2025\inc\dbunderlayhost.h:42. No parameter, return, default, or copy-paste mismatch was found.
  Proposed fix: Add a CAD test exercising `PyDb.UnderlayLayer` at PyRxCore/PyDbUnderlayReference.cpp:13-17 (e.g. `name()`/`setName()` and `state()`/`setState(True/False)` round-trips).

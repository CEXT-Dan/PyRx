---
module: PyAx
class: AcadDictionaries
verdict: FINDINGS
pyi: pyrx/PyAx.pyi:2371
binding: PyRxCore/PyAcadDbObject.cpp:1776
---
## Findings
- [BLOCKER] SIG_PYI_VS_DEF — PyRxCore/PyAcadDbObject.cpp:1780 (binding side) vs PyRxCore/PyAcadDbObject.cpp:1810-1816 (C++/SDK side)
  Evidence: pyi says `items(self, /) -> list[PyAx.AcadDictionary]` at pyrx/PyAx.pyi:2387, but the `.def` at PyRxCore/PyAcadDbObject.cpp:1780 binds `PyAcadDictionaries::items`, declared at PyRxCore/PyAcadDbObject.h:503, whose body appends `PyAcadObject{ item }` at PyRxCore/PyAcadDbObject.cpp:1815. The underlying `PyIAcadDictionariesImpl::GetIter` at PyRxCore/PyAcadDbObjectImpl.cpp:1607 QueryInterfaces `IID_IAcadObject` and wraps results in `PyIAcadObjectImpl` at PyRxCore/PyAcadDbObjectImpl.cpp:1609, so callers receive `AcadObject`, not `AcadDictionary`. By contrast, `add` correctly returns `PyAcadDictionary` at PyRxCore/PyAcadDbObject.cpp:1805-1807 against SDK `Add(BSTR Name, IAcadDictionary **pDimStyle)` at M:\Dev\ArxSdk\ARX2012\inc-x64\axdb.h:18974-18976.
  Proposed fix: Make `GetIter` yield `PyIAcadDictionaryImpl` (QueryInterface `IID_IAcadDictionary`, defined at M:\Dev\ArxSdk\ARX2012\inc-x64\axdb.h:4414) and have `items()` append `PyAcadDictionary`; alternatively downgrade pyrx/PyAx.pyi:2387 to `list[PyAx.AcadObject]`.
- [BLOCKER] SIG_PYI_VS_DEF — PyRxCore/PyAcadDbObject.cpp:1784 (binding side) vs PyRxCore/PyAcadDbObject.cpp:1837-1855 (C++/SDK side)
  Evidence: pyi says `__iter__(self, /) -> Iterator[PyAx.AcadDictionary]` at pyrx/PyAx.pyi:2378, but the `.def` at PyRxCore/PyAcadDbObject.cpp:1784 binds `range(&PyAcadDictionaries::begin, &PyAcadDictionaries::end)`, whose `begin`/`end` return `std::vector<PyAcadObject>::iterator` at PyRxCore/PyAcadDbObject.h:509-510 and PyRxCore/PyAcadDbObject.cpp:1846-1855. `filliterator` at PyRxCore/PyAcadDbObject.cpp:1837-1844 fills `m_iterable` with `PyAcadObject{ item }` from the same generic `GetIter` at PyRxCore/PyAcadDbObjectImpl.cpp:1591-1609, so iteration yields `AcadObject`, not `AcadDictionary`.
  Proposed fix: Change `m_iterable`/`begin`/`end`/`filliterator` to `PyAcadDictionary` (with the `GetIter` fix above); alternatively downgrade pyrx/PyAx.pyi:2378 to `Iterator[PyAx.AcadObject]`.
- [INFO] TEST_GAP — PyRxCore/PyAcadDbObject.cpp:1776 (binding side) vs AI/Data/classes_without_tests.json:74-77 (test inventory side)
  Evidence: `PyAx.AcadDictionaries` is listed in `AI/Data/classes_without_tests.json:74-77` and has no entry in `AI/Data/tested_classes.json`; context only, not a defect by itself. The remaining bindings at PyRxCore/PyAcadDbObject.cpp:1776-1785 match pyrx/PyAx.pyi:2371-2387, PyRxCore/PyAcadDbObject.h:494-511, and the wrapper/impl bodies at PyRxCore/PyAcadDbObject.cpp:1788-1855 and PyRxCore/PyAcadDbObjectImpl.cpp:1563-1623 against `IAcadDictionaries` at M:\Dev\ArxSdk\ARX2012\inc-x64\axdb.h:18964-18976.
  Proposed fix: Add a CAD test exercising `count`, `add`, `item`, `items`, iteration, `cast`, and static `className` for `PyAx.AcadDictionaries`.

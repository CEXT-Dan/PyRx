---
module: PyAx
class: AcadLineTypes
verdict: FINDINGS
pyi: pyrx/PyAx.pyi:4133
binding: PyRxCore/PyAcadDbObject.cpp:1428
---
## Findings
- [WARNING] MISSING_BINDING — PyRxCore/PyAcadDbObject.cpp:1428 (binding side) vs M:\Dev\ArxSdk\ARX2026\inc-x64\axdb.h:20479-20481 (C++/SDK side)
  Evidence: The `class_<...>` chain at PyRxCore/PyAcadDbObject.cpp:1428-1437 binds only `count`, `add`, `item`, `items`, `cast`, `className`, `__getitem__`, and `__iter__`, and the pyi slice at pyrx/PyAx.pyi:4133-4149 has no corresponding method. The SDK `IAcadLineTypes::Load(BSTR Name, BSTR FileName)` at M:\Dev\ArxSdk\ARX2026\inc-x64\axdb.h:20479-20481 (vtable entry at M:\Dev\ArxSdk\ARX2026\inc-x64\axdb.h:20636-20640) has no wrapper in PyRxCore/PyAcadDbObject.h:422-427 or PyIAcadLineTypesImpl at PyRxCore/PyAcadDbObjectImpl.h:336-339. The other SDK members are covered: `Item`/`get_Count`/`Add`/`get__NewEnum` at M:\Dev\ArxSdk\ARX2026\inc-x64\axdb.h:20465-20477 via PyRxCore/PyAcadDbObjectImpl.cpp:1332-1372, with correct argument order and return types in the wrappers at PyRxCore/PyAcadDbObject.cpp:1445-1469 and `filliterator`/`begin`/`end` at PyRxCore/PyAcadDbObject.cpp:1489-1507 yielding `PyAcadLineType`.
  Proposed fix: Add a `load(name, fileName)` wrapper forwarding to `IAcadLineTypes::Load`, bind it with `DS.ARGS({ "name: str", "fileName: str" })` in `makePyAcadLineTypesWrapper`, and regenerate the pyi entry as `def load(self, name: str, fileName: str, /) -> None: ...`.
- [INFO] TEST_GAP — PyRxCore/PyAcadDbObject.cpp:1428 (binding side) vs AI/Data/classes_without_tests.json:174-177 (test inventory side)
  Evidence: `PyAx.AcadLineTypes` is listed in AI/Data/classes_without_tests.json:174-177 and has no entry in AI/Data/tested_classes.json; context only, not a defect by itself. Apart from the `Load` finding above, the reviewed layers agree: pyi at pyrx/PyAx.pyi:4133-4149, binding chain at PyRxCore/PyAcadDbObject.cpp:1428-1437, declarations at PyRxCore/PyAcadDbObject.h:422-433, wrapper bodies at PyRxCore/PyAcadDbObject.cpp:1445-1507, and impl bodies at PyRxCore/PyAcadDbObjectImpl.cpp:1332-1381.
  Proposed fix: Add a CAD test exercising `count`, `add`, `item`/`__getitem__`, `items`, `__iter__`, `cast`, and static `className` for `PyAx.AcadLineTypes`.

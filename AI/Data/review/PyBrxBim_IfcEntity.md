---
module: PyBrxBim
class: IfcEntity
verdict: FINDINGS
pyi: pyrx/PyBrxBim.pyi:945
binding: PyRxCore/PyBrxIFC.cpp:6079
---
## Findings
- [WARNING] MISSING_BINDING — PyRxCore/PyBrxIFC.cpp:6079-6090 (binding side) vs M:\Dev\ArxSdk\BRXSDK_PYRX_V27_1_05\inc\BrxSpecific\bim\ifc\IfcApi.h:594 (C++/SDK side)
  Evidence: the `.pyi` slice pyrx/PyBrxBim.pyi:945-960 and the `class_<PyIfcEntity>` chain at PyRxCore/PyBrxIFC.cpp:6079-6090 bind `IfcId`, `getAttribute`, `setAttribute`, `isA`, `isKindOf`, `isNull`, `getInverseRefs`, `create`, `createNull`, and `className`, but neither exposes `schemaId`; `PyRxCore/PyBrxIFC.h:1151-1176` declares no `schemaId` wrapper. The SDK declares `EIfcSchemaId schemaId() const;` at IfcApi.h:594, and the return type is already exposed in Python as `IfcSchemaId` via `IfcModel.schemaId` (pyrx/PyBrxBim.pyi:3104, PyRxCore/PyBrxIFC.cpp:6337).
  Proposed fix: add `Ice::EIfcSchemaId schemaId() const;` to `PyIfcEntity` (PyRxCore/PyBrxIFC.h), implement it as `return impObj()->schemaId();`, and add `.def("schemaId", &PyIfcEntity::schemaId, DS.ARGS())` to the chain at PyRxCore/PyBrxIFC.cpp:6079; the `.pyi` will regenerate from the binding.
- [INFO] TEST_GAP — PyRxCore/PyBrxIFC.cpp:6079 (binding side) vs AI/Data/classes_without_tests.json:666-669 (C++/SDK side)
  Evidence: `IfcEntity` is listed in `AI/Data/classes_without_tests.json:666-669` and has no entry in `AI/Data/tested_classes.json`; context only, not a defect by itself. The bound methods otherwise match across layers: `IfcId`/`getAttribute`/`setAttribute`/`isA`/`isKindOf`/`isNull`/`getInverseRefs` at PyRxCore/PyBrxIFC.cpp:6080-6086 match PyRxCore/PyBrxIFC.h:1160-1166, pyrx/PyBrxBim.pyi:946-960, and the SDK `Entity` methods at IfcApi.h:589, 605, 616, 621, 626-632, with correct receivers/arguments in the wrapper bodies at PyRxCore/PyBrxIFC.cpp:6113-6154; static `create`/`createNull`/`className` at PyRxCore/PyBrxIFC.cpp:6087-6089 match PyRxCore/PyBrxIFC.h:1168-1171, the SDK at IfcApi.h:640-642, and the bodies at PyRxCore/PyBrxIFC.cpp:6156-6169. The default `__init__` follows from the implicit `init<>` for `PyIfcEntity()` (PyRxCore/PyBrxIFC.cpp:6093-6096) and `__reduce__` at pyrx/PyBrxBim.pyi:948 is the generated stub entry. `DS.ARGS({"val: str"})` for `getAttribute` at PyRxCore/PyBrxIFC.cpp:6081 matches `val: str` at pyrx/PyBrxBim.pyi:955; the C++ internal parameter names (`attbName`/`attribName`/`ent`) are not user-visible.
  Proposed fix: add a CAD test exercising `IfcEntity()`/`create`/`createNull`/`isNull`/`IfcId`/`isA`/`isKindOf`/`getAttribute`/`setAttribute`/`getInverseRefs`/`className`, and `schemaId` once bound.

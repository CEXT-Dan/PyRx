---
module: PyBrxBim
class: IfcVectorValue
verdict: FINDINGS
pyi: pyrx/PyBrxBim.pyi:3275
binding: PyRxCore/PyBrxIFC.cpp:327
---
## Findings
- [BLOCKER] WRAPPER_BODY — PyRxCore/PyBrxIFC.cpp:350 (binding side) vs M:\Dev\ArxSdk\BRXSDK_PYRX_V27_1_05\inc\BrxSpecific\bim\ifc\IfcApi.h:221 (C++/SDK side)
  Evidence: `PyIfcVectorValue::add(const PyIfcVariant& value) const` is declared at PyRxCore/PyBrxIFC.h:139 and bound at PyRxCore/PyBrxIFC.cpp:328, but its body at PyRxCore/PyBrxIFC.cpp:348-351 calls `impObj()->add(value.impObj())`. `PyIfcVariant::impObj()` returns `Ice::IfcApi::Variant*` (PyRxCore/PyBrxIFC.h:1282, body at PyRxCore/PyBrxIFC.cpp:6597-6602), whereas the SDK declares `Result add(const Variant& value);` at IfcApi.h:221, and `Variant` has no constructor taking a `Variant*` (IfcApi.h:410-432). A pointer cannot bind to a `const Variant&`, so the body as written is ill-formed. Sibling wrappers dereference the result: `PyIfcSelectValue::setValue` uses `*val.impObj()` at PyRxCore/PyBrxIFC.cpp:464 and `PyIfcEntity::setAttribute` uses `*attribValue.impObj()` at PyRxCore/PyBrxIFC.cpp:6128. The `.pyi` signature at pyrx/PyBrxBim.pyi:3282 (`add(val: PyBrxBim.IfcVariant, /) -> IfcResult`) and the `DS.ARGS` at PyRxCore/PyBrxIFC.cpp:328 agree with the wrapper declaration, so the defect is solely the missing dereference in the body.
  Proposed fix: Change PyRxCore/PyBrxIFC.cpp:350 to `return impObj()->add(*value.impObj());`.
- [INFO] TEST_GAP — PyRxCore/PyBrxIFC.cpp:327 (binding side) vs AI/Data/classes_without_tests.json:746-749 (C++/SDK side)
  Evidence: `IfcVectorValue` is listed in AI/Data/classes_without_tests.json:746-749 and has no entry in AI/Data/tested_classes.json; context only, not a defect by itself. Apart from the `add` body defect above, the reviewed slices agree: the `class_<PyIfcVectorValue>("IfcVectorValue", no_init)` chain at PyRxCore/PyBrxIFC.cpp:327-335 matches pyrx/PyBrxBim.pyi:3275-3289, the declarations at PyRxCore/PyBrxIFC.h:132-151, and the wrapper bodies at PyRxCore/PyBrxIFC.cpp:353-385. `size`/`remove`/`clear`/`isNull` forward with the correct receiver and argument to the SDK at IfcApi.h:222-224 and 235; `values` (PyRxCore/PyBrxIFC.cpp:373-380) iterates `begin()`/`end()` (IfcApi.h:273-274) and appends `PyIfcVariant(*it)`; static `className` returns `"IfcVectorValue"` at PyRxCore/PyBrxIFC.cpp:382-385. The `DS.ARGS` names `val: PyBrxBim.IfcVariant` and `val: int` at PyRxCore/PyBrxIFC.cpp:328,330 match pyrx/PyBrxBim.pyi:3282,3287; the C++ internal parameter names `value`/`index` are not user-visible.
  Proposed fix: Add a CAD test exercising `add`/`size`/`remove`/`clear`/`isNull`/`values` and static `className` at PyRxCore/PyBrxIFC.cpp:327-335, once the `add` dereference is fixed.

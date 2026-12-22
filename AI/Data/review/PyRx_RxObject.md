---
module: PyRx
class: RxObject
verdict: FINDINGS
pyi: pyrx/PyRx.pyi:175
binding: PyRxCore/PyRxObject.cpp:11
---
## Findings
- [WARNING] SIG_DEF_VS_CPP — PyRxCore/PyRxObject.cpp:14 vs PyRxCore/PyRxObject.cpp:69-72
  Evidence: `.def("isDerivedFrom", &PyRxObject::isDerivedFrom, DS.ARGS({ "other : PyRx.RxClass" }, 15281))` at PyRxCore/PyRxObject.cpp:14 reuses helpkey 15281 (`acrxclass__isderivedfrom`, pyrx/doc_utils/resources/docstrings.json:76430-76432), whose text says "Static method for checking if first (left) class arg is derived from second (right) one", repeated in the `.pyi` at pyrx/PyRx.pyi:232-234. The binding is an instance method with a single `other` argument and the wrapper does `impObj()->isA()->isDerivedFrom(other.impObj())` (PyRxCore/PyRxObject.cpp:69-72), i.e. the receiver's own class is checked against `other`; the SDK `AcRxClass::isDerivedFrom(const AcRxClass*) const` at M:\Dev\ArxSdk\ARX2027\inc\rxclass.h:53 is likewise an instance, single-argument method. There is no static, two-argument call.
  Proposed fix: Drop helpkey 15281 for this binding (keep `DS.ARGS({ "other: PyRx.RxClass" })`) or add an RxObject-specific doc id describing the instance/single-argument semantics, and regenerate the `.pyi`.
- [WARNING] WRAPPER_BODY — PyRxCore/PyRxObject.cpp:64-67 vs PyRxCore/PyRxObject.cpp:180-186
  Evidence: `PyRxObject::isA()` dereferences `m_pyImp->isA()` directly at PyRxCore/PyRxObject.cpp:64-67, bypassing the `impObj()` null guard (PyRxCore/PyRxObject.cpp:180-186, declared PyRxCore/PyRxObject.h:111) that every other SDK-forwarding wrapper in this class uses (`isKindOf`, `isDerivedFrom`, `copyFrom`, `queryX`, `comparedTo`) and that `operator==`/`operator!=` emulate with `isNullObj()` checks. After `dispose()` (PyRxCore/PyRxObject.cpp:127-130) resets `m_pyImp`, calling `isA()` dereferences a null `shared_ptr` instead of throwing `PyNullObject`.
  Proposed fix: Change PyRxObject.cpp:66 to `return PyRxClass(impObj()->isA(), false);`.

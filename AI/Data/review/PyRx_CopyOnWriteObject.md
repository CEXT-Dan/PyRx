---
module: PyRx
class: CopyOnWriteObject
verdict: FINDINGS
pyi: pyrx/PyRx.pyi:31
binding: PyRxCore/PyRxObject.cpp:279
---
## Findings
- [INFO] TEST_GAP — PyRxCore/PyRxObject.cpp:279 (binding side) vs AI/Data/classes_without_tests.json:2274-2277 (C++/SDK side)
  Evidence: `CopyOnWriteObject` is listed in `classes_without_tests.json` and has no entry in `tested_classes.json`; context only, not a defect by itself. The binding itself matches across layers: `no_init` at PyRxCore/PyRxObject.cpp:279 matches the non-instantiable `__init__` at pyrx/PyRx.pyi:32-36, `bases<PyRxObject>` at PyRxCore/PyRxObject.cpp:279 matches the header base at PyRxCore/PyRxObject.h:161, the `pyi` base at pyrx/PyRx.pyi:31, and the SDK `class AcRxCopyOnWriteObject : public AcRxObject` at M:\Dev\ArxSdk\ARX2028\inc\rxcopyonwriteobject.h:22; `desc` at PyRxCore/PyRxObject.cpp:280 forwards to `AcRxCopyOnWriteObject::desc()` at PyRxCore/PyRxObject.cpp:291-294, matching the SDK `static AcRxClass* desc()` expanded by `ACRX_DECLARE_MEMBERS_EXPIMP` at M:\Dev\ArxSdk\ARX2028\inc\rxboiler.h:89 via M:\Dev\ArxSdk\ARX2028\inc\rxcopyonwriteobject.h:25 and the `pyi` at pyrx/PyRx.pyi:42-51; `className` at PyRxCore/PyRxObject.cpp:281 returns `"AcRxCopyOnWriteObject"` at PyRxCore/PyRxObject.cpp:296-299, matching the SDK macro `className()` returning `#CLASS_NAME` at M:\Dev\ArxSdk\ARX2028\inc\rxboiler.h:95 and the `pyi` at pyrx/PyRx.pyi:40-41; `cast` at PyRxCore/PyRxObject.cpp:282 takes one `otherObject: PyRx.RxObject` argument and returns `CopyOnWriteObject`, matching the wrapper signature at PyRxCore/PyRxObject.h:169 / PyRxCore/PyRxObject.cpp:301-304 (via `PyRxCopyOnWriteObjectCast` at PyRxCore/PyRxObject.h:152-157) and the `pyi` at pyrx/PyRx.pyi:38-39.
  Proposed fix: Add a CAD test exercising `desc()`, `className()`, and `cast()` via a concrete subclass (e.g. `PyGi.Parameter`), since `CopyOnWriteObject` itself is non-instantiable.

---
module: PyAx
class: AcadDynamicBlockReferenceProperty
verdict: FINDINGS
pyi: pyrx/PyAx.pyi:3636
binding: PyRxCore/PyAcadObject.cpp:3298
---
## Findings
- [BLOCKER] WRAPPER_BODY — PyRxCore/PyAcadObjectImpl.cpp:3779 (binding side) vs M:\Dev\ArxSdk\ZWCAD_2027_ZRXSDK\inc\COM\zacadi.h:6292 (C++/SDK side)
  Evidence: `.def` at PyRxCore/PyAcadObject.cpp:3301 binds `isShown`, whose wrapper at PyRxCore/PyAcadObject.cpp:3326-3329 forwards to `PyIAcadDynamicBlockReferencePropertyImpl::GetShow()` at PyRxCore/PyAcadObjectImpl.cpp:3775-3788. The `_ZRXTARGET` branch at PyRxCore/PyAcadObjectImpl.cpp:3779 calls `impObj()->get_show(&rtVal)` (lowercase `s`), but the ZRX SDK declares `get_Show(VARIANT_BOOL*)` at M:\Dev\ArxSdk\ZWCAD_2027_ZRXSDK\inc\COM\zacadi.h:6292 (also `M:\Dev\ArxSdk\ZRXSDK2022\inc\zacadi.h:8670`). The `_GRXTARGET250`/`_BRXTARGET` branches at PyRxCore/PyAcadObjectImpl.cpp:3781,3783 correctly use `get_Show`.
  Proposed fix: Change PyRxCore/PyAcadObjectImpl.cpp:3779 to `impObj()->get_Show(&rtVal)`.
- [BLOCKER] WRAPPER_BODY — PyRxCore/PyAcadObjectImpl.cpp:3785 (binding side) vs M:\Dev\ArxSdk\ARX2028\inc-x64\acadi.h:10284 (C++/SDK side)
  Evidence: Same `GetShow()` chain as above (PyRxCore/PyAcadObject.cpp:3301, 3326-3329; PyRxCore/PyAcadObjectImpl.cpp:3775-3788). The `#else` branch at PyRxCore/PyAcadObjectImpl.cpp:3785 calls `impObj()->get_show(&rtVal)`, but the ARX SDK declares `get_Show(VARIANT_BOOL *show)` at M:\Dev\ArxSdk\ARX2028\inc-x64\acadi.h:10284 (PyRx27.0 uses the ARX2028 include path). The `#else` branch also catches non-`_GRXTARGET250` GRX builds, whose SDK also declares `get_Show` (M:\Dev\ArxSdk\GRXSDK27\inc-x64\gcadi.h:87782). Lowercase `get_show` exists only in the IRX14 SDK (M:\Dev\ArxSdk\IRX14\icarx\inc-x64\acadi.h:86937), and no IRX-specific macro distinguishes it in this file.
  Proposed fix: Change PyRxCore/PyAcadObjectImpl.cpp:3785 to `impObj()->get_Show(&rtVal)`, gating the lowercase `get_show` call on an IRX-specific macro if IRX support is retained.
- [WARNING] WRAPPER_BODY — PyRxCore/PyAcadObjectImpl.cpp:3947 (binding side) vs M:\Dev\ArxSdk\ARX2028\inc-x64\acadi.h:10299 (C++/SDK side)
  Evidence: `.def` at PyRxCore/PyAcadObject.cpp:3306 binds `unitsType`, whose wrapper at PyRxCore/PyAcadObject.cpp:3356-3359 forwards to `GetUnitsType()` at PyRxCore/PyAcadObjectImpl.cpp:3944-3949. C++ does `impObj()->get_UnitsType(&val);` discarding the SDK's `HRESULT` return (M:\Dev\ArxSdk\ARX2028\inc-x64\acadi.h:10299), so a failed call silently returns the pre-initialized default `pyacNoUnits` (PyRxCore/PyAcadObjectImpl.cpp:3946,3948). Every other getter in this Impl file checks the result with `PyThrowBadHr`, e.g. PyRxCore/PyAcadObjectImpl.cpp:3764, 3771, 3793.
  Proposed fix: Change PyRxCore/PyAcadObjectImpl.cpp:3947 to `PyThrowBadHr(impObj()->get_UnitsType(&val));`.

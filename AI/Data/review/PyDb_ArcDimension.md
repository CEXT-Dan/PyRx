---
module: PyDb
class: ArcDimension
verdict: FINDINGS
pyi: pyrx/PyDb.pyi:2835
binding: PyRxCore/PyDbDimension.cpp:1550
---
## Findings
- [WARNING] WRAPPER_BODY — PyRxCore/PyDbDimension.cpp:1566 (binding side) vs M:\Dev\ArxSdk\BRXSDK_PYRX_V27_1_05\inc\AcDb\AcDbArcDimension.h:37 (C++/SDK side)
  Evidence: pyi says `isPartial(self, /) -> bool` unconditionally at pyrx/PyDb.pyi:2946-2949 and the `.def` chain binds `isPartial` at PyRxCore/PyDbDimension.cpp:1566, but the wrapper body at PyRxCore/PyDbDimension.cpp:1668-1675 throws `PyNotimplementedByHost()` under `#if defined(_BRXTARGET270)` and only calls `impObj()->isPartial()` in the `#else` branch at PyRxCore/PyDbDimension.cpp:1673. `_BRXTARGET270` is defined for every `_BRXTARGET <= 270` at PyRxCore/StdAfx.h:93-95, so the bound method is unreachable on all BRX builds, although the BRX V27 SDK declares `bool isPartial() const` at M:\Dev\ArxSdk\BRXSDK_PYRX_V27_1_05\inc\AcDb\AcDbArcDimension.h:37 (same in every other BRX SDK version present, e.g. BRXSDK18) and ARX declares it at M:\Dev\ArxSdk\ARX2019\inc\dbdim.h:790.
  Proposed fix: Remove the `_BRXTARGET270` guard from `PyDbArcDimension::isPartial` at PyRxCore/PyDbDimension.cpp:1668-1675 so it calls `impObj()->isPartial()` unconditionally, or document the build constraint that requires the guard.
- [WARNING] WRAPPER_BODY — PyRxCore/PyDbDimension.cpp:1567 (binding side) vs M:\Dev\ArxSdk\BRXSDK_PYRX_V27_1_05\inc\AcDb\AcDbArcDimension.h:31 (C++/SDK side)
  Evidence: pyi says `setIsPartial(self, is_partial: bool, /) -> None` unconditionally at pyrx/PyDb.pyi:2987-2990 and the `.def` chain binds `setIsPartial` at PyRxCore/PyDbDimension.cpp:1567 (with matching `DS.ARGS({ "is_partial : bool" }, 1509)`), but the wrapper body at PyRxCore/PyDbDimension.cpp:1677-1684 throws `PyNotimplementedByHost()` under `#if defined(_BRXTARGET270)` and only calls `PyThrowBadEs(impObj()->setIsPartial(partial))` in the `#else` branch at PyRxCore/PyDbDimension.cpp:1682. `_BRXTARGET270` is defined for every `_BRXTARGET <= 270` at PyRxCore/StdAfx.h:93-95, so the bound method is unreachable on all BRX builds, although the BRX V27 SDK declares `Acad::ErrorStatus setIsPartial(const bool&)` at M:\Dev\ArxSdk\BRXSDK_PYRX_V27_1_05\inc\AcDb\AcDbArcDimension.h:31 (same in every other BRX SDK version present) and ARX declares it at M:\Dev\ArxSdk\ARX2019\inc\dbdim.h:793.
  Proposed fix: Remove the `_BRXTARGET270` guard from `PyDbArcDimension::setIsPartial` at PyRxCore/PyDbDimension.cpp:1677-1684 so it calls `PyThrowBadEs(impObj()->setIsPartial(partial))` unconditionally, or document the build constraint that requires the guard.

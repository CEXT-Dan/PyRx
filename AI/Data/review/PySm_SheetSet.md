---
module: PySm
class: SheetSet
verdict: FINDINGS
pyi: pyrx/PySm.pyi:330
binding: PyRxCore/PySmSheetSetMgr.cpp:2201
---
## Findings
- [BLOCKER] WRAPPER_BODY — PyRxCore/PySmSheetSetMgrImpl.cpp:1700-1702 (binding side) vs M:\Dev\ArxSdk\BRXSDK_PYRX_V27_1_05\inc64\ax_bricscadsm.h:2130-2131 (C++/SDK side)
  Evidence: pyi says `setDefAltPageSetup(self, val: PySm.NamedDbObjectReference, /)` at pyrx/PySm.pyi:347 and `.def` at PyRxCore/PySmSheetSetMgr.cpp:2206 binds `PySmSheetSet::setDefAltPageSetup`, which correctly forwards to `PySmSheetSetImpl::SetDefAltPageSetup` at PyRxCore/PySmSheetSetMgr.cpp:2253-2255 (declared PyRxCore/PySmSheetSetMgrImpl.h:584). C++ does `impObj()->SetAltPageSetups(alt.impObj())` at PyRxCore/PySmSheetSetMgrImpl.cpp:1702 instead of `SetDefAltPageSetup`. The SDK `SetDefAltPageSetup(IAcSmNamedAcDbObjectReference*)` at M:\Dev\ArxSdk\BRXSDK_PYRX_V27_1_05\inc64\ax_bricscadsm.h:2130-2131 is distinct from `SetAltPageSetups(IAcSmFileReference*)` at M:\Dev\ArxSdk\BRXSDK_PYRX_V27_1_05\inc64\ax_bricscadsm.h:2124-2125, and `alt.impObj()` returns `IAcSmNamedAcDbObjectReference*` (PyRxCore/PySmSheetSetMgrImpl.h:163) — the sibling `SetAltPageSetups` body at PyRxCore/PySmSheetSetMgrImpl.cpp:1688-1691 was copied verbatim.
  Proposed fix: Change PyRxCore/PySmSheetSetMgrImpl.cpp:1702 to `PyThrowBadHr(impObj()->SetDefAltPageSetup(alt.impObj()));`.

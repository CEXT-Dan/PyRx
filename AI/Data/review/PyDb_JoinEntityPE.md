---
module: PyDb
class: JoinEntityPE
verdict: FINDINGS
pyi: pyrx/PyDb.pyi:18851
binding: PyRxCore/PyDbProtocolExtensions.cpp:16
---
## Findings
- [BLOCKER] WRAPPER_BODY — PyRxCore/PyDbProtocolExtensions.cpp:67 (binding side) vs M:\Dev\ArxSdk\ARX2025\inc\dbJoinEntityPE.h:83-87 (C++/SDK side)
  Evidence: `joinEntities2` accepts `const AcGeTol& tol` (declared PyRxCore/PyDbProtocolExtensions.h:32, bound at PyRxCore/PyDbProtocolExtensions.cpp:21 with `DS.ARGS({ ..., "tol : PyGe.Tol = ..." })`, mirrored by pyrx/PyDb.pyi:18866-18872), but the SDK call at PyRxCore/PyDbProtocolExtensions.cpp:67 passes only `pPrimaryEntity.impObj(), _otherEntities, _joinedEntityIndices`, dropping `tol`. On hosts with the 4-argument SDK overload (e.g. ARX2025 `joinEntities(..., AcGeIntArray& joinedEntityIndices, const AcGeTol& tol = AcGeContext::gTol)`, also ARX2027:83-87) an explicit tolerance is therefore silently ignored and the SDK default `AcGeContext::gTol` is always used. The sibling `joinEntity2` passes its `tol` at PyRxCore/PyDbProtocolExtensions.cpp:49, guarded only for `_BRXTARGET270` (cpp:46-47); `_BRXTARGET270` covers every `_BRXTARGET <= 270` (PyRxCore/StdAfx.h:93-95) and no BRX SDK declares a `tol` overload (BRXSDK_PYRX_V27_1_05 `AcDbJoinEntityPE.h:16` is the 3-argument form), so the 3-argument call is correct only on BRX.
  Proposed fix: Pass `tol` in the `#else` branch under `#if defined(_BRXTARGET270)` — i.e. `impObj()->joinEntities(..., _joinedEntityIndices, tol)` on ARX and keep the 3-argument call on BRX — mirroring the `joinEntity2` guard at PyRxCore/PyDbProtocolExtensions.cpp:46-50. `joinEntities1` (cpp:53-56) already delegates with `AcGeContext::gTol`, so it needs no change once `joinEntities2` forwards `tol`.
- [INFO] TEST_GAP — PyRxCore/PyDbProtocolExtensions.cpp:16 (binding side) vs AI/Data/classes_without_tests.json:1418-1421 (test inventory side)
  Evidence: `PyDb` / `JoinEntityPE` is listed in AI/Data/classes_without_tests.json:1418-1421 and has no entry in AI/Data/tested_classes.json; context only, not a defect by itself.
  Proposed fix: Add a CAD test exercising `joinEntity`/`joinEntities`, including an explicit non-default `tol` for `joinEntities` to cover the `joinEntities2` forwarding.

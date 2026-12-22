---
module: PyAx
class: AcadEntity
verdict: FINDINGS
pyi: pyrx/PyAx.pyi:3687
binding: PyRxCore/PyAcadEntity.cpp:16
---
## Findings
- [BLOCKER] WRAPPER_BODY — PyRxCore/PyAcadEntityImpl.cpp:376 (and :382) vs M:\Dev\ArxSdk\ARX2027\inc-x64\acadi.h:5466,5469
  Evidence: pyi says `color()` at pyrx/PyAx.pyi:3716 and `setColor(color: PyAx.AcColor)` at pyrx/PyAx.pyi:3743; `.def` says `color`/`setColor` at PyRxCore/PyAcadEntity.cpp:52,53, routed via PyRxCore/PyAcadEntity.cpp:366-374 to `PyIAcadEntityImpl::GetColor`/`SetColor`, which call `impObj()->get_color(...)` / `impObj()->put_color(...)` (lowercase `c`). The ARX2027 SDK declares `IAcadEntity::get_Color` / `put_Color` (capital `C`) at M:\Dev\ArxSdk\ARX2027\inc-x64\acadi.h:5466,5469 (same capitalisation in the ZRX/GRX interfaces); only the BRX SDK declares lowercase `get_color`/`put_color` at M:\Dev\ArxSdk\BRXSDK_PYRX_V27_1_05\inc64\ax_bricscaddb.h:7199,7202. A single spelling therefore cannot match both SDK families.
  Proposed fix: Guard the two calls with `#if defined(_BRXTARGET)` (`get_color`/`put_color`) `#else` (`get_Color`/`put_Color`) `#endif` in `PyIAcadEntityImpl::GetColor` and `::SetColor`.
- [WARNING] WRAPPER_BODY — PyRxCore/PyAcadEntity.cpp:363 (fallback cast for `.def("entityType")` at PyRxCore/PyAcadEntity.cpp:51) vs PyRxCore/PyAcadEntity.h:65-117 and M:\Dev\ArxSdk\ARX2027\inc-x64\acadi.h:2961-3011
  Evidence: pyi says `entityType() -> AcEntityName` at pyrx/PyAx.pyi:3720. The native `AcEntityNameNative` enum omits SDK members `acShape = 29`, `acExternalReference = 42`, `acPdfUnderlay = 50`, and `acNurbSurface = 51`, and instead assigns `acSurface = 50` and `acSection = 51` (PyRxCore/PyAcadEntity.h:113-114), colliding with the SDK values 50/51. `PyRxCore/PyAcAx.cpp:1222-1270` exposes no named values for 29/42. The fallback `return (AcEntityNameNative)impObj()->GetEntityType();` at PyRxCore/PyAcadEntity.cpp:363 therefore mislabels a PDF underlay (50) as `acSurface` and a NURBS surface (51) as `acSection`, and returns unnamed values for Shape/ExternalReference. The non-BRX branch (PyRxCore/PyAcadEntity.cpp:352-359) also lacks the `AcDbSurface` special case present in the BRX branch (PyRxCore/PyAcadEntity.cpp:336-337), so `AcDbSurface` depends on the same assumption.
  Proposed fix: Add the missing SDK members with their SDK values to `AcEntityNameNative` (and the `PyAcAx.cpp` enum binding), special-case `AcDbSurface` on all hosts before the fallback, and replace the raw cast with an explicit `long -> AcEntityNameNative` mapping.

---
module: PyGe
class: Scale3d
verdict: FINDINGS
pyi: pyrx/PyGe.pyi:4304
binding: PyRxCore/PyAcGe.cpp:1380
---
## Findings
- [BLOCKER] SIG_PYI_VS_DEF — PyRxCore/PyAcGe.cpp:1392-1393 (binding side) vs M:\Dev\ArxSdk\ARX2027\inc\gescl3d.h:44-45 (C++/SDK side)
  Evidence: pyi says `preMultBy(self, vec: PyGe.Vector3d, /)` and `postMultBy(self, vec: PyGe.Vector3d, /)` at pyrx/PyGe.pyi:4322-4323, and the `.def` DS.ARGS repeats `"vec: PyGe.Vector3d"` at PyRxCore/PyAcGe.cpp:1392-1393, while the bound targets take `const AcGeScale3d&` — `preMultBy(const AcGeScale3d& leftSide)` / `postMultBy(const AcGeScale3d& rightSide)` at M:\Dev\ArxSdk\ARX2027\inc\gescl3d.h:44-45 (BRX V27: M:\Dev\ArxSdk\BRXSDK_PYRX_V27_1_05\inc\AcGe\AcGeScale3d.h:27-28). A `Vector3d` argument as documented matches no overload. The `Scale2d` sibling correctly uses `"left: PyGe.Scale2d"` / `"right: PyGe.Scale2d"` at PyRxCore/PyAcGe.cpp:402-403.
  Proposed fix: Change both DS.ARGS at PyRxCore/PyAcGe.cpp:1392-1393 to `PyGe.Scale3d` (e.g. `"left: PyGe.Scale3d"` / `"right: PyGe.Scale3d"`) and regenerate pyrx/PyGe.pyi:4322-4323.
- [BLOCKER] SIG_PYI_VS_DEF — PyRxCore/PyAcGe.cpp:1389-1390 (binding side) vs M:\Dev\ArxSdk\ARX2027\inc\gescl3d.h:43-44 (C++/SDK side)
  Evidence: The `.def` binds the `AcGeScale3d` overloads `operator*(const AcGeScale3d&) const` / `operator*=(const AcGeScale3d&)` at PyRxCore/PyAcGe.cpp:1389-1390, matching the SDK at M:\Dev\ArxSdk\ARX2027\inc\gescl3d.h:43-44 (BRX V27: M:\Dev\ArxSdk\BRXSDK_PYRX_V27_1_05\inc\AcGe\AcGeScale3d.h:37,39), but their DS.ARGS say `"vec: PyGe.Vector3d"` at PyRxCore/PyAcGe.cpp:1389-1390, and pyrx/PyGe.pyi lists only the `float` overloads for `__mul__`/`__imul__` at pyrx/PyGe.pyi:4308,4318 — the `Scale3d` overloads are absent from the stub. The `Scale2d` sibling correctly documents `"val: PyGe.Scale2d"` at PyRxCore/PyAcGe.cpp:413-414.
  Proposed fix: Change the DS.ARGS at PyRxCore/PyAcGe.cpp:1389-1390 to `PyGe.Scale3d` and regenerate pyrx/PyGe.pyi so `__mul__`/`__imul__` have both the `float` and `PyGe.Scale3d` overloads.
- [WARNING] MISSING_BINDING — PyRxCore/PyAcGe.cpp:1391-1396 (binding side) vs M:\Dev\ArxSdk\BRXSDK_PYRX_V27_1_05\inc\AcGe\AcGeScale3d.h:27-32 (C++/SDK side)
  Evidence: `preMultBy`, `postMultBy`, and both `setToProduct` overloads are wrapped in `#if !defined(_BRXTARGET270)` at PyRxCore/PyAcGe.cpp:1391-1396, so they are absent from the `_BRXTARGET270` build, yet the BRX V27 SDK declares all of them at M:\Dev\ArxSdk\BRXSDK_PYRX_V27_1_05\inc\AcGe\AcGeScale3d.h:27-32, and pyrx/PyGe.pyi:4322-4329 advertises them unconditionally.
  Proposed fix: Remove the `#if !defined(_BRXTARGET270)` guard around PyRxCore/PyAcGe.cpp:1392-1395 (or verify against the exact `_BRXTARGET270` SDK header if a different BRX header lacks these methods) so the `_BRXTARGET270` build exposes what the SDK and `.pyi` advertise.

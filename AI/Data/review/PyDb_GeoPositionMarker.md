---
module: PyDb
class: GeoPositionMarker
verdict: FINDINGS
pyi: pyrx/PyDb.pyi:16952
binding: PyRxCore/PyDbGeo.cpp:470
---
## Findings
- [WARNING] SIG_DEF_VS_CPP — PyRxCore/PyDbGeo.cpp:483 (binding side) vs PyRxCore/PyDbGeo.h:128 (C++/SDK side) and pyrx/PyDb.pyi:16996 (pyi side)
  Evidence: `.def("setMText", ..., DS.ARGS({ "val : PyDb.MText.M" }))` at PyRxCore/PyDbGeo.cpp:483 and the generated `def setMText(self, val: PyDb.MText.M, /)` at pyrx/PyDb.pyi:16996 name a non-existent type `PyDb.MText.M` (no nested class `M` exists under `MText` at pyrx/PyDb.pyi:20978), while the bound C++ signature is `void setMText(const PyDbMText& pMText)` at PyRxCore/PyDbGeo.h:128 (body at PyRxCore/PyDbGeo.cpp:572-575, forwarding `pMText.impObj()` to the SDK `setMText(const AcDbMText* pMText)` at M:\Dev\ArxSdk\ARX2026\inc\AcDbGeoPositionMarker.h:82). The runtime Boost.Python converter uses the C++ type, so calls still accept `PyDb.MText`; only the `DS.ARGS` doc string / stub type is wrong, matching the sibling `PyDb.MLeader.setMText` stub `val: PyDb.MText` at pyrx/PyDb.pyi:20577.
  Proposed fix: Change the `DS.ARGS` string at PyRxCore/PyDbGeo.cpp:483 to `{ "val : PyDb.MText" }` and regenerate pyrx/PyDb.pyi:16996 accordingly.
- [INFO] TEST_GAP — PyRxCore/PyDbGeo.cpp:470 (binding side) vs AI/Data/classes_without_tests.json:1350-1353 (test inventory side)
  Evidence: `GeoPositionMarker` is listed in AI/Data/classes_without_tests.json:1350-1353 and has no entry in AI/Data/tested_classes.json; context only, not a defect by itself. The binding itself otherwise matches across layers: all 33 `.def`/`init<>` entries at PyRxCore/PyDbGeo.cpp:471-503 correspond to the overloads and methods at pyrx/PyDb.pyi:16954-17005, and every wrapper body at PyRxCore/PyDbGeo.cpp:537-680 forwards to the same-named SDK method at M:\Dev\ArxSdk\ARX2026\inc\AcDbGeoPositionMarker.h:60-122 with the same argument order.
  Proposed fix: Add a CAD test exercising the `GeoPositionMarker` constructors and getters/setters bound at PyRxCore/PyDbGeo.cpp:471-503.

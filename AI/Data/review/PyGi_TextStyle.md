---
module: PyGi
class: TextStyle
verdict: FINDINGS
pyi: pyrx/PyGi.pyi:983
binding: PyRxCore/PyGiParameter.cpp:250
---
## Findings
- [WARNING] OVERLOAD — PyRxCore/PyGiParameter.cpp:257 (binding side) vs pyrx/PyGi.pyi:1042 (pyi side)
  Evidence: The binding chain binds both `loadStyleRec1` (no arguments, PyRxCore/PyGiParameter.cpp:257; declared PyRxCore/PyGiParameter.h:138; body PyRxCore/PyGiParameter.cpp:399-402) and `loadStyleRec2(db)` (PyRxCore/PyGiParameter.cpp:258), matching the SDK `int loadStyleRec(AcDbDatabase* pDb = NULL) const` at M:\Dev\ArxSdk\ARX2027\inc\acgi.h:2097, but the `.pyi` declares only `loadStyleRec(self, db: PyDb.Database, /) -> int` at pyrx/PyGi.pyi:1042, with no `@overload` for the no-argument form.
  Proposed fix: Add a no-argument `@overload def loadStyleRec(self, /) -> int: ...` to pyrx/PyGi.pyi:1042 (or regenerate the `.pyi` from a build exposing both overloads).
- [WARNING] OVERLOAD — PyRxCore/PyGiParameter.cpp:289 (binding side) vs pyrx/PyGi.pyi:1032 (pyi side)
  Evidence: The binding chain binds both `extents1(pStr, penups, len, raw)` (PyRxCore/PyGiParameter.cpp:288) and `extents2(pStr, penups, len, raw, ctxt)` (PyRxCore/PyGiParameter.cpp:289; declared PyRxCore/PyGiParameter.h:172; body PyRxCore/PyGiParameter.cpp:549-552), matching the SDK `AcGePoint2d extents(const ACHAR*, const Adesk::Boolean, const int, const Adesk::Boolean, AcGiWorldDraw* ctxt = NULL) const` at M:\Dev\ArxSdk\ARX2027\inc\acgi.h:2132-2136, but the `.pyi` declares only the four-argument `extents` at pyrx/PyGi.pyi:1032, with no `@overload` for the `ctxt: PyGi.WorldDraw` form.
  Proposed fix: Add an `@overload def extents(self, pStr: str, penups: bool, len: int, raw: bool, ctxt: PyGi.WorldDraw, /) -> PyGe.Point2d: ...` to pyrx/PyGi.pyi:1032.
- [WARNING] OVERLOAD — PyRxCore/PyGiParameter.cpp:293 (binding side) vs pyrx/PyGi.pyi:1033 (pyi side)
  Evidence: The binding chain binds both `extentsBox1(pStr, penups, len, raw)` (PyRxCore/PyGiParameter.cpp:292) and `extentsBox2(pStr, penups, len, raw, ctxt)` (PyRxCore/PyGiParameter.cpp:293; declared PyRxCore/PyGiParameter.h:188-192; body PyRxCore/PyGiParameter.cpp:585-591), matching the SDK `Acad::ErrorStatus extentsBox(const ACHAR*, const Adesk::Boolean, const int, const Adesk::Boolean, AcGePoint2d&, AcGePoint2d&, AcGiWorldDraw* ctxt = NULL) const` at M:\Dev\ArxSdk\ARX2027\inc\acgi.h:2161-2167, but the `.pyi` declares only the four-argument `extentsBox` at pyrx/PyGi.pyi:1033, with no `@overload` for the `ctxt: PyGi.WorldDraw` form.
  Proposed fix: Add an `@overload def extentsBox(self, pStr: str, penups: bool, len: int, raw: bool, ctxt: PyGi.WorldDraw, /) -> tuple: ...` to pyrx/PyGi.pyi:1033.
- [WARNING] WRAPPER_BODY — PyRxCore/PyGiParameter.cpp:562-563 (binding side) vs M:\Dev\ArxSdk\BRXSDK_PYRX_V26_1_05\inc\AcGi\AcGiTextStyle.h:66 (C++/SDK side)
  Evidence: `PyGiTextStyle::font()` bound at PyRxCore/PyGiParameter.cpp:291 throws `PyNotimplementedByHost()` under `#if defined(_BRXTARGET260)` at PyRxCore/PyGiParameter.cpp:562-563, but PyRxCore/StdAfx.h:90-92 defines `_BRXTARGET260` for every `_BRXTARGET <= 260`, so `font()` is unreachable on BRX V24/V25/V26 builds even though each of those SDKs declares `virtual Acad::ErrorStatus font(AcString&, bool&, bool&, Charset&, Bricsys::BRX::PAL::FontUtils::FontPitch&, Bricsys::BRX::PAL::FontUtils::FontFamily&) const` at M:\Dev\ArxSdk\BRXSDK_PYRX_V26_1_05\inc\AcGi\AcGiTextStyle.h:66 (identically at V24/V25 line 66 and V27 line 66), matching the ARX declaration at M:\Dev\ArxSdk\ARX2027\inc\acgi.h:2148-2151 and the unguarded `setFont` at PyRxCore/PyGiParameter.cpp:554-558; no build/link constraint justifying the guard is documented in the code.
  Proposed fix: Remove the `_BRXTARGET260` guard from `PyGiTextStyle::font()` at PyRxCore/PyGiParameter.cpp:560-575 so it calls `impObj()->font(...)` on all hosts, or document the actual build constraint that requires the guard.
- [INFO] TEST_GAP — PyRxCore/PyGiParameter.cpp:250 (binding side) vs AI/Data/classes_without_tests.json:2170-2173 (C++/SDK side)
  Evidence: `PyGi.TextStyle` is listed in `AI/Data/classes_without_tests.json:2170-2173` and has no entry in `AI/Data/tested_classes.json`; context only, not a defect by itself.
  Proposed fix: Add a CAD test exercising the four constructors, `loadStyleRec`/`extents`/`extentsBox` (including the `ctxt` overloads), the setters/getters, `font`/`setFont`, `setTrackKerning`, and `cast`/`className`/`desc`.

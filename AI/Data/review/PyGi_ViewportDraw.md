---
module: PyGi
class: ViewportDraw
verdict: FINDINGS
pyi: pyrx/PyGi.pyi:1162
binding: PyRxCore/PyGiCommonDraw.cpp:110
---
## Findings
- [WARNING] MISSING_BINDING — PyRxCore/PyGiCommonDraw.cpp:110-114 (binding side) vs M:\Dev\ArxSdk\ARX2027\inc\acgi.h:878-883 (C++/SDK side)
  Evidence: The `class_<PyGiViewportDraw>` chain at PyRxCore/PyGiCommonDraw.cpp:110-114 and `pyrx/PyGi.pyi:1162-1187` bind only `geometry()`, `className()`, and `desc()` (plus inherited `CommonDraw` methods), and `PyRxCore/PyGiCommonDraw.h:52-63` declares wrappers for only those. The SDK `AcGiViewportDraw` also declares pure-virtual `viewport() const` returning `AcGiViewport&` (acgi.h:878), `sequenceNumber() const` returning `Adesk::UInt32` (acgi.h:880), `isValidId(const Adesk::ULongPtr acgiId) const` returning `Adesk::Boolean` (acgi.h:882), and `viewportObjectId() const` returning `AcDbObjectId` (acgi.h:883); doc entries 14000-14003 for these already exist at pyrx/doc_utils/resources/docstrings.json:70025-70043. The bound `geometry()` itself is correct: `PyGiViewportGeometry geometry() const` at PyRxCore/PyGiCommonDraw.h:58 forwards via `std::addressof(impObj()->geometry())` with `autoDelete=false` at PyRxCore/PyGiCommonDraw.cpp:122-125 to SDK `geometry() const` returning `AcGiViewportGeometry&` at acgi.h:879, and `DS.ARGS(13999)` at PyRxCore/PyGiCommonDraw.cpp:111 maps to `acgiviewportdraw__geometry` at pyrx/doc_utils/resources/docstrings.json:70019-70023.
  Proposed fix: Bind `sequenceNumber()`, `isValidId(acgiId)`, and `viewportObjectId()` with wrappers forwarding directly to `impObj()`; bind `viewport()` only after adding a `PyGiViewport` wrapper for `AcGiViewport`, as no such wrapper exists in PyRxCore/PyGiCommonDraw.h or pyrx/PyGi.pyi.
- [INFO] TEST_GAP — PyRxCore/PyGiCommonDraw.cpp:110 (binding side) vs AI/Data/classes_without_tests.json:2182-2185 (C++/SDK side)
  Evidence: `PyGi` / `ViewportDraw` is listed in `classes_without_tests.json:2182-2185` and has no entry in `AI/Data/tested_classes.json`; context only, not a defect by itself. The bound bodies otherwise match: `no_init` at PyRxCore/PyGiCommonDraw.cpp:110 matches the raising `__init__` at pyrx/PyGi.pyi:1163-1167, `className` at PyRxCore/PyGiCommonDraw.cpp:112 returns `"AcGiViewportDraw"` at PyRxCore/PyGiCommonDraw.cpp:127-130, and `desc` at PyRxCore/PyGiCommonDraw.cpp:113 returns `PyRxClass(AcGiViewportDraw::desc(), false)` at PyRxCore/PyGiCommonDraw.cpp:132-135, where `desc()` is the static declared by `ACRX_DECLARE_MEMBERS` at M:\Dev\ArxSdk\ARX2027\inc\rxboiler.h:89-95 via acgi.h:877.
  Proposed fix: Add a CAD test exercising `geometry()`, static `className()`/`desc()`, and (once bound) the other SDK accessors on a `ViewportDraw` instance obtained from a draw callback.

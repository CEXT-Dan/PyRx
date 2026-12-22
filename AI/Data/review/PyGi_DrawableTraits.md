---
module: PyGi
class: DrawableTraits
verdict: FINDINGS
pyi: pyrx/PyGi.pyi:382
binding: PyRxCore/PyGiSubEntityTraits.cpp:300
---
## Findings
- [WARNING] MISSING_BINDING — PyRxCore/PyGiSubEntityTraits.cpp:300-304 (binding side) vs M:\Dev\ArxSdk\ARX2027\inc\acgi.h:1315-1321 (C++/SDK side)
  Evidence: The `class_<PyGiDrawableTraits>` chain at PyRxCore/PyGiSubEntityTraits.cpp:300-304, the wrapper class at PyRxCore/PyGiSubEntityTraits.h:65-75, and pyrx/PyGi.pyi:382-409 bind only `setupForEntity`, `className`, and `desc` (all verified against the wrapper bodies at PyRxCore/PyGiSubEntityTraits.cpp:312-325 and the SDK `setupForEntity(AcDbEntity*)` at M:\Dev\ArxSdk\ARX2027\inc\acgi.h:1307). No wrapper, `.def`, or pyi entry exists for the SDK's `addLight(const AcDbObjectId&)` (acgi.h:1315), `setLinePattern(const AcGiLineType)` / `linePattern() const` (acgi.h:1317-1318), or `setSelectionFlags(const SelectionFlags)` / `selectionFlags() const` (acgi.h:1320-1321); `SelectionFlags` is the inherited `AcGiSubEntityTraits` enum already bound at PyRxCore/PyGiSubEntityTraits.cpp:87-89.
  Proposed fix: Add `PyGiDrawableTraits` wrappers forwarding to `impObj()->addLight` / `setLinePattern` / `linePattern` / `setSelectionFlags` / `selectionFlags` (returning `Acad::ErrorStatus` as bool/`PyRx.ErrorStatus` per repo convention), bind them in the chain at PyRxCore/PyGiSubEntityTraits.cpp:300-304, and regenerate pyrx/PyGi.pyi.
- [WARNING] MISSING_BINDING — PyRxCore/PyGiSubEntityTraits.cpp:300-304 (binding side) vs M:\Dev\ArxSdk\ARX2027\inc\acgi.h:1323-1327 (C++/SDK side)
  Evidence: The chain at PyRxCore/PyGiSubEntityTraits.cpp:300-304, the wrapper class at PyRxCore/PyGiSubEntityTraits.h:65-75, and pyrx/PyGi.pyi:382-409 have no entry for the SDK's `setHighlightProperty(HighlightProperty, AcGiVariant&)` / `highlightProperty(HighlightProperty) const` (acgi.h:1323-1325) or `context() const` returning `AcGiContext*` (acgi.h:1327). No `HighlightProperty` enum binding or `AcGiVariant` wrapper exists anywhere in PyRxCore, and `PyGiContext` at PyRxCore/PyGiGraphicsKernel.h:40-43 is an empty stub with no `impObj()`.
  Proposed fix: First add a `HighlightProperty` enum binding and an `AcGiVariant` wrapper, plus a real `PyGiContext` wrapper over `AcGiContext`; then add `setHighlightProperty` / `highlightProperty` / `context` wrappers and `.def` bindings, and regenerate pyrx/PyGi.pyi.
- [INFO] TEST_GAP — PyRxCore/PyGiSubEntityTraits.cpp:300 (binding side) vs AI/Data/classes_without_tests.json:2126-2129 (C++/SDK side)
  Evidence: `PyGi` / `DrawableTraits` is listed in AI/Data/classes_without_tests.json:2126-2129 and has no entry in AI/Data/tested_classes.json; context only, not a defect by itself.
  Proposed fix: Add a CAD test exercising `setupForEntity()` (and static `className()`/`desc()`) on a `DrawableTraits` instance obtained from a draw callback, and the newly bound methods once added.

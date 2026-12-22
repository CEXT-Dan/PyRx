---
module: PyEd
class: DragStyle
verdict: FINDINGS
pyi: pyrx/PyEd.pyi:1481
binding: PyRxCore/PyJig.cpp:100
---
## Findings
- [WARNING] OVERLOAD — PyRxCore/PyJig.cpp:101 (binding side) vs pyrx/PyEd.pyi:1482-1484 (pyi side)
  Evidence: `.def(init<>())` at PyRxCore/PyJig.cpp:101 exposes a zero-argument constructor, matching the SDK default constructor `AcEdDragStyle()` at M:\Dev\ArxSdk\ARX2027\inc\dbjig.h:182, but the `.pyi` declares only the two-argument `__init__(styleTypeForOriginal, styleTypeForDragged)` at pyrx/PyEd.pyi:1482-1484, with no `@overload` for `__init__()`. The two-argument binding at PyRxCore/PyJig.cpp:102 (order `styleTypeForOriginal`, `styleTypeForDragged`, matching SDK M:\Dev\ArxSdk\ARX2027\inc\dbjig.h:185) and the getters/setters at PyRxCore/PyJig.cpp:103-106 (matching SDK M:\Dev\ArxSdk\ARX2027\inc\dbjig.h:195,199,204,209) otherwise agree across layers; the binding uses direct `&AcEdDragStyle::...` member pointers with no wrapper bodies.
  Proposed fix: Regenerate / amend the `.pyi` to add a zero-argument `@overload __init__(self, /) -> None` alongside the two-argument overload (or remove `init<>()` from the binding if the default constructor is not intended to be exposed).
- [INFO] TEST_GAP — PyRxCore/PyJig.cpp:100 (binding side) vs AI/Data/classes_without_tests.json:1842-1845 (C++/SDK side)
  Evidence: `PyEd.DragStyle` is listed in `classes_without_tests.json` and has no entry in `tested_classes.json`; context only, not a defect by itself.
  Proposed fix: Add a CAD test exercising `DragStyle()`, `DragStyle(kNone, kHide)` (and other `DragStyleType` values), `styleTypeForOriginal()`/`styleTypeForDragged()`, and `setStyleTypeForOriginal()`/`setStyleTypeForDragged()` return statuses.

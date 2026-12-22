---
module: PyAp
class: PaletteSet
verdict: FINDINGS
pyi: pyrx/PyAp.pyi:1060
binding: PyRxCore/PyUiPalette.cpp:71
---
## Findings
- [BLOCKER] WRAPPER_BODY — PyRxCore/PyUiPalette.cpp:108 (binding side) vs M:\Dev\ArxSdk\ARX2027\inc\aduiPaletteSet.h:179 (C++/SDK side)
  Evidence: `.def("getFullRect", &PyCAdUiPaletteSet::getFullRect, ...)` at PyRxCore/PyUiPalette.cpp:108 binds the body at PyRxCore/PyUiPalette.cpp:561-567, which calls `impObj()->GetFullRect(rect)` — SDK `void GetFullRect(CRect & rect)` at M:\Dev\ArxSdk\ARX2027\inc\aduiPaletteSet.h:179, so `rect.right`/`rect.bottom` are edge coordinates — and then constructs `new wxRect(rect.left, rect.top, rect.right, rect.bottom)`. The `wxRect` 4-argument constructor takes `(x, y, width, height)`, as used in-repo at PyRxCore/PyApApplication.cpp:576 `wxRect(x, y, pDlg->GetSize().GetWidth(), 40)`. The returned `wxRect` therefore reports width/height inflated by `left`/`top`. The `.pyi` at pyrx/PyAp.pyi:1094 (`-> object`) hides the type.
  Proposed fix: Construct `wxRect(rect.left, rect.top, rect.right - rect.left, rect.bottom - rect.top)` at PyRxCore/PyUiPalette.cpp:566.
- [WARNING] SIG_DEF_VS_CPP — PyRxCore/PyUiPalette.cpp:86 (binding side) vs M:\Dev\ArxSdk\ARX2027\inc\aduiPaletteSet.h:94 (C++/SDK side)
  Evidence: `.def("editNameStyle", &PyCAdUiPaletteSet::editNameStyle, DS.ARGS(18224))` at PyRxCore/PyUiPalette.cpp:86 uses doc id 18224, which is `caduipalette__editnamestyle` at pyrx/doc_utils/resources/docstrings.json:91145-91147 ("palette ... PS_EDIT_NAME", for `CAdUiPalette::EditNameStyle()` at M:\Dev\ArxSdk\ARX2027\inc\aduiPalette.h:61 / `PS_EDIT_NAME` at aduiPalette.h:29). The wrapper body at PyRxCore/PyUiPalette.cpp:419-422 calls `impObj()->EditNameStyle()` on `CAdUiPaletteSet`, whose SDK declaration is `BOOL EditNameStyle()` at M:\Dev\ArxSdk\ARX2027\inc\aduiPaletteSet.h:94 and whose correct doc entry is 18128, `caduipaletteset__editnamestyle` at pyrx/doc_utils/resources/docstrings.json:90665-90667 ("palette set ... PSS_EDIT_NAME"). The `.pyi` at pyrx/PyAp.pyi:1078-1081 reproduces the wrong `PS_EDIT_NAME` text.
  Proposed fix: Change `DS.ARGS(18224)` to `DS.ARGS(18128)` at PyRxCore/PyUiPalette.cpp:86 and regenerate pyrx/PyAp.pyi:1078.
- [INFO] TEST_GAP — PyRxCore/PyUiPalette.cpp:71 (binding side) vs AI/Data/classes_without_tests.json:47 (C++/SDK side)
  Evidence: `PyAp.PaletteSet` is listed in AI/Data/classes_without_tests.json:46-49 and has no entry in AI/Data/tested_classes.json; context only, not a defect by itself.
  Proposed fix: Add a dedicated CAD test for `PaletteSet` covering construction, `add`/`setVisible`, the style getters/setters, opacity/rollover opacity, `rollUp`/`rollOut`, docking/restore, and `getFullRect` (including the `wxRect` width/height).

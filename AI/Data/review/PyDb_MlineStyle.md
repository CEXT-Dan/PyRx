---
module: PyDb
class: MlineStyle
verdict: FINDINGS
pyi: pyrx/PyDb.pyi:21608
binding: PyRxCore/PyDbMline.cpp:304
---
## Findings
- [BLOCKER] WRAPPER_BODY — PyRxCore/PyDbMline.cpp:337, 516-519 (binding side) vs M:\Dev\ArxSdk\ARX2027\inc\dbmstyle.h:92-93 (C++/SDK side)
  Evidence: `.def("endAngle", &PyDbMlineStyle::endAngle, ...)` at PyRxCore/PyDbMline.cpp:337 is bound to a body at PyRxCore/PyDbMline.cpp:516-519 that returns `impObj()->startAngle()`, not `endAngle()`. The SDK declares distinct accessors `double startAngle() const` (M:\Dev\ArxSdk\ARX2027\inc\dbmstyle.h:89-90) and `double endAngle() const` (M:\Dev\ArxSdk\ARX2027\inc\dbmstyle.h:92-93), so `endAngle()` always returns the start angle (copy of the `startAngle()` body at PyRxCore/PyDbMline.cpp:506-509).
  Proposed fix: Change PyRxCore/PyDbMline.cpp:518 to `return impObj()->endAngle();`.
- [BLOCKER] SIG_DEF_VS_CPP — PyRxCore/PyDbMline.cpp:342, 545-550 (binding side) vs M:\Dev\ArxSdk\ARX2027\inc\dbmstyle.h:103-105 (C++/SDK side)
  Evidence: The SDK declares `Acad::ErrorStatus setElement(int &elem, double offset, const AcCmColor &color, AcDbObjectId linetypeId)`, i.e. the element index is the first parameter (cf. the other element accessors taking an element index at M:\Dev\ArxSdk\ARX2027\inc\dbmstyle.h:99, 107-109). The binding at PyRxCore/PyDbMline.cpp:342 (header PyRxCore/PyDbMline.h:103, pyi pyrx/PyDb.pyi:21655) exposes no index parameter, and the wrapper body at PyRxCore/PyDbMline.cpp:545-550 hardcodes `int idx = 0;` (copied from `addElement1`/`addElement2` at PyRxCore/PyDbMline.cpp:521-533, where `int& index` is an output) and unconditionally returns `0`, so only element 0 can ever be modified.
  Proposed fix: Add an `elem: int` parameter as the first argument in the header (PyRxCore/PyDbMline.h:103), wrapper body (PyRxCore/PyDbMline.cpp:545-550, passing `elem` through instead of the hardcoded `0`), `.def` (PyRxCore/PyDbMline.cpp:342), and `.pyi` (pyrx/PyDb.pyi:21655); make the return `None` instead of the constant `int`.
- [WARNING] OVERLOAD — PyRxCore/PyDbMline.cpp:305-308 (binding side) vs pyrx/PyDb.pyi:21609-21615 (C++/SDK side)
  Evidence: Binding exposes four `__init__` arities `{0, 1, 2, 3}`: `init<>()` at PyRxCore/PyDbMline.cpp:305 (default construction via `new AcDbMlineStyle()`, PyRxCore/PyDbMline.cpp:351-354), `init<const PyDbObjectId&>()` at :306, `init<const PyDbObjectId&, AcDb::OpenMode>` at :307, and `init<const PyDbObjectId&, AcDb::OpenMode, bool>` at :308. The `.pyi` exposes only a single `__init__(id, mode = kForRead, erased = False)` requiring `id`, omitting the no-argument form.
  Proposed fix: Add a no-argument `@overload def __init__(self, /) -> None:` to pyrx/PyDb.pyi:21609-21615 (or split the collapsed signature into `@overload` forms covering arities 0-3), matching the binding arity set.
- [INFO] TEST_GAP — PyRxCore/PyDbMline.cpp:304 (binding side) vs AI/Data/classes_without_tests.json:1482-1485 (C++/SDK side)
  Evidence: `PyDb.MlineStyle` is listed in `AI/Data/classes_without_tests.json:1482-1485` and has no entry in `AI/Data/tested_classes.json`; context only, not a defect by itself. Apart from the findings above, the remaining getters/setters in PyRxCore/PyDbMline.cpp:376-514, 528-560 forward to same-named SDK members with correct argument order, and `className`/`desc`/`cloneFrom`/`cast` at PyRxCore/PyDbMline.cpp:562-580 are correct.
  Proposed fix: Add a CAD test constructing/opening an `MlineStyle` and round-tripping `endAngle`/`setElement` (once fixed) plus `addElement`/`getElementAt`/`numElements`.

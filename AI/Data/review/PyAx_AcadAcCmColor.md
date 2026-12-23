---
module: PyAx
class: AcadAcCmColor
verdict: FINDINGS
pyi: pyrx/PyAx.pyi:1696
binding: PyRxCore/PyAcadObject.cpp:22
---
## Findings
- [BLOCKER] WRAPPER_BODY — PyRxCore/PyAcadObjectImpl.cpp:551-555 (C++/impl side) vs M:\Dev\ArxSdk\ARX2027\inc-x64\acadi.h:10542-10544 (SDK side)
  Evidence: pyi says `setColorBookColor(colorName: str, bookName: str)` at pyrx/PyAx.pyi:1720 and `.def` says `DS.ARGS({ "colorName:str", "bookName:str" })` at PyRxCore/PyAcadObject.cpp:43; wrapper `PyAcadAcCmColor::setColorBookColor(colorName, bookName)` at PyRxCore/PyAcadObject.cpp:158-161 forwards `(colorName, bookName)` to `PyIAcadAcCmColorImpl::SetColorBookColor(const CString& colorName, const CString& bookName)` at PyRxCore/PyAcadObjectImpl.h:41, but the impl body at PyRxCore/PyAcadObjectImpl.cpp:551-555 calls `impObj()->SetColorBookColor(bstrcolorName, bstrbookName)`, while the SDK declares `SetColorBookColor(BSTR bookName, BSTR colorName)` at M:\Dev\ArxSdk\ARX2027\inc-x64\acadi.h:10542-10544 — the two arguments are swapped at the SDK call.
  Proposed fix: In PyRxCore/PyAcadObjectImpl.cpp:555 pass `(bstrbookName, bstrcolorName)` to the SDK call (or swap the impl parameter order and forward unchanged), preserving the Python-facing `(colorName, bookName)` order.
- [INFO] TEST_GAP — PyRxCore/PyAcadObject.cpp:22 (binding side) vs AI/Data/classes_without_tests.json:59-60 (test inventory side)
  Evidence: `PyAx.AcadAcCmColor` is listed in `AI/Data/classes_without_tests.json:59-60` and has no entry in `AI/Data/tested_classes.json`; context only, not a defect by itself. The remaining bindings in the chain at PyRxCore/PyAcadObject.cpp:22-45 match pyrx/PyAx.pyi:1696-1726, PyRxCore/PyAcadObject.h:54-85, and the wrapper/impl bodies at PyRxCore/PyAcadObject.cpp:48-166 and PyRxCore/PyAcadObjectImpl.cpp:469-563 against `IAcadAcCmColor` at M:\Dev\ArxSdk\ARX2027\inc-x64\acadi.h:10498-10544; `__reduce__` at pyrx/PyAx.pyi:1707 and the `*args` overload at pyrx/PyAx.pyi:1706 are generated stub entries, not separate `.def`s.
  Proposed fix: Add a CAD test exercising construction and the bound methods, including `setColorBookColor` with distinguishable color/book names.

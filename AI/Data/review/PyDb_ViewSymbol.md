---
module: PyDb
class: ViewSymbol
verdict: FINDINGS
pyi: pyrx/PyDb.pyi:33850
binding: PyRxCore/PyDbViewSymbol.cpp:18
---
## Findings
- [BLOCKER] WRAPPER_BODY — PyRxCore/PyDbViewSymbol.cpp:30 (binding side) vs M:\Dev\ArxSdk\ARX2027\inc\dbViewSymbol.h:57 (C++/SDK side)
  Evidence: `.def("setOwningViewRep", &PyDbViewSymbol::setOwningViewRep, DS.ARGS({ "owner: PyDb.ObjectId" }))` at PyRxCore/PyDbViewSymbol.cpp:30, declaration `setOwningViewRep(const PyDbObjectId& owner)` at PyRxCore/PyDbViewSymbol.h:36, and `def setOwningViewRep(self, owner: PyDb.ObjectId, /)` at pyrx/PyDb.pyi:33873 all name the owning view representation, and the SDK declares the distinct `setOwningViewRep(const AcDbObjectId& owner)` at M:\Dev\ArxSdk\ARX2027\inc\dbViewSymbol.h:57 (vs `setSymbolStyleId(const AcDbObjectId& styleId)` at M:\Dev\ArxSdk\ARX2027\inc\dbViewSymbol.h:42). But the wrapper body at PyRxCore/PyDbViewSymbol.cpp:108-111 calls `impObj()->setSymbolStyleId(owner.m_id)` — a copy of the sibling `setSymbolStyleId` body at PyRxCore/PyDbViewSymbol.cpp:72-75 — so `setOwningViewRep()` silently sets the symbol style id and never sets the owning view representation.
  Proposed fix: Change PyRxCore/PyDbViewSymbol.cpp:110 to `impObj()->setOwningViewRep(owner.m_id);`.
- [INFO] TEST_GAP — PyRxCore/PyDbViewSymbol.cpp:18 (binding side) vs AI/Data/classes_without_tests.json:1794-1797 (test inventory side)
  Evidence: `PyDb.ViewSymbol` is listed in `AI/Data/classes_without_tests.json:1794-1797`; context only, not a defect by itself. Apart from the finding above, the reviewed layers agree: the three `init<>` overloads at PyRxCore/PyDbViewSymbol.cpp:19-21 match `pyrx/PyDb.pyi:33852-33856` and the constructors at PyRxCore/PyDbViewSymbol.h:23-25 (the `*args` overload at pyrx/PyDb.pyi:33858 and `__reduce__` at pyrx/PyDb.pyi:33859 are generated stub entries); the 12 instance `.def`s at PyRxCore/PyDbViewSymbol.cpp:23-34 plus 4 statics at PyRxCore/PyDbViewSymbol.cpp:36-39 match the 16 non-`__reduce__` methods at pyrx/PyDb.pyi:33861-33879 as a set, with `DS.ARGS` names matching the `.pyi` parameters; and the remaining wrapper bodies at PyRxCore/PyDbViewSymbol.cpp:67-106 and 113-159 forward each call to the same-named `AcDbViewSymbol` member declared at M:\Dev\ArxSdk\ARX2027\inc\dbViewSymbol.h:41-62, with correct argument order (including `exportSymbolGeometry(geomArr, viewRepId)` at PyRxCore/PyDbViewSymbol.cpp:119 vs M:\Dev\ArxSdk\ARX2027\inc\dbViewSymbol.h:59). The `_BRXTARGET` `PyNotimplementedByHost` guards are host guards, not binding mismatches.
  Proposed fix: Add a CAD test exercising the `ViewSymbol` bindings at PyRxCore/PyDbViewSymbol.cpp:18-40, in particular `setOwningViewRep`/`owningViewRep` versus `setSymbolStyleId`/`symbolStyleId`.

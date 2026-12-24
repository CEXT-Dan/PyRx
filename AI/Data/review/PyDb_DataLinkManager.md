---
module: PyDb
class: DataLinkManager
verdict: FINDINGS
pyi: pyrx/PyDb.pyi:6810
binding: PyRxCore/PyDbDataLink.cpp:265
---
## Findings
- [BLOCKER] OVERLOAD — PyRxCore/PyDbDataLink.cpp:274-275 (binding side) vs PyRxCore/PyDbDataLink.h:73-74 (C++/SDK side)
  Evidence: pyi says a single `removeDataLink(self, val: str | PyDb.ObjectId, /) -> ObjectId` at pyrx/PyDb.pyi:6826, but the binding binds two overloads at PyRxCore/PyDbDataLink.cpp:274-275 with different returns: `removeDataLink(const std::string& name) const -> PyDbObjectId` at PyRxCore/PyDbDataLink.h:73 (body PyRxCore/PyDbDataLink.cpp:345-350, forwarding to the name overload at M:\Dev\ArxSdk\ARX2028\inc\DbDataLink.h:113-114 and returning `PyDbObjectId(id)`) and `removeDataLinkById(const PyDbObjectId& id) const -> void` at PyRxCore/PyDbDataLink.h:74 (body PyRxCore/PyDbDataLink.cpp:352-355, calling `impObj()->removeDataLink(id.m_id)` at M:\Dev\ArxSdk\ARX2028\inc\DbDataLink.h:115 and returning nothing). An `ObjectId` call therefore returns `None` at runtime, contradicting the pyi `-> ObjectId`.
  Proposed fix: Split pyrx/PyDb.pyi:6826 into two `@overload` entries — `removeDataLink(self, name: str, /) -> ObjectId` and `removeDataLink(self, id: PyDb.ObjectId, /) -> None` — matching PyRxCore/PyDbDataLink.h:73-74 (or change `removeDataLinkById` to return `PyDbObjectId` and regenerate the stub).
- [WARNING] SIG_PYI_VS_DEF — PyRxCore/PyDbDataLink.cpp:274-275 (binding side) vs PyRxCore/PyDbDataLink.h:73-74 (C++/SDK side)
  Evidence: The `str` overload at PyRxCore/PyDbDataLink.cpp:274 has no `DS.ARGS` (unlike every other method in the chain at PyRxCore/PyDbDataLink.cpp:267-273 and :276-279), while the `ObjectId`-only overload at PyRxCore/PyDbDataLink.cpp:275 carries `DS.ARGS({ "val: str|PyDb.ObjectId" })` although `removeDataLinkById` takes only `const PyDbObjectId& id` at PyRxCore/PyDbDataLink.h:74. The merged union doc at PyRxCore/PyDbDataLink.cpp:275 is mirrored by the single union signature at pyrx/PyDb.pyi:6826 and describes neither overload accurately.
  Proposed fix: Add `DS.ARGS({ "name: str" })` to the binding at PyRxCore/PyDbDataLink.cpp:274 and change the binding at PyRxCore/PyDbDataLink.cpp:275 to `DS.ARGS({ "id: PyDb.ObjectId" })`, then regenerate the pyi as two overloads.

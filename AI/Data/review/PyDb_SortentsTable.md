---
module: PyDb
class: SortentsTable
verdict: FINDINGS
pyi: pyrx/PyDb.pyi:27401
binding: PyRxCore/PyDbSymbolTableRecord.cpp:2323
---
## Findings
- [WARNING] DEFAULT — PyRxCore/PyDbSymbolTableRecord.cpp:2339-2340 (binding side) vs M:\Dev\ArxSdk\ARX2027\inc\sorttab.h:142-143,156-157 (C++/SDK side)
  Evidence: `.def("getFullDrawOrder", ...)` at PyRxCore/PyDbSymbolTableRecord.cpp:2339 and `.def("getRelativeDrawOrder", ...)` at PyRxCore/PyDbSymbolTableRecord.cpp:2340 supply no `arg(...)` default, and the wrappers `getFullDrawOrder(int mask)` / `getRelativeDrawOrder(int mask)` at PyRxCore/PyDbSymbolTableRecord.h:458-459 require `mask`, so the `.pyi` at pyrx/PyDb.pyi:27590 and pyrx/PyDb.pyi:27599 also require it. The SDK defaults the mask to 0: `getFullDrawOrder(AcDbObjectIdArray& ents, Adesk::UInt8 honorSortentsMask=0)` at sorttab.h:142-143 and `getRelativeDrawOrder(AcDbObjectIdArray& ar, Adesk::UInt8 honorSortentsMask=0)` at sorttab.h:156-157 (same default in BRX V27 at M:\Dev\ArxSdk\BRXSDK_PYRX_V27_1_05\inc\AcDb\AcDbSortentsTable.h:26-27). A zero-argument call, valid against the SDK, fails in Python.
  Proposed fix: Add `arg("mask") = 0` to both `.def`s at PyRxCore/PyDbSymbolTableRecord.cpp:2339-2340 (or default `mask` in the header declarations) and regenerate the `.pyi` as `mask: int = 0`.
- [WARNING] SIG_DEF_VS_CPP — PyRxCore/PyDbSymbolTableRecord.h:458-459 (binding side) vs M:\Dev\ArxSdk\ARX2027\inc\sorttab.h:142-143,156-157 (C++/SDK side)
  Evidence: The wrappers take `int mask` at PyRxCore/PyDbSymbolTableRecord.h:458-459 and forward it unchecked to the SDK `Adesk::UInt8` parameter at PyRxCore/PyDbSymbolTableRecord.cpp:2460 and PyRxCore/PyDbSymbolTableRecord.cpp:2467. Python integers are unbounded, so values outside 0-255 (including negatives) narrow silently instead of raising, e.g. `mask=256` becomes 0 and `mask=-1` becomes 255, changing which `honorSortentsMask` bits are tested.
  Proposed fix: Change the wrapper parameter from `int mask` to `Adesk::UInt8 mask` in PyRxCore/PyDbSymbolTableRecord.h:458-459 and PyRxCore/PyDbSymbolTableRecord.cpp:2457,2464, so Boost range-checks Python ints to 0-255, or validate `0 <= mask <= 255` before the SDK call.
- [WARNING] SIG_PYI_VS_DEF — pyrx/PyDb.pyi:27590,27599,27660 (binding side) vs PyRxCore/PyDbSymbolTableRecord.cpp:2457-2469,2374-2380 (C++/SDK side)
  Evidence: The `.pyi` declares `getFullDrawOrder(self, mask: int, /) -> list` at pyrx/PyDb.pyi:27590 and `getRelativeDrawOrder(self, mask: int, /) -> list` at pyrx/PyDb.pyi:27599 (bare `list`), but both wrappers return `ObjectIdArrayToPyList(ids)` at PyRxCore/PyDbSymbolTableRecord.cpp:2461,2468, which appends `PyDbObjectId` elements at PyRxCore/PyDbObjectId.cpp:302-308. The `.pyi` declares `sortAs(self, id: PyDb.ObjectId, /) -> tuple` at pyrx/PyDb.pyi:27660 (bare `tuple`), but the wrapper returns `boost::python::make_tuple(flag, h)` at PyRxCore/PyDbSymbolTableRecord.cpp:2374-2380 — `(Adesk::Boolean, PyDbHandle)` from the SDK `Adesk::Boolean sortAs(AcDbObjectId, AcDbHandle&) const` at M:\Dev\ArxSdk\ARX2027\inc\sorttab.h:55.
  Proposed fix: Change the `.pyi` returns to `-> list[PyDb.ObjectId]` for `getFullDrawOrder`/`getRelativeDrawOrder` and `-> tuple[bool, Handle]` for `sortAs` (via the return-types mapping if regenerating).

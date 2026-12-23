---
module: PyAx
class: AcadBlock
verdict: FINDINGS
pyi: pyrx/PyAx.pyi:1937
binding: PyRxCore/PyAcadApplication.cpp:280
---
## Findings
- [BLOCKER] WRAPPER_BODY — PyRxCore/PyAcadApplicationImpl.cpp:684 (binding side) vs M:\Dev\ArxSdk\ARX2026\inc-x64\axdb.h:5757-5765 (SDK side)
  Evidence: `PyIAcadBlockImpl::InsertBlock` calls `impObj()->InsertBlock(vtinsertionPoint, bstrname, scale.sx, scale.sy, scale.sx, rotation, vtMissing, &pEnt)` at PyRxCore/PyAcadApplicationImpl.cpp:684, passing `scale.sx` twice and never `scale.sz`. The SDK declaration takes `double Xscale, double Yscale, double Zscale, double Rotation` in that order (axdb.h:5760-5763), and the sibling `AddMInsertBlock`/`AttachExternalReference` impls correctly pass `scale.sx, scale.sy, scale.sz` at PyRxCore/PyAcadApplicationImpl.cpp:724 and PyRxCore/PyAcadApplicationImpl.cpp:755. The `PyAcadBlock::insertBlock` wrapper at PyRxCore/PyAcadApplication.cpp:727-729 forwards the full `AcGeScale3d`, so a non-uniform Z scale is silently replaced by X.
  Proposed fix: Pass `scale.sx, scale.sy, scale.sz` at PyRxCore/PyAcadApplicationImpl.cpp:684.
- [BLOCKER] SIG_DEF_VS_CPP — pyrx/PyAx.pyi:2097 and PyRxCore/PyAcadApplication.cpp:338 (binding side) vs PyRxCore/PyAcadApplication.cpp:660-665 and PyRxCore/PyAcadApplicationImpl.cpp:527-537 (C++/SDK side)
  Evidence: pyi says `addRegion(self, curves: PyAx.AcadEntity, /) -> list[PyAx.AcadRegion]` and the `.def` `DS.ARGS` repeats `"curves:PyAx.AcadEntity"`, but `PyAcadBlock::addRegion` takes a `boost::python::object` and converts it with `py_list_to_std_vector<PyAcadEntity>(curves)`, and `PyIAcadBlockImpl::AddRegion` takes `const std::vector<PyIAcadEntityImpl>&` and builds a `VT_ARRAY | VT_DISPATCH` array for the SDK `AddRegion(VARIANT ObjectList, ...)` at M:\Dev\ArxSdk\ARX2026\inc-x64\axdb.h:5687-5689. A single `AcadEntity` as typed cannot be iterated into the vector.
  Proposed fix: Change the pyi and `DS.ARGS` at PyRxCore/PyAcadApplication.cpp:338 to `curves: Collection[PyAx.AcadEntity]`.
- [INFO] SIG_PYI_VS_DEF — pyrx/PyAx.pyi:2075 and PyRxCore/PyAcadApplication.cpp:354 (binding side) vs PyRxCore/PyAcadApplicationImpl.h:99 (C++/SDK side)
  Evidence: pyi and `DS.ARGS` spell the last `addMInsertBlock` parameter `rolumnSpacing` (pyi is positional-only, so runtime is unaffected), while `PyIAcadBlockImpl::AddMInsertBlock` and the SDK `AddMInsertBlock` use `ColumnSpacing` (PyRxCore/PyAcadApplicationImpl.h:99; M:\Dev\ArxSdk\ARX2026\inc-x64\axdb.h:5804-5805).
  Proposed fix: Rename `rolumnSpacing` to `columnSpacing` in the pyi and in the `DS.ARGS` at PyRxCore/PyAcadApplication.cpp:354 (and in `PyAcadBlock::addMInsertBlock`'s declaration at PyRxCore/PyAcadApplication.h:195).

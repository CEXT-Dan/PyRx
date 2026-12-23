---
module: PyAx
class: AcadDatabase
verdict: FINDINGS
pyi: pyrx/PyAx.pyi:2282
binding: PyRxCore/PyAcadApplication.cpp:1383
---
## Findings
- [BLOCKER] SIG_PYI_VS_DEF — pyrx/PyAx.pyi:2293-2295 vs PyRxCore/PyAcadApplication.cpp:1387 and PyRxCore/PyAcadApplication.cpp:1474-1482
  Evidence: pyi says `copyObjects(self, objs: list[PyAx.AcadObject], owner: PyAx.AcadObject, /) -> list[PyAx.AcadEntity]`, sourced from the hand-entered `pyrx/doc_utils/resources/return_types.json:2302-2303`. The `.def` at PyRxCore/PyAcadApplication.cpp:1387 specifies only the `objs`/`owner` arguments, and the wrapper body at PyRxCore/PyAcadApplication.cpp:1474-1482 declares a `boost::python::list` (PyRxCore/PyAcadApplication.h:387) and appends `PyAcadObject{ item }` for each result from `PyIAcadDatabaseImpl::CopyObjects`, which returns `PyIAcadObjectPtrArray` and constructs `PyIAcadObjectImpl` from `IAcadObject*` (PyRxCore/PyAcadApplicationImpl.h:181, PyRxCore/PyAcadApplicationImpl.cpp:954, 976, 984). The SDK `IAcadDatabase::CopyObjects` returns a `VARIANT *pNewObjects` (M:\Dev\ArxSdk\ARX2028\inc-x64\acadi.h:7482-7486), and nothing in the impl/wrapper re-wraps the results as entities, unlike e.g. `PyAcadBlockReference::explode` at PyRxCore/PyAcadEntity.cpp:4669-4675 which appends `PyAcadEntity`. Runtime elements are therefore `AcadObject`, not the `AcadEntity` subclass promised by the pyi (pyrx/PyAx.pyi:3691).
  Proposed fix: Change `pyrx/doc_utils/resources/return_types.json:2302-2303` to `"list[PyAx.AcadObject]"` and regenerate `pyrx/PyAx.pyi:2295`, or, if entity-typed results are intended, change `PyIAcadDatabaseImpl::CopyObjects` / `PyAcadDatabase::copyObjects` to wrap results as `PyIAcadEntityImpl` / `PyAcadEntity`.

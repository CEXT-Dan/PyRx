---
module: PyAx
class: AcadRegion
verdict: FINDINGS
pyi: pyrx/PyAx.pyi:5327
binding: PyRxCore/PyAcadEntity.cpp:2001
---
## Findings
- [WARNING] MISSING_BINDING — PyRxCore/PyAcadEntity.cpp:2001 (binding side) vs M:\Dev\ArxSdk\ARX2026\inc-x64\axdb.h:26118 (C++/SDK side)
  Evidence: The `class_<...>` chain at PyRxCore/PyAcadEntity.cpp:2001-2014 and the pyi slice at pyrx/PyAx.pyi:5327-5347 have no `productOfInertia`, and neither the wrapper declaration at PyRxCore/PyAcadEntity.h:531-543 nor `PyIAcadRegionImpl` at PyRxCore/PyAcadEntityImpl.h:458-467 declares one. The SDK declares `IAcadRegion::get_ProductOfInertia(double *prodInertia)` at M:\Dev\ArxSdk\ARX2026\inc-x64\axdb.h:26118-26119, unlike every other SDK member of this interface, which is bound via the Impl. All 11 bound methods otherwise match across pyi, binding, header, wrapper bodies at PyRxCore/PyAcadEntity.cpp:2022-2096, Impl bodies at PyRxCore/PyAcadEntityImpl.cpp:2009-2089, and the SDK interface at M:\Dev\ArxSdk\ARX2026\inc-x64\axdb.h:26097-26131, with no swapped arguments, wrong receivers, or `DS.ARGS` drift (`boolean` DS.ARGS at PyRxCore/PyAcadEntity.cpp:2010 matches pyrx/PyAx.pyi:5335).
  Proposed fix: Add `PyIAcadRegionImpl::GetProductOfInertia() const` returning `double` via `get_ProductOfInertia(&rtVal)`, add a matching `PyAcadRegion::productOfInertia() const` wrapper, bind it with `DS.ARGS()`, and regenerate the pyi as `def productOfInertia(self, /) -> float: ...`. Do not copy `Acad3DSolid`'s `Point3d` handling — `IAcadRegion` returns `double*`, not `VARIANT*`.

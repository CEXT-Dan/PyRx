---
module: PyAx
class: AcadPolyline
verdict: FINDINGS
pyi: pyrx/PyAx.pyi:4781
binding: PyRxCore/PyAcadEntity.cpp:3238
---
## Findings
- [WARNING] MISSING_BINDING — PyRxCore/PyAcadEntity.cpp:3238 (binding side) vs M:\Dev\ArxSdk\ARX2028\inc-x64\axdb.h:40346 (C++/SDK side)
  Evidence: The `class_<...>` chain at PyRxCore/PyAcadEntity.cpp:3238-3265 and the pyi slice at pyrx/PyAx.pyi:4781-4815 have no `getType`/`setType` (or `type`/`setType`), and the wrapper declaration at PyRxCore/PyAcadEntity.h:821-857 declares none either. The SDK declares `IAcadPolyline::get_Type(AcPolylineType*)` and `put_Type(AcPolylineType)` at M:\Dev\ArxSdk\ARX2028\inc-x64\axdb.h:40346-40350, and the Impl already implements both as `PyIAcadPolylineImpl::GetType()`/`SetType(PyAcPolylineType)` at PyRxCore/PyAcadEntityImpl.h:741-742 via PyRxCore/PyAcadEntityImpl.cpp:3376-3386. The `AcPolylineType` enum is already bound at PyRxCore/PyAcAx.cpp:652 and declared at pyrx/PyAx.pyi:1314. All 26 bound methods otherwise match across pyi, binding, header, wrapper bodies at PyRxCore/PyAcadEntity.cpp:3273-3413, Impl bodies at PyRxCore/PyAcadEntityImpl.cpp:3213-3374, and the SDK interface at M:\Dev\ArxSdk\ARX2028\inc-x64\axdb.h:40288-40376, with no swapped arguments, wrong receivers, or `DS.ARGS` drift.
  Proposed fix: Add `getType()`/`setType(PyAcPolylineType)` wrappers forwarding to the existing `GetType`/`SetType` Impl methods, bind them in `makePyAcadPolylineWrapper`, and regenerate the pyi as `def getType(self, /) -> AcPolylineType: ...` and `def setType(self, polyline_type: AcPolylineType, /) -> None: ...`, mirroring `Acad3DPolyline` at pyrx/PyAx.pyi:1652 and :1658.
- [WARNING] MISSING_BINDING — PyRxCore/PyAcadEntity.cpp:3238 (binding side) vs M:\Dev\ArxSdk\ARX2028\inc-x64\axdb.h:40306 (C++/SDK side)
  Evidence: The `class_<...>` chain at PyRxCore/PyAcadEntity.cpp:3238-3265 and the pyi slice at pyrx/PyAx.pyi:4781-4815 have no `appendVertex`, and neither the wrapper declaration at PyRxCore/PyAcadEntity.h:821-857 nor `PyIAcadPolylineImpl` at PyRxCore/PyAcadEntityImpl.h:711-745 declares one. The SDK declares `IAcadPolyline::AppendVertex(VARIANT vertex)` at M:\Dev\ArxSdk\ARX2028\inc-x64\axdb.h:40306-40307, unlike every other SDK member of this interface, which is bound via the Impl.
  Proposed fix: Add `PyIAcadPolylineImpl::AppendVertex(const AcGePoint3d&)` converting the point to a `VARIANT` and calling `AppendVertex`, add a matching `appendVertex` wrapper, bind it with `DS.ARGS({ "vertex:PyGe.Point3d" })`, and regenerate the pyi as `def appendVertex(self, vertex: PyGe.Point3d, /) -> None: ...`, mirroring `Acad3DPolyline` at pyrx/PyAx.pyi:1644.

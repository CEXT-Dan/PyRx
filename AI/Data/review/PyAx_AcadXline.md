---
module: PyAx
class: AcadXline
verdict: FINDINGS
pyi: pyrx/PyAx.pyi:6659
binding: PyRxCore/PyAcadEntity.cpp:4475
---
## Findings
- [BLOCKER] WRAPPER_BODY — PyRxCore/PyAcadEntityImpl.cpp:4511 (C++/SDK side, via PyRxCore/PyAcadEntity.cpp:4482 binding `setDirectionVector`) vs M:\Dev\ArxSdk\ARX2027\inc-x64\axdb.h:47353 (SDK `IAcadXline::put_DirectionVector`)
  Evidence: pyi says `setDirectionVector(self, direction: PyGe.Vector3d, /) -> None` at pyrx/PyAx.pyi:6675 and `.def("setDirectionVector", &PyAcadXline::setDirectionVector, DS.ARGS({ "direction:PyGe.Vector3d" }))` at PyRxCore/PyAcadEntity.cpp:4482, which forwards to `PyAcadXline::setDirectionVector` at PyRxCore/PyAcadEntity.cpp:4519-4522 and `PyIAcadXlineImpl::SetDirectionVector` at PyRxCore/PyAcadEntityImpl.cpp:4511-4516; C++ does `impObj()->put_SecondPoint(vtval)` at PyRxCore/PyAcadEntityImpl.cpp:4515 (copy of `SetSecondPoint` at PyRxCore/PyAcadEntityImpl.cpp:4495-4500, after correctly converting the argument with `AcGeVector3dToVariant`), whereas the SDK declares `put_DirectionVector(VARIANT dirVector)` at M:\Dev\ArxSdk\ARX2027\inc-x64\axdb.h:47353-47354 distinct from `put_SecondPoint(VARIANT secondPoint)` at M:\Dev\ArxSdk\ARX2027\inc-x64\axdb.h:47347-47348. All other members verify: `basePoint`/`setBasePoint` (`get_/put_BasePoint`, axdb.h:47338-47342), `secondPoint`/`setSecondPoint` (`get_/put_SecondPoint`, axdb.h:47344-47348), `directionVector` (`get_DirectionVector`, axdb.h:47350-47351), `offset(double)` (`Offset(double, VARIANT*)`, axdb.h:47356-47358), `cast` and `className`.
  Proposed fix: Change `PyRxCore/PyAcadEntityImpl.cpp:4515` from `impObj()->put_SecondPoint(vtval)` to `impObj()->put_DirectionVector(vtval)`.

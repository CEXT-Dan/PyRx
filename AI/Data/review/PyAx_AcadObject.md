---
module: PyAx
class: AcadObject
verdict: FINDINGS
pyi: pyrx/PyAx.pyi:4508
binding: PyRxCore/PyAcadDbObject.cpp:13
---
## Findings
- [BLOCKER] SIG_DEF_VS_CPP — PyRxCore/PyAcadDbObject.cpp:26 (binding side) vs PyRxCore/PyAcadDbObject.h:84 (C++ side)
  Evidence: pyi says `def isEqualTo(self, /) -> bool:` with no argument at pyrx/PyAx.pyi:4527 and the `.def` at PyRxCore/PyAcadDbObject.cpp:26 binds `&PyAcadObject::isEqualTo` with `DS.ARGS()` (no argument), but C++ declares `bool isEqualTo(const PyAcadObject& other) const` at PyRxCore/PyAcadDbObject.h:84 and the body at PyRxCore/PyAcadDbObject.cpp:203-206 dereferences `other.impObj()` and calls `impObj()->IsEqualTo(*other.impObj())` (pointer comparison at PyRxCore/PyAcadDbObjectImpl.cpp:164-167). `DS.ARGS` is docstring-only, so Boost.Python enforces the C++ arity: a zero-argument call as advertised by the pyi fails at runtime for lack of the required `AcadObject` argument. The sibling `__eq__`/`__ne__` bindings at PyRxCore/PyAcadDbObject.cpp:28-29 correctly document `rhs: PyAx.AcadObject`.
  Proposed fix: Change the `.def` at PyRxCore/PyAcadDbObject.cpp:26 to `DS.ARGS({ "other: PyAx.AcadObject" })` (name matching the declaration at PyRxCore/PyAcadDbObject.h:84) and regenerate pyrx/PyAx.pyi:4527 as `def isEqualTo(self, other: PyAx.AcadObject, /) -> bool: ...`.
- [WARNING] MISSING_BINDING — PyRxCore/PyAcadDbObject.cpp:13 (binding side) vs PyRxCore/PyAcadDbObject.h:82 (C++ side)
  Evidence: The `class_<PyAcadObject>` chain at PyRxCore/PyAcadDbObject.cpp:13-33 has no `.def("document", ...)` and the pyi slice at pyrx/PyAx.pyi:4508-4533 has no `document` method, but the wrapper is fully implemented: declared at PyRxCore/PyAcadDbObject.h:82, body at PyRxCore/PyAcadDbObject.cpp:193-196 forwarding to `PyIAcadObjectImpl::GetDocument` at PyRxCore/PyAcadDbObjectImpl.cpp:152-157, which calls the SDK `get_Document(LPDISPATCH *pDocument)` at M:\Dev\ArxSdk\ARX2028\inc-x64\acadi.h:4723-4724 and wraps the result as `PyAcadDocument`.
  Proposed fix: Add `.def("document", &PyAcadObject::document, DS.ARGS())` to `makePyAcadObjectWrapper` and regenerate the pyi entry as `def document(self, /) -> AcadDocument: ...`.
- [WARNING] MISSING_BINDING — PyRxCore/PyAcadDbObject.cpp:13 (binding side) vs M:\Dev\ArxSdk\ARX2028\inc-x64\acadi.h:4708 (SDK side)
  Evidence: The `class_<PyAcadObject>` chain at PyRxCore/PyAcadDbObject.cpp:13-33 and the pyi slice at pyrx/PyAx.pyi:4508-4533 have no `application` method, and there is no wrapper declaration in PyRxCore/PyAcadDbObject.h:62-94 or impl in PyRxCore/PyAcadDbObjectImpl.h:27-52, but the SDK `IAcadObject::get_Application(LPDISPATCH *ApplicationObject)` is declared at M:\Dev\ArxSdk\ARX2028\inc-x64\acadi.h:4708-4709. Every other `IAcadObject` member is covered by this chain except `document` (reported above): `get_Handle`, `get_ObjectName`, `GetXData`, `SetXData`, `Delete`, `get_ObjectID`, `get_Database`, `get_HasExtensionDictionary`, `GetExtensionDictionary`, `get_OwnerID`, and `Erase` at M:\Dev\ArxSdk\ARX2028\inc-x64\acadi.h:4688-4726.
  Proposed fix: Add a `GetApplication` impl forwarding to `get_Application`, a `PyAcadObject::application()` wrapper returning `PyAcadApplication`, bind it with `.def("application", &PyAcadObject::application, DS.ARGS())` in `makePyAcadObjectWrapper`, and regenerate the pyi entry as `def application(self, /) -> AcadApplication: ...`.

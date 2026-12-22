---
module: PyDb
class: ObjectId
verdict: FINDINGS
pyi: pyrx/PyDb.pyi:21694
binding: PyRxCore/PyDbObjectId.cpp:110
---
## Findings
- [WARNING] MISSING_BINDING — PyRxCore/PyDbObjectId.cpp:110 vs M:\Dev\ArxSdk\ARX2027\inc\dbid.h:66
  Evidence: The `class_<PyDbObjectId>` chain at PyRxCore/PyDbObjectId.cpp:110-141 has no `setNull`, the wrapper class at PyRxCore/PyDbObjectId.h:10-43 declares no `setNull()` forwarder, and the `.pyi` slice (actual `class ObjectId` at pyrx/PyDb.pyi:21780-21898) has no `setNull`; the SDK declares `void setNull()` at M:\Dev\ArxSdk\ARX2027\inc\dbid.h:66, and a ready doc entry for it exists unused at pyrx/doc_utils/resources/docstrings.json:35470-35472 (helpkey 7089, `acdbobjectid__setnull`).
  Proposed fix: Add `void PyDbObjectId::setNull() { m_id.setNull(); }`, bind it with `.def("setNull", &PyDbObjectId::setNull, DS.ARGS(7089))`, and regenerate the `.pyi`.
- [WARNING] SIG_DEF_VS_CPP — PyRxCore/PyDbObjectId.cpp:127 vs PyRxCore/PyDbObjectId.cpp:274-277
  Evidence: `.def("isDerivedFrom", ...)` at PyRxCore/PyDbObjectId.cpp:127 reuses helpkey 15281 (`acrxclass__isderivedfrom`, pyrx/doc_utils/resources/docstrings.json:76430-76432), whose text says "Static method for checking if first (left) class arg is derived from second (right) one", repeated in the `.pyi` at pyrx/PyDb.pyi:21835-21838. The binding is an instance method with a single `desc` argument and the wrapper does `m_id.objectClass()->isDerivedFrom(other.impObj())` (PyRxCore/PyDbObjectId.cpp:276), i.e. the receiver's own class is checked against `desc`; the SDK `AcRxClass::isDerivedFrom(const AcRxClass*) const` at M:\Dev\ArxSdk\ARX2027\inc\rxclass.h:53 is likewise an instance, single-argument method. There is no static, two-argument call.
  Proposed fix: Drop helpkey 15281 for this binding (keep `DS.ARGS({ "desc : PyRx.RxClass" })`) or add an ObjectId-specific doc id describing the instance/single-argument semantics, and regenerate the `.pyi`.
- [WARNING] SIG_DEF_VS_CPP — PyRxCore/PyDbObjectId.cpp:115 vs PyRxCore/PyDbObjectId.cpp:203-208
  Evidence: `.def("isValid", ..., DS.ARGS(7083))` at PyRxCore/PyDbObjectId.cpp:115 pulls doc text stating "SDK >= 2027 checks the id with originalDatabase() != nullptr, otherwise calls isvalid" (pyrx/doc_utils/resources/docstrings.json:35440-35442, `.pyi` pyrx/PyDb.pyi:21859-21863), but the wrapper switches on `defined(_ARXTARGET) && (_ARXTARGET >= 260)` at PyRxCore/PyDbObjectId.cpp:205. In PyRxCore/StdAfx.h:103-108, 260 is the 2026 target value (`_ARXTARGET260`) and 270 is the 2027 value (`_ARXTARGET270`); `isValid()` is still a non-deprecated declaration in M:\Dev\ArxSdk\ARX2026\inc\dbid.h:95 and only gains the deprecation/originalDatabase guidance in M:\Dev\ArxSdk\ARX2027\inc\dbid.h:84-99. The 2026 build therefore silently substitutes the `originalDatabase() != nullptr` check for `isValid()`.
  Proposed fix: Raise the guard to `_ARXTARGET >= 270`, or, if the 260 (2026) adoption is intentional, correct the doc text at pyrx/doc_utils/resources/docstrings.json:35442 and regenerate the `.pyi`.

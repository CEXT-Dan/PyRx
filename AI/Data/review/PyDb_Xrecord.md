---
module: PyDb
class: Xrecord
verdict: FINDINGS
pyi: pyrx/PyDb.pyi:35945
binding: PyRxCore/PyDbXrecord.cpp:19
---
## Findings
- [WARNING] MISSING_BINDING — PyRxCore/PyDbXrecord.cpp:19 vs M:\Dev\ArxSdk\ARX2028\inc\dbxrecrd.h:37
  Evidence: The `class_<PyDbXrecord>` chain at PyRxCore/PyDbXrecord.cpp:19-35 and the `.pyi` slice at pyrx/PyDb.pyi:35945-36092 expose `rbChain`, `setFromRbChain`, `isXlateReferences`, `setXlateReferences`, `mergeStyle`, and `setMergeStyle`, but neither has `appendRbChain`, and the wrapper header PyRxCore/PyDbXrecord.h:22-29 declares no `appendRbChain` wrapper. The SDK declares `ACDBCORE2D_PORT Acad::ErrorStatus appendRbChain(const resbuf& pRb);` at M:\Dev\ArxSdk\ARX2028\inc\dbxrecrd.h:37 (also ARX2018 at dbxrecrd.h:38), a public user-facing sibling of the bound `setFromRbChain` at dbxrecrd.h:35-36; a doc entry for it exists unused at pyrx/doc_utils/resources/docstrings.json:51825-51827 (id 10360). All bound members otherwise match across pyi, `.def`/`DS.ARGS`, wrapper bodies, and the SDK, with no swapped arguments or wrong receivers.
  Proposed fix: Add a `PyDbXrecord::appendRbChain(const boost::python::list&)` wrapper mirroring `setFromRbChain1` (PyRxCore/PyDbXrecord.cpp:81-87) that forwards `impObj()->appendRbChain(*ptr.get())` via `PyThrowBadEs`, bind it with `DS.ARGS(..., 10360)`, and regenerate pyrx/PyDb.pyi. Guard BRX builds, where the SDK lacks this method (e.g. M:\Dev\ArxSdk\BRXSDK_PYRX_V27_1_05\inc\AcDb\AcDbXrecord.h:26-27 declares only `rbChain`/`setFromRbChain`), with the `PyNotimplementedByHost` pattern used at PyRxCore/PyDbXrecord.cpp:99-104.

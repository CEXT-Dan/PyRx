---
module: PyDb
class: AssocNetwork
verdict: FINDINGS
pyi: pyrx/PyDb.pyi:3296
binding: PyRxCore/PyDbAssocAction.cpp:1260
---
## Findings
- [WARNING] MISSING_BINDING — PyRxCore/PyDbAssocAction.cpp:1260 (binding side) vs PyRxCore/PyDbAssocAction.h:290 (C++/SDK side)
  Evidence: The `class_<PyDbAssocNetwork>` chain at PyRxCore/PyDbAssocAction.cpp:1260-1281 has no `.def("addActions", ...)` and the `.pyi` slice at pyrx/PyDb.pyi:3296-3354 has no `addActions`, but the wrapper is declared at PyRxCore/PyDbAssocAction.h:290 and implemented at PyRxCore/PyDbAssocAction.cpp:1341-1344, forwarding `PyListToObjectIdArray(actionIds)` and `alsoSetAsDatabaseOwner` in SDK order to `AcDbAssocNetwork::addActions(const AcDbObjectIdArray&, bool)` at M:\Dev\ArxSdk\ARX2027\inc\AcDbAssocNetwork.h:121 (also BRX V26 at M:\Dev\ArxSdk\BRXSDK_PYRX_V26_1_05\inc\AcDb\AcDbAssocNetwork.h:24).
  Proposed fix: Bind `addActions` in the chain (e.g. `.def("addActions", &PyDbAssocNetwork::addActions, DS.ARGS({ "actionIds: list[PyDb.ObjectId]", "alsoSetAsDatabaseOwner: bool" }))`) and regenerate pyrx/PyDb.pyi.
- [WARNING] DEFAULT — PyRxCore/PyDbAssocAction.cpp:1272-1275 (binding side) vs M:\Dev\ArxSdk\ARX2027\inc\AcDbAssocNetwork.h:165-167 (C++/SDK side)
  Evidence: All four statics require every argument in the `.def` chain at PyRxCore/PyDbAssocAction.cpp:1272-1275, the `.pyi` at pyrx/PyDb.pyi:3331-3354, and the wrapper declarations at PyRxCore/PyDbAssocAction.h:295-298, but the SDK defaults the trailing parameters: `getInstanceFromDatabase(..., const AcString& dictionaryKey = "")` at M:\Dev\ArxSdk\ARX2027\inc\AcDbAssocNetwork.h:165-167, `getInstanceFromObject(..., bool addToTopLevelNetwork = true, const AcString& dictionaryKey = "")` at :197-200, `removeInstanceFromObject(..., const AcString& dictionaryKey = "")` at :218-220, and `removeInstanceFromDatabase(..., const AcString& dictionaryKey = "")` at :238-240 (same defaults in BRX V26 at M:\Dev\ArxSdk\BRXSDK_PYRX_V26_1_05\inc\AcDb\AcDbAssocNetwork.h:16-17,28-29). The `.pyi` matches the bindings, so these are missing convenience overloads, not misleading stubs; the wrapper bodies at PyRxCore/PyDbAssocAction.cpp:1366-1384 otherwise forward arguments in SDK order.
  Proposed fix: Bind the SDK-default arity forms (or `arg()` defaults `dictionaryKey = ""` and `addToTopLevelNetwork = True`) for the four statics and regenerate pyrx/PyDb.pyi.
- [INFO] TEST_GAP — AI/Data/classes_without_tests.json:1150-1153 (binding side) vs PyRxCore/PyDbAssocAction.cpp:1260 (C++/SDK side)
  Evidence: `PyDb.AssocNetwork` is listed in `classes_without_tests.json` at AI/Data/classes_without_tests.json:1150-1153 and has no entry in `tested_classes.json`; the binding chain at PyRxCore/PyDbAssocAction.cpp:1260 therefore has no CAD test coverage. Context only, not a defect by itself.
  Proposed fix: Add a CAD test exercising the `AssocNetwork` bindings at PyRxCore/PyDbAssocAction.cpp:1260-1281, including `addActions` and the SDK-default arities of the four `*Instance*` statics.

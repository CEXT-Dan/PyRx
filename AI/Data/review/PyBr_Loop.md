---
module: PyBr
class: Loop
verdict: FINDINGS
pyi: pyrx/PyBr.pyi:419
binding: PyRxCore/PyBrEntity.cpp:695
---
## Findings
- [INFO] TEST_GAP — PyRxCore/PyBrEntity.cpp:695 (binding side) vs AI/Data/classes_without_tests.json:462 (C++/SDK side)
  Evidence: `Loop` is listed in AI/Data/classes_without_tests.json:462-465 and has no entry in AI/Data/tested_classes.json; context only, not a defect by itself. The binding itself matches across layers: `init<>` at PyRxCore/PyBrEntity.cpp:696 matches `__init__(self, /)` at pyrx/PyBr.pyi:420 via the default constructor at PyRxCore/PyBrEntity.cpp:704-707 (`new AcBrLoop()`); `getFace` at PyRxCore/PyBrEntity.cpp:697 matches pyrx/PyBr.pyi:434 and PyBrLoop::getFace at PyRxCore/PyBrEntity.cpp:724-729 uses the correct `impObj()` receiver, `AcBrFace` out-parameter, and `PyBrFace(face)` return for the SDK `getFace(AcBrFace&) const` at M:\Dev\ArxSdk\BRXSDK_PYRX_V27_1_05\utils\brep\inc\AcBr\AcBrLoop.h:20 (also M:\Dev\ArxSdk\ARX2022\utils\brep\inc\brloop.h:72); `getType` at PyRxCore/PyBrEntity.cpp:698 matches pyrx/PyBr.pyi:435 and PyBrLoop::getType at PyRxCore/PyBrEntity.cpp:731-736 uses the correct `impObj()` receiver and `AcBr::LoopType` out-parameter for the SDK `getType(AcBr::LoopType&) const` at M:\Dev\ArxSdk\BRXSDK_PYRX_V27_1_05\utils\brep\inc\AcBr\AcBrLoop.h:21 (also M:\Dev\ArxSdk\ARX2022\utils\brep\inc\brloop.h:75); `className` at PyRxCore/PyBrEntity.cpp:699 is a staticmethod matching pyrx/PyBr.pyi:422-423 and returns `"AcBrLoop"` at PyRxCore/PyBrEntity.cpp:743-746; `desc` at PyRxCore/PyBrEntity.cpp:700 is a staticmethod matching pyrx/PyBr.pyi:424-425 and delegates to `AcBrLoop::desc()` at PyRxCore/PyBrEntity.cpp:738-741, declared by `ACRX_DECLARE_MEMBERS(AcBrLoop)` at M:\Dev\ArxSdk\BRXSDK_PYRX_V27_1_05\utils\brep\inc\AcBr\AcBrLoop.h:14 and M:\Dev\ArxSdk\BRXSDK_PYRX_V27_1_05\inc\AcRx\AcRxBoiler.h:48. The declarations at PyRxCore/PyBrEntity.h:178-192 match the chain; there are no parameters, defaults, overloads, or properties in this class, and no missing or extra bindings.
  Proposed fix: Add a CAD test exercising `Loop()`, `Loop.className()`, `Loop.desc()`, `getFace()`, and `getType()`.

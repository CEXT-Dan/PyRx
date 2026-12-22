---
module: PyBr
class: FaceTraverser
verdict: FINDINGS
pyi: pyrx/PyBr.pyi:372
binding: PyRxCore/PyBrTraverser.cpp:309
---
## Findings
- [BLOCKER] WRAPPER_BODY — PyRxCore/PyBrTraverser.cpp:375 (binding side) vs M:\Dev\ArxSdk\BRXSDK_PYRX_V27_1_05\utils\brep\inc\AcBr\AcBrBrepFaceTraverser.h:25 (C++/SDK side)
  Evidence: `.def("setBrepAndFace", ...)` at PyRxCore/PyBrTraverser.cpp:317 and the declaration at PyRxCore/PyBrTraverser.h:118 match `setBrepAndFace(val: PyBr.Face)` at pyrx/PyBr.pyi:391, but the wrapper body at PyRxCore/PyBrTraverser.cpp:373-376 calls `impObj()->setFace(*face.impObj())` — identical to the `setFace` body at PyRxCore/PyBrTraverser.cpp:368-371 — instead of the SDK `AcBr::ErrorStatus setBrepAndFace(const AcBrFace&)` at M:\Dev\ArxSdk\BRXSDK_PYRX_V27_1_05\utils\brep\inc\AcBr\AcBrBrepFaceTraverser.h:25. The SDK distinguishes the two: `setBrepAndFace` initialises a default-constructed traverser and infers the brep owner from the face (M:\Dev\ArxSdk\ARX2022\utils\brep\inc\brbftrav.h:71-80), whereas `setFace` is a list-position initialiser requiring an already-initialised traverser (M:\Dev\ArxSdk\ARX2022\utils\brep\inc\brbftrav.h:48-59). Sibling `PyBrepShellTraverser::setBrepAndShell` at PyRxCore/PyBrTraverser.cpp:450-453 correctly forwards to its SDK `setBrepAndShell`.
  Proposed fix: Change PyRxCore/PyBrTraverser.cpp:375 to `PyThrowBadBr(impObj()->setBrepAndFace(*face.impObj()));`.
- [INFO] TEST_GAP — PyRxCore/PyBrTraverser.cpp:309 (binding side) vs AI/Data/classes_without_tests.json:454-457 (C++/SDK side)
  Evidence: `FaceTraverser` is listed in `classes_without_tests.json` and has no entry in `tested_classes.json`; context only, not a defect by itself. Apart from the `setBrepAndFace` body above, the binding matches across layers: `init<>` plus `init<const PyBrBrep&>` at PyRxCore/PyBrTraverser.cpp:310-311 match the optional `val: PyBr.Brep = ...` `__init__` at pyrx/PyBr.pyi:373; `setBrep`/`setFace`/`getBrep`/`getFace`/`getFaces`/`setBrepAndFace` at PyRxCore/PyBrTraverser.cpp:312-317 match pyrx/PyBr.pyi:387-392, the declarations at PyRxCore/PyBrTraverser.h:114-119, and the wrapper bodies at PyRxCore/PyBrTraverser.cpp:349-385 forwarding to the SDK `AcBrBrepFaceTraverser` methods at M:\Dev\ArxSdk\BRXSDK_PYRX_V27_1_05\utils\brep\inc\AcBr\AcBrBrepFaceTraverser.h:21-27; `getFaces` at PyRxCore/PyBrTraverser.cpp:378-385 correctly iterates `restart()`/`done()`/`next()` appending `getFace()`; `className`/`desc` at PyRxCore/PyBrTraverser.cpp:318-319 match pyrx/PyBr.pyi:376-386 and the bodies at PyRxCore/PyBrTraverser.cpp:387-395.
  Proposed fix: Add a CAD test exercising the constructors and `getBrep`/`getFace`/`getFaces`/`setBrep`/`setBrepAndFace`/`setFace`.

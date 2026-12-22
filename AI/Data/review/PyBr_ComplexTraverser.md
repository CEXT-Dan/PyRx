---
module: PyBr
class: ComplexTraverser
verdict: FINDINGS
pyi: pyrx/PyBr.pyi:112
binding: PyRxCore/PyBrTraverser.cpp:107
---
## Findings
- [INFO] TEST_GAP — PyRxCore/PyBrTraverser.cpp:107 (binding side) vs AI/Data/classes_without_tests.json:414-417 (C++/SDK side)
  Evidence: `ComplexTraverser` is listed in `classes_without_tests.json` and has no entry in `tested_classes.json`; context only, not a defect by itself. The binding itself matches across layers: `init<>` plus `init<const PyBrBrep&>` at PyRxCore/PyBrTraverser.cpp:108-109 match the optional `val: PyBr.Brep = ...` `__init__` at pyrx/PyBr.pyi:113; `setBrepAndComplex`/`setBrep`/`getBrep`/`getComplex`/`getComplexs`/`setComplex` at PyRxCore/PyBrTraverser.cpp:110-115 match pyrx/PyBr.pyi:127-132, the declarations at PyRxCore/PyBrTraverser.h:64-69, and the wrapper bodies at PyRxCore/PyBrTraverser.cpp:147-183 forwarding to the SDK `AcBrBrepComplexTraverser` methods at M:\Dev\ArxSdk\BRXSDK_PYRX_V27_1_05\utils\brep\inc\AcBr\AcBrBrepComplexTraverser.h:21-25; `getComplexs` at PyRxCore/PyBrTraverser.cpp:176-183 correctly iterates `restart()`/`done()`/`next()` appending `getComplex()`; `className`/`desc` at PyRxCore/PyBrTraverser.cpp:116-117 match pyrx/PyBr.pyi:115-126 and the bodies at PyRxCore/PyBrTraverser.cpp:185-193.
  Proposed fix: Add a CAD test exercising the constructors and `getBrep`/`getComplex`/`getComplexs`/`setBrep`/`setBrepAndComplex`/`setComplex`.

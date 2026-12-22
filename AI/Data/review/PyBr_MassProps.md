---
module: PyBr
class: MassProps
verdict: FINDINGS
pyi: pyrx/PyBr.pyi:493
binding: PyRxCore/PyAcBr.cpp:58
---
## Findings
- [INFO] TEST_GAP — PyRxCore/PyAcBr.cpp:58 (binding side) vs AI/Data/classes_without_tests.json:474-477 (C++/SDK side)
  Evidence: `MassProps` is listed in `AI/Data/classes_without_tests.json:474-477` and has no entry in `AI/Data/tested_classes.json`; context only, not a defect by itself. The binding itself matches across layers: all eight `.def` accessors in the chain at PyRxCore/PyAcBr.cpp:59-66 match the zero-argument methods at pyrx/PyBr.pyi:496-503, and each wrapper returns the correct SDK member — `volume`/`mass` return `mVolume`/`mMass` (PyRxCore/PyAcBr.cpp:10-18) for `pyrx/PyBr.pyi:497,503`, `centroid` returns `mCentroid` (PyRxCore/PyAcBr.cpp:20-23) for `pyrx/PyBr.pyi:496`, and `radiiGyration`/`momInertia`/`prodInertia`/`prinMoments`/`prinAxes` return `mRadiiGyration`/`mMomInertia`/`mProdInertia`/`mPrinMoments`/`mPrinAxes` at indices `[0]`, `[1]`, `[2]` (PyRxCore/PyAcBr.cpp:25-53) for `pyrx/PyBr.pyi:498-502` — against the SDK struct `AcBrMassProps` at M:\Dev\ArxSdk\BRXSDK_PYRX_V27_1_05\utils\brep\inc\AcBr\AcBrMassProps.h:10-20 (also M:\Dev\ArxSdk\ARX2027\utils\brep\inc\brprops.h:29-39). The struct declares no member functions and no user-declared constructors, so there are no missing or extra bindings, properties, overloads, or `DS.ARGS` argument mismatches in this class's own chain.
  Proposed fix: Add a CAD test exercising `volume()`, `mass()`, `centroid()`, `radiiGyration()`, `momInertia()`, `prodInertia()`, `prinMoments()`, and `prinAxes()` on a `MassProps` obtained via `getMassProps`.

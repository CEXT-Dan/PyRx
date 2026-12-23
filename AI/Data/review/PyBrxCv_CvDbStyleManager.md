---
module: PyBrxCv
class: CvDbStyleManager
verdict: FINDINGS
pyi: pyrx/PyBrxCv.pyi:2257
binding: PyRxCore/PyBrxCvDbObjectManager.cpp:254
---
## Findings
- [BLOCKER] WRAPPER_BODY — pyrx/PyBrxCv.pyi:2289-2291 (binding side) vs PyRxCore/PyBrxCvDbObjectManager.cpp:342-381 (C++/SDK side)
  Evidence: pyi `openManager(db, mode, styleType: PyBrxCv.StyleManagerType) -> CvDbObjectManager` and `.def` at PyRxCore/PyBrxCvDbObjectManager.cpp:259 accept any `StyleManagerType`, and `PyBrxCvDbStyleManager::openManager` at PyRxCore/PyBrxCvDbObjectManager.cpp:342 (declared PyRxCore/PyBrxCvDbObjectManager.h:100) handles only `ePointLabel`, `eContourLabel`, `eSurfaceElevationLabel`, `eSurfaceSlopeLabel`, and `eSymbolStyle`; `eLineLabel` and `eCurveLabel` fall through to `default: PyThrowBadEs(eInvalidInput)` at PyRxCore/PyBrxCvDbObjectManager.cpp:376-378. By contrast, `getManager` at PyRxCore/PyBrxCvDbObjectManager.cpp:287-340 handles both values (guarded only under `_BRXTARGET240`), and the SDK provides `openManager` for them via `BrxCvDbStyleManagerT::openManager` at M:\Dev\ArxSdk\BRXSDK_PYRX_V27_1_05\inc\BrxSpecific\civil\BrxCvDbStyleManager.h:44-50, with `BrxCvDbLineLabelStyleManager` and `BrxCvDbCurveLabelStyleManager` declared at M:\Dev\ArxSdk\BRXSDK_PYRX_V27_1_05\inc\BrxSpecific\civil\BrxCvDbStyleManager.h:75-95 (also present in the V25/V26 SDK copies; absent in V24, matching the `_BRXTARGET240` guard in `getManager`).
  Proposed fix: Add `eLineLabel` and `eCurveLabel` cases to `openManager` mirroring the five existing cases (`BrxCvDbLineLabelStyleManager::openManager(ptr, db.impObj(), mode)` / `BrxCvDbCurveLabelStyleManager::openManager(ptr, db.impObj(), mode)`), guarded with `#if !defined(_BRXTARGET240)` as in `getManager`, falling back to `PyThrowBadEs(eNotImplemented)` under `_BRXTARGET240`.
- [INFO] TEST_GAP — PyRxCore/PyBrxCvDbObjectManager.cpp:254 (binding side) vs AI/Data/classes_without_tests.json:898-901 (C++/SDK side)
  Evidence: `PyBrxCv.CvDbStyleManager` is listed in `classes_without_tests.json` at AI/Data/classes_without_tests.json:898-901 and has no entry in `tested_classes.json`; context only, not a defect by itself. All other members checked (`__init__` overloads, `getManager`, `className`/`desc`/`cloneFrom`/`cast`) match across the `.pyi`, `.def`, header, and wrapper bodies.
  Proposed fix: Add a CAD test exercising `CvDbStyleManager(id)` / `(id, mode)` / `(id, mode, erased)`, `getManager` and `openManager` for each `StyleManagerType`, and the static `className`/`desc`/`cloneFrom`/`cast`.

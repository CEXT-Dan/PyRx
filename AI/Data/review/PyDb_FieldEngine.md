---
module: PyDb
class: FieldEngine
verdict: FINDINGS
pyi: pyrx/PyDb.pyi:16134
binding: PyRxCore/PyDbField.cpp:634
---
## Findings
- [WARNING] WRAPPER_BODY — PyRxCore/PyDbField.cpp:639 (binding side) vs M:\Dev\ArxSdk\ZWCAD_2025_ZRXSDK\inc\zAcField.h:93 (C++/SDK side)
  Evidence: `evaluationOption` is bound unconditionally at PyRxCore/PyDbField.cpp:639 and declared at PyRxCore/PyDbField.h:153, but its body at PyRxCore/PyDbField.cpp:728-729 throws `PyNotimplementedByHost()` under `#if defined(_ZRXTARGET270) || defined(_BRXTARGET270)`. `_ZRXTARGET270` is defined for every `_ZRXTARGET <= 270` at PyRxCore/StdAfx.h:67-69 (so all ZWCAD builds, including `_ZRXTARGET=250` for ZWCAD 2025), yet the ZWCAD 2025 SDK declares `ZcDbField::EvalOption evaluationOption(void) const` on `ZcFdFieldEngine` at M:\Dev\ArxSdk\ZWCAD_2025_ZRXSDK\inc\zAcField.h:93 (also ZWCAD 2026 at M:\Dev\ArxSdk\ZWCAD_2026_ZRXSDK\inc\zAcField.h:93 and ZWCAD 2027 at M:\Dev\ArxSdk\ZWCAD_2027_ZRXSDK\inc\Field\ZcFdFieldEngine.h:11), and `acdbGetFieldEngine` maps to `zcdbGetFieldEngine` at M:\Dev\ArxSdk\ZWCAD_2027_ZRXSDK\arxport\inc\DbField.h:113-114. Only ZWCAD 2024 lacks the engine declaration (M:\Dev\ArxSdk\ZWCAD_2024_ZRXSDK\inc\zAcField.h:75-96), while the `_BRXTARGET270` half is justified because the BRX V27 engine header declares no `evaluationOption` at M:\Dev\ArxSdk\BRXSDK_PYRX_V27_1_05\inc\AcFd\AcFdFieldEngine.h:19-24.
  Proposed fix: Narrow the ZRX half of the guard from `_ZRXTARGET270` to `_ZRXTARGET240` (PyRxCore/StdAfx.h:58-60) in `PyDbFieldEngine::evaluationOption`, keeping `_BRXTARGET270`, so the SDK call at PyRxCore/PyDbField.cpp:731 is reached on ZWCAD 2025+.
- [WARNING] WRAPPER_BODY — PyRxCore/PyDbField.cpp:641 (binding side) vs M:\Dev\ArxSdk\ZWCAD_2025_ZRXSDK\inc\zAcField.h:95 (C++/SDK side)
  Evidence: `setEvaluationOption` is bound unconditionally at PyRxCore/PyDbField.cpp:641 and declared at PyRxCore/PyDbField.h:154, but its body at PyRxCore/PyDbField.cpp:737-738 throws `PyNotimplementedByHost()` under the same `#if defined(_ZRXTARGET270) || defined(_BRXTARGET270)` guard. `_ZRXTARGET270` covers all ZWCAD builds (PyRxCore/StdAfx.h:67-69), yet the ZWCAD 2025 SDK declares `Zcad::ErrorStatus setEvaluationOption(ZcDbField::EvalOption)` on `ZcFdFieldEngine` at M:\Dev\ArxSdk\ZWCAD_2025_ZRXSDK\inc\zAcField.h:95 (also ZWCAD 2026 at M:\Dev\ArxSdk\ZWCAD_2026_ZRXSDK\inc\zAcField.h:95 and ZWCAD 2027 at M:\Dev\ArxSdk\ZWCAD_2027_ZRXSDK\inc\Field\ZcFdFieldEngine.h:19), while only ZWCAD 2024 lacks the engine declaration (M:\Dev\ArxSdk\ZWCAD_2024_ZRXSDK\inc\zAcField.h:75-96) and BRX V27 likewise lacks it (M:\Dev\ArxSdk\BRXSDK_PYRX_V27_1_05\inc\AcFd\AcFdFieldEngine.h:19-24).
  Proposed fix: Narrow the ZRX half of the guard from `_ZRXTARGET270` to `_ZRXTARGET240` in `PyDbFieldEngine::setEvaluationOption`, keeping `_BRXTARGET270`, so the SDK call at PyRxCore/PyDbField.cpp:740 is reached on ZWCAD 2025+.
- [INFO] TEST_GAP — PyRxCore/PyDbField.cpp:634 (binding side) vs AI/Data/classes_without_tests.json:1323 (C++/SDK side)
  Evidence: `PyDb` / `FieldEngine` is listed in AI/Data/classes_without_tests.json:1323-1324 and has no entry in AI/Data/tested_classes.json; context only, not a defect by itself.
  Proposed fix: Add a CAD test exercising the bound `FieldEngine` methods (at minimum `getEngine`, `evaluatorLoaderCount`, `isEvaluatorLoaded`, and the evaluation-option accessors).

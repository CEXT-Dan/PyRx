---
module: PyDb
class: Transparency
verdict: FINDINGS
pyi: pyrx/PyDb.pyi:32962
binding: PyRxCore/PyCmColorBase.cpp:245
---
## Findings
- [WARNING] MISSING_BINDING — PyRxCore/PyCmColorBase.cpp:246-247 (binding side) vs M:\Dev\ArxSdk\ARX2027\inc\dbcolor.h:409 (SDK side)
  Evidence: The `class_<AcCmTransparency>("Transparency")` chain binds only `init<double>` at PyRxCore/PyCmColorBase.cpp:246 and `init<Adesk::UInt8>` at PyRxCore/PyCmColorBase.cpp:247, and pyrx/PyDb.pyi:32963 likewise shows only `__init__(self, alpha: int | float, /)`. The SDK default constructor exists on every host — ARX2027 at M:\Dev\ArxSdk\ARX2027\inc\dbcolor.h:409 (`AcCmTransparency() { mAM.whole = kTransparencyByLayer; }`), BRX V27 at M:\Dev\ArxSdk\BRXSDK_PYRX_V27_1_05\inc\AcCm\AcCmTransparency.h:45, GRX27 at M:\Dev\ArxSdk\GRXSDK27\inc\dbcolor.h:433, and ZRX27 at M:\Dev\ArxSdk\ZWCAD_2027_ZRXSDK\inc\Color\ZcCmTransparency.h:25 — so `Transparency()` cannot be constructed, unlike the sibling `Color` chain which binds `init<>` at PyRxCore/PyCmColorBase.cpp:190. All other bound methods match the SDK as a set (`setAlpha`/`setAlphaPercent`/`setMethod`/`alpha`/`alphaPercent`/`isByAlpha`/`isByBlock`/`isByLayer`/`isClear`/`isSolid` at PyRxCore/PyCmColorBase.cpp:248-260 vs M:\Dev\ArxSdk\ARX2027\inc\dbcolor.h:419-432), the `TransparencyMethod` enum values at PyRxCore/PyCmColorBase.cpp:266-271 match M:\Dev\ArxSdk\ARX2027\inc\dbcolor.h:393-400, and the `isInvalid` guard at PyRxCore/PyCmColorBase.cpp:255-257 is correct: BRX headers never declare `isInvalid` (e.g. M:\Dev\ArxSdk\BRXSDK_PYRX_V27_1_05\inc\AcCm\AcCmTransparency.h:44-62) and `_BRXTARGET270` is defined for every `_BRXTARGET <= 270` at PyRxCore/StdAfx.h:93-95, while ARX/GRX/ZRX declare it (e.g. M:\Dev\ArxSdk\ARX2027\inc\dbcolor.h:430).
  Proposed fix: Add `.def(init<>())` before the `init<double>` at PyRxCore/PyCmColorBase.cpp:246 and regenerate pyrx/PyDb.pyi.
- [INFO] TEST_GAP — PyRxCore/PyCmColorBase.cpp:245 (binding side) vs AI/Data/classes_without_tests.json:1762-1765 (test inventory side)
  Evidence: `PyDb.Transparency` is listed in AI/Data/classes_without_tests.json:1762-1765 and has no entry in AI/Data/tested_classes.json; context only, not a defect by itself.
  Proposed fix: Add a CAD test exercising the constructors, getter/setter pairs, `isBy*`/`isClear`/`isSolid`/`isInvalid`, `setMethod`, and `__eq__`/`__ne__`.

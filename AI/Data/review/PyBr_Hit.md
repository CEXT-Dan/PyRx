---
module: PyBr
class: Hit
verdict: FINDINGS
pyi: pyrx/PyBr.pyi:394
binding: PyRxCore/PyBrEntity.cpp:16
---
## Findings
- [WARNING] WRAPPER_BODY — PyRxCore/PyBrEntity.cpp:21-26, 69-78, 80-89, 98-105, 107-116, 118-125 (binding side) vs M:\Dev\ArxSdk\BRXSDK_PYRX_V27_1_05\utils\brep\inc\AcBr\AcBrHit.h:25-33 (C++/SDK side)
  Evidence: The `.pyi` advertises `getEntityEntered`, `getEntityAssociated`, `getValidationLevel`, `setValidationLevel`, and `brepChanged` unconditionally at pyrx/PyBr.pyi:397, 410-411, 414, 417, and the `.def` chain binds all five at PyRxCore/PyBrEntity.cpp:21-22, 24-26, but each wrapper body throws `PyNotimplementedByHost()` under `#if defined(_BRXTARGET270)` (PyRxCore/PyBrEntity.cpp:71-72, 82-83, 100-101, 109-110, 120-121) and only calls `impObj()` in the `#else` branch. `_BRXTARGET270` is defined for every `_BRXTARGET <= 270` at PyRxCore/StdAfx.h:93-95, so all five are unreachable on BricsCAD builds. The BRX V27 SDK declares all five — `getEntityAssociated`/`getEntityEntered` at AcBrHit.h:25-26, `getValidationLevel` at :30, `setValidationLevel` at :32, and `brepChanged` at :33 — matching ARX2027 at M:\Dev\ArxSdk\ARX2027\utils\brep\inc\brhit.h:167, 170, 176-178. The unguarded siblings `getEntityHit` and `getPoint` at PyRxCore/PyBrEntity.cpp:62-67 and :91-96 use the same `impObj()` pattern successfully. The `#else` bodies themselves use the correct receiver, out-parameters, and return types.
  Proposed fix: Remove the `_BRXTARGET270` guards from `PyBrHit::getEntityEntered`, `getEntityAssociated`, `setValidationLevel`, `getValidationLevel`, and `brepChanged` at PyRxCore/PyBrEntity.cpp:69-125 so they call `impObj()` on all hosts, or document the build constraint that requires the guards.
- [INFO] TEST_GAP — PyRxCore/PyBrEntity.cpp:16 (binding side) vs AI/Data/classes_without_tests.json:458-461 (C++/SDK side)
  Evidence: `Hit` is listed in AI/Data/classes_without_tests.json:458-461 and has no entry in AI/Data/tested_classes.json; context only, not a defect by itself. The remaining bindings match across layers: `init<>` at PyRxCore/PyBrEntity.cpp:17 matches `__init__(self, /)` at pyrx/PyBr.pyi:395, `className` at :27 returns `"AcBrHit"` at :132-135, `desc` at :28 delegates to `AcBrHit::desc()` at :127-130, and the `isEqualTo`/`isNull`/`getEntityHit`/`getPoint` bodies at :52-67 and :91-96 use the correct `impObj()` receivers for M:\Dev\ArxSdk\ARX2027\utils\brep\inc\brhit.h:155-173.
  Proposed fix: Add a CAD test covering `Hit()`, `getEntityHit`/`getEntityEntered`/`getEntityAssociated`, `getPoint`, `getValidationLevel`/`setValidationLevel`, `brepChanged`, `isEqualTo`/`isNull`, `className`, and `desc`, including `_BRXTARGET270` builds once the guards above are fixed.

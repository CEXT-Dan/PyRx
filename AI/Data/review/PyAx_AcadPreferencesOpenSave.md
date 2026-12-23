---
module: PyAx
class: AcadPreferencesOpenSave
verdict: FINDINGS
pyi: pyrx/PyAx.pyi:5084
binding: PyRxCore/PyAcadObject.cpp:1972
---
## Findings
- [WARNING] MISSING_BINDING — PyRxCore/PyAcAx.cpp:313 (binding side) vs PyRxCore/PyAcAxCommon.h:319 (C++/SDK side)
  Evidence: `PyAcARXDemandLoad` is defined at PyRxCore/PyAcAxCommon.h:319 and used by `.def` bindings PyRxCore/PyAcadObject.cpp:1989-1990, but no `enum_<PyAcARXDemandLoad>("AcARXDemandLoad")` registration exists anywhere in the repo (unlike the neighbouring `AcXRefDemandLoad` at PyRxCore/PyAcAx.cpp:313-318); consequently `pyrx/PyAx.pyi:5107` references a `PyAx.AcARXDemandLoad` type that is defined nowhere in the `.pyi`, and `demandLoadARXApp()` degrades to `object` (see next finding).
  Proposed fix: Register `enum_<PyAcARXDemandLoad>("AcARXDemandLoad")` in PyRxCore/PyAcAx.cpp with values `acDemanLoadDisable` (0), `acDemandLoadOnObjectDetect` (1), `acDemandLoadCmdInvoke` (2) matching M:\Dev\ArxSdk\ARX2009\inc-win32\acadi.h:3014-3018, then regenerate the `.pyi`.
- [WARNING] SIG_PYI_VS_DEF — pyrx/PyAx.pyi:5096 (binding side) vs PyRxCore/PyAcadObject.h:483 (C++/SDK side)
  Evidence: pyi says `def demandLoadARXApp(self, /) -> object: ...`; the `.def` at PyRxCore/PyAcadObject.cpp:1990 infers the return type from C++, which returns `PyAcARXDemandLoad` (PyRxCore/PyAcadObject.h:483, PyRxCore/PyAcadObject.cpp:2094-2097), ultimately `AcARXDemandLoad` from M:\Dev\ArxSdk\ARX2009\inc-win32\acadi.h:130078-130079.
  Proposed fix: Change the pyi return annotation to `PyAx.AcARXDemandLoad` (requires the enum registration in the previous finding).
- [INFO] TEST_GAP — PyRxCore/PyAcadObject.cpp:1972 (binding side) vs AI/Data/classes_without_tests.json:260 (C++/SDK side)
  Evidence: The class is listed in `classes_without_tests.json` and has no CAD test coverage; this is context only, not a defect.
  Proposed fix: Add a CAD test exercising the getter/setter pairs bound at PyRxCore/PyAcadObject.cpp:1973-2000.

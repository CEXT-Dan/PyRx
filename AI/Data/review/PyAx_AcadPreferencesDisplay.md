---
module: PyAx
class: AcadPreferencesDisplay
verdict: FINDINGS
pyi: pyrx/PyAx.pyi:4908
binding: PyRxCore/PyAcadObject.cpp:1632
---
## Findings
- [BLOCKER] WRAPPER_BODY — PyRxCore/PyAcadObject.cpp:1652 (binding side) vs PyRxCore/PyAcadObject.cpp:1789 (C++/SDK side)
  Evidence: `.def("showRasterImage", ...)` and `PyAcadPreferencesDisplay::showRasterImage()` (declared `bool` at PyRxCore/PyAcadObject.h:417) should return the ShowRasterImage setting, but the body returns `impObj()->GetDockedVisibleLines()` (an `int`, PyRxCore/PyAcadObjectImpl.h:361) coerced to `bool`, instead of `impObj()->GetShowRasterImage()` (PyRxCore/PyAcadObjectImpl.h:363, SDK `get_ShowRasterImage` returning `VARIANT_BOOL` at M:\Dev\ArxSdk\ARX2027\inc-x64\acadi.h:115567). Any non-zero docked-visible-lines value therefore reports `True` regardless of the raster-image setting.
  Proposed fix: Change `PyAcadPreferencesDisplay::showRasterImage()` to `return impObj()->GetShowRasterImage();`
- [BLOCKER] SIG_DEF_VS_CPP — PyRxCore/PyAcadObject.cpp:1683 (binding side) vs PyRxCore/PyAcadObject.cpp:1944 (C++/SDK side)
  Evidence: `.def("setXRefFadeIntensity", ..., DS.ARGS({ "val:bool" }))` and `pyrx/PyAx.pyi:4960` (`setXRefFadeIntensity(self, val: bool, /)`) declare the parameter as `bool`, but `PyAcadPreferencesDisplay::setXRefFadeIntensity(long val)` (declared `long` at PyRxCore/PyAcadObject.h:448, impl `PyRxCore/PyAcadObjectImpl.h:394`) takes a `long`, matching the SDK `put_XRefFadeIntensity(long)` / `get_XRefFadeIntensity(long *path)` at M:\Dev\ArxSdk\ARX2027\inc-x64\acadi.h:115660. The getter `xrefFadeIntensity() -> int` (pyrx/PyAx.pyi:4968) confirms the value is an intensity, not a flag; `.pyi` and `DS.ARGS` agree with each other but both contradict the C++/SDK signature.
  Proposed fix: Change the `DS.ARGS` entry to `"val:int"` and the `.pyi` setter parameter to `int`.
- [INFO] TEST_GAP — AI/Data/classes_without_tests.json:248 (binding side) vs pyrx/PyAx.pyi:4908 (C++/SDK side)
  Evidence: `AcadPreferencesDisplay` is listed in `classes_without_tests.json` (module PyAx at line 248) and has no entry in `tested_classes.json`; the defects above would not be caught by the CAD test suite. This is context only, not a defect by itself.
  Proposed fix: Add CAD tests covering `showRasterImage()` and `setXRefFadeIntensity()`/`xrefFadeIntensity()` once the findings above are fixed.

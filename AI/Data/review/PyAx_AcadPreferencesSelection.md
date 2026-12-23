---
module: PyAx
class: AcadPreferencesSelection
verdict: FINDINGS
pyi: pyrx/PyAx.pyi:5176
binding: PyRxCore/PyAcadObject.cpp:2790
---
## Findings
- [INFO] TEST_GAP — PyRxCore/PyAcadObject.cpp:2790 (binding side) vs AI/Data/classes_without_tests.json:270-273 (test inventory side)
  Evidence: `PyAx.AcadPreferencesSelection` is listed in `AI/Data/classes_without_tests.json:270-273` and has no entry in `AI/Data/tested_classes.json`; context only, not a defect by itself. The binding itself matches across layers: the `class_<PyAcadPreferencesSelection>("AcadPreferencesSelection", boost::python::no_init)` chain at `PyRxCore/PyAcadObject.cpp:2790-2814` binds `setPickFirst`/`pickFirst`, `setPickAdd`/`pickAdd`, `setPickDrag`/`pickDrag`, `setPickAuto`/`pickAuto`, `setPickBoxSize`/`pickBoxSize`, `setDisplayGrips`/`displayGrips`, `setDisplayGripsWithinBlocks`/`displayGripsWithinBlocks`, `setGripColorSelected`/`gripColorSelected`, `setGripColorUnselected`/`gripColorUnselected`, `setGripSize`/`gripSize`, and `setPickGroup`/`pickGroup` with the same names, arity, parameter names (`flag`/`clr`), and return kinds as `pyrx/PyAx.pyi:5176-5206` and the declarations at `PyRxCore/PyAcadObject.h:654-686`; the wrapper bodies at `PyRxCore/PyAcadObject.cpp:2817-2935` forward each method in order to the matching `PyIAcadPreferencesSelectionImpl` method, whose bodies at `PyRxCore/PyAcadObjectImpl.cpp:3255-3422` call the corresponding `put_*`/`get_*` properties on the SDK `IAcadPreferencesSelection` at `M:\Dev\ArxSdk\ARX2011\inc-x64\acadi.h:149020-149084` (including the `_BRXTARGET270` `long` form of `DisplayGrips` confirmed at `M:\Dev\ArxSdk\BRXSDK_PYRX_V27_1_05\inc64\ax_bricscadapp.h:12107-12111`), with no swapped arguments, wrong receiver/member, or wrong constant/variable returned. `__reduce__` at `pyrx/PyAx.pyi:5182` is a generated stub entry, not a separate `.def`.
  Proposed fix: Add a CAD test exercising all eleven getter/setter pairs and static `className()` via `AcadPreferences.selection()`.

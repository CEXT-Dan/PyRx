---
module: PyAx
class: AcadPreferencesDrafting
verdict: FINDINGS
pyi: pyrx/PyAx.pyi:4970
binding: PyRxCore/PyAcadObject.cpp:2630
---
## Findings
- [INFO] TEST_GAP — PyRxCore/PyAcadObject.cpp:2630 (binding side) vs AI/Data/classes_without_tests.json:250-253 (test inventory side)
  Evidence: `PyAx.AcadPreferencesDrafting` is listed in `AI/Data/classes_without_tests.json:250-253` and has no entry in `AI/Data/tested_classes.json`; context only, not a defect by itself. The binding itself matches across layers: `no_init` at PyRxCore/PyAcadObject.cpp:2630 matches the non-instantiable `__init__` at pyrx/PyAx.pyi:4971-4975 and `__reduce__` at pyrx/PyAx.pyi:4976 is a generated stub not shadowed by this chain. All 23 `.def`s at PyRxCore/PyAcadObject.cpp:2631-2653 match pyrx/PyAx.pyi:4977-5000 as a set — 11 getter/setter pairs (`alignmentPointAcquisition`, `autoSnapAperture`, `autoSnapApertureSize`, `autoSnapMagnet`, `autoSnapMarker`, `autoSnapMarkerColor`, `autoSnapMarkerSize`, `autoSnapTooltip`, `autoTrackTooltip`, `fullScreenTrackingVector`, `polarTrackingVector`) with setter `DS.ARGS({ "flag:<type>" })` names/types matching the pyi `flag:` parameters (`bool`, `int` for the `long` C++ members, `PyAx.AcColor`, `PyAx.AcAlignmentPointAcquisition`) and static `className`. Declarations at PyRxCore/PyAcadObject.h:621-643 match, wrapper bodies at PyRxCore/PyAcadObject.cpp:2662-2775 forward each method to the same-named `PyIAcadPreferencesDraftingImpl` member (declared PyRxCore/PyAcadObjectImpl.h:552-573), and the impl bodies at PyRxCore/PyAcadObjectImpl.cpp:3114-3244 call the matching `get_*`/`put_*` member of SDK `IAcadPreferencesDrafting` at M:\Dev\ArxSdk\ARX2024\inc-x64\acadi.h:107865-107929 (`VARIANT_BOOL` for bools, `long` for sizes, `AcColor`, `AcAlignmentPointAcquisition`), with no swapped arguments, wrong receiver/member, or wrong constant; static `className` returns `"AcadPreferencesDrafting"` at PyRxCore/PyAcadObject.cpp:2772-2775.
  Proposed fix: Add a CAD test exercising the 11 getter/setter pairs and static `className()` via `AcadPreferences.drafting()`.

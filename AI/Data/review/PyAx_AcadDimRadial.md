---
module: PyAx
class: AcadDimRadial
verdict: FINDINGS
pyi: pyrx/PyAx.pyi:3078
binding: PyRxCore/PyAcadDimension.cpp:3584
---
## Findings
- [BLOCKER] WRAPPER_BODY — PyRxCore/PyAcadDimension.cpp:3637 (binding side) vs PyRxCore/PyAcadDimensionImpl.cpp:3884 (C++/SDK side)
  Evidence: Nine bool setters bind `DS.ARGS({ "...: bool" })` at PyRxCore/PyAcadDimension.cpp:3637, 3639, 3641, 3643, 3645, 3647, 3649, 3651, 3653 and declare `void Set...(bool val) const` at PyRxCore/PyAcadDimensionImpl.h:704, 706, 708, 710, 712, 714, 716, 718, 720, matching the `.pyi` setters at pyrx/PyAx.pyi:3131, 3135-3137, 3139-3140, 3141, 3143-3144, 3171, 3172, 3176, 3177, but the impl bodies pass the bare `bool` to the SDK `put_` accessor instead of converting to `VARIANT_BOOL`: `SetAltSuppressZeroInches` at PyRxCore/PyAcadDimensionImpl.cpp:3884, `SetAltToleranceSuppressLeadingZeros` at :3896, `SetAltToleranceSuppressTrailingZeros` at :3908, `SetAltToleranceSuppressZeroFeet` at :3920, `SetAltToleranceSuppressZeroInches` at :3932, `SetSuppressZeroFeet` at :3944, `SetSuppressZeroInches` at :3956, `SetToleranceSuppressZeroFeet` at :3968, and `SetToleranceSuppressZeroInches` at :3980. The SDK declares each of these `put_` accessors with a `VARIANT_BOOL` parameter, e.g. `put_AltSuppressZeroInches` at M:\Dev\ArxSdk\ARX2024\inc-x64\acadi.h:81356-81357, `put_AltToleranceSuppressLeadingZeros` at :81362-81363, `put_SuppressZeroFeet` at :81386-81387, and `put_ToleranceSuppressZeroInches` at :81404-81405, so `true` converts to `1` instead of `VARIANT_TRUE` (`-1`). The other bool setters in the same impl convert correctly, e.g. `SetAltUnits` at PyRxCore/PyAcadDimensionImpl.cpp:3583 and `SetAltSuppressZeroFeet` at :3872 use `val ? VARIANT_TRUE : VARIANT_FALSE`.
  Proposed fix: Change all nine `put_...(val)` calls listed above to `put_...(val ? VARIANT_TRUE : VARIANT_FALSE)`, matching the sibling bool setters.
- [INFO] TEST_GAP — PyRxCore/PyAcadDimension.cpp:3584 (binding side) vs AI/Data/classes_without_tests.json:106-109 (C++/SDK side)
  Evidence: `PyAx.AcadDimRadial` is listed in `AI/Data/classes_without_tests.json` at AI/Data/classes_without_tests.json:106-109 and has no entry in `AI/Data/tested_classes.json`; context only, not a defect by itself.
  Proposed fix: Add a CAD test exercising the bound getters/setters, `cast`, and `className`.

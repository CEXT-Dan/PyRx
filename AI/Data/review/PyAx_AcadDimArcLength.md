---
module: PyAx
class: AcadDimArcLength
verdict: FINDINGS
pyi: pyrx/PyAx.pyi:2736
binding: PyRxCore/PyAcadDimension.cpp:4666
---
## Findings
- [BLOCKER] WRAPPER_BODY — PyRxCore/PyAcadDimension.cpp:4734 (binding side) vs PyRxCore/PyAcadDimensionImpl.cpp:5053 (C++/SDK side)
  Evidence: Ten bool setters bind `DS.ARGS({ "suppress:bool" })` / `DS.ARGS({ "has_leader:bool" })` and declare `void Set...(bool val) const` (PyRxCore/PyAcadDimensionImpl.h:960, 962, 964, 966, 968, 970, 972, 974, 976, 981), matching the `.pyi` setters at pyrx/PyAx.pyi:2811, 2815-2818, 2866-2867, 2872-2873, 2854, but the impl bodies pass the bare `bool` to the SDK `put_` accessor instead of converting to `VARIANT_BOOL`: `setAltSuppressZeroInches` at PyRxCore/PyAcadDimensionImpl.cpp:5053, `setAltToleranceSuppressLeadingZeros` at :5065, `setAltToleranceSuppressTrailingZeros` at :5077, `setAltToleranceSuppressZeroFeet` at :5089, `setAltToleranceSuppressZeroInches` at :5101, `setSuppressZeroFeet` at :5113, `setSuppressZeroInches` at :5125, `setToleranceSuppressZeroFeet` at :5137, `setToleranceSuppressZeroInches` at :5149, and `setHasLeader` at :5492 (bindings at PyRxCore/PyAcadDimension.cpp:4734, 4736, 4738, 4740, 4742, 4744, 4746, 4748, 4750, 4801). The SDK declares each of these `put_` accessors with a `VARIANT_BOOL` parameter, e.g. `put_AltSuppressZeroInches` at M:\Dev\ArxSdk\ARX2028\inc-x64\acadi.h:98096-98097, `put_AltToleranceSuppressLeadingZeros` at :98102-98103, `put_SuppressZeroFeet` at :98126-98127, and `put_HasLeader` at :98243-98244, so `true` converts to `1` instead of `VARIANT_TRUE` (`-1`). The other bool setters in the same impl convert correctly, e.g. `SetAltUnits` at PyRxCore/PyAcadDimensionImpl.cpp:4655 and `SetAltSuppressZeroFeet` at :5041 use `val ? VARIANT_TRUE : VARIANT_FALSE`.
  Proposed fix: Change all ten `put_...(val)` calls listed above to `put_...(val ? VARIANT_TRUE : VARIANT_FALSE)`, matching the sibling bool setters.
- [INFO] TEST_GAP — PyRxCore/PyAcadDimension.cpp:4666 (binding side) vs AI/Data/classes_without_tests.json:94-97 (C++/SDK side)
  Evidence: `PyAx.AcadDimArcLength` is listed in `AI/Data/classes_without_tests.json` at AI/Data/classes_without_tests.json:94-97 and has no entry in `AI/Data/tested_classes.json`; context only, not a defect by itself.
  Proposed fix: Add a CAD test exercising the bound getters/setters, `cast`, and `className`.

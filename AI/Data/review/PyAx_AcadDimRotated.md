---
module: PyAx
class: AcadDimRotated
verdict: FINDINGS
pyi: pyrx/PyAx.pyi:3289
binding: PyRxCore/PyAcadDimension.cpp:2328
---
## Findings
- [BLOCKER] WRAPPER_BODY — PyRxCore/PyAcadDimension.cpp:2396 (binding side) vs PyRxCore/PyAcadDimensionImpl.cpp:2739 (C++/SDK side)
  Evidence: Nine bool setters pass the bare `bool` to the SDK `put_` accessor instead of converting to `VARIANT_BOOL`: `setAltSuppressZeroInches` at PyRxCore/PyAcadDimensionImpl.cpp:2739 (binding at PyRxCore/PyAcadDimension.cpp:2396), `setAltToleranceSuppressLeadingZeros` at :2751 (binding :2398), `setAltToleranceSuppressTrailingZeros` at :2763 (binding :2400), `setAltToleranceSuppressZeroFeet` at :2775 (binding :2402), `setAltToleranceSuppressZeroInches` at :2787 (binding :2404), `setSuppressZeroFeet` at :2799 (binding :2406), `setSuppressZeroInches` at :2811 (binding :2408), `setToleranceSuppressZeroFeet` at :2823 (binding :2410), and `setToleranceSuppressZeroInches` at :2835 (binding :2412). The SDK declares each of these `put_` accessors with a `VARIANT_BOOL` parameter at M:\Dev\ArxSdk\ARX2028\inc-x64\acadi.h:91668-91669, :91674-91675, :91680-91681, :91686-91687, :91692-91693, :91698-91699, :91704-91705, :91710-91711, and :91716-91717, so `true` converts to `1` instead of `VARIANT_TRUE` (`-1`). The other bool setters in the same impl convert correctly, e.g. `SetAltUnits` at PyRxCore/PyAcadDimensionImpl.cpp:2341 and `SetExtLineFixedLenSuppress` at :2967 use `val ? VARIANT_TRUE : VARIANT_FALSE`.
  Proposed fix: Change all nine `put_...(val)` calls listed above to `put_...(val ? VARIANT_TRUE : VARIANT_FALSE)`, matching the sibling bool setters.
- [INFO] TEST_GAP — PyRxCore/PyAcadDimension.cpp:2328 (binding side) vs AI/Data/classes_without_tests.json:114-117 (C++/SDK side)
  Evidence: `PyAx.AcadDimRotated` is listed in `AI/Data/classes_without_tests.json` at AI/Data/classes_without_tests.json:114-117 and has no entry in `AI/Data/tested_classes.json`; context only, not a defect by itself. Apart from the finding above, the `class_<...>` chain at PyRxCore/PyAcadDimension.cpp:2328-2458 matches the `.pyi` slice at pyrx/PyAx.pyi:3289-3428 as a set (129 `.def`s; `__init__` is `no_init` and `__reduce__` is a generated stub), with `DS.ARGS` names/types matching the `.pyi` and the declarations at PyRxCore/PyAcadDimension.h:446-585, and the wrapper bodies at PyRxCore/PyAcadDimension.cpp:2461-3117 forward each method to the same-named `PyIAcadDimRotatedImpl` call, which forwards to the matching `get_`/`put_` property on `IAcadDimRotated` at M:\Dev\ArxSdk\ARX2028\inc-x64\acadi.h:91455-91845; `measurement` is correctly read-only (getter only at :91743-91744).
  Proposed fix: Add a CAD test exercising the bound getters/setters, `cast`, and `className`.

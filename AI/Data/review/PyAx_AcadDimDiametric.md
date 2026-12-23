---
module: PyAx
class: AcadDimDiametric
verdict: FINDINGS
pyi: pyrx/PyAx.pyi:2887
binding: PyRxCore/PyAcadDimension.cpp:1718
---
## Findings
- [BLOCKER] SIG_DEF_VS_CPP — PyRxCore/PyAcadDimension.cpp:1725 (binding side) vs PyRxCore/PyAcadDimension.h:345 (C++/SDK side)
  Evidence: `DS.ARGS({ "scale_flag: bool" })` at PyRxCore/PyAcadDimension.cpp:1725 and `setAltUnitsScale(self, scale_flag: bool, /)` at pyrx/PyAx.pyi:2952 say `bool`, but the wrapper declares `void setAltUnitsScale(double val) const` at PyRxCore/PyAcadDimension.h:345, implements it as `double` at PyRxCore/PyAcadDimension.cpp:1855-1857, forwards to `SetAltUnitsScale(double)` at PyRxCore/PyAcadDimensionImpl.h:325 / PyRxCore/PyAcadDimensionImpl.cpp:1769-1771, and the SDK `put_AltUnitsScale` takes `ACAD_NOUNITS Scale` at M:\Dev\ArxSdk\ARX2028\inc-x64\acadi.h:82878-82879 (matching the `float` getter at pyrx/PyAx.pyi:2908).
  Proposed fix: Change the `DS.ARGS` type at PyRxCore/PyAcadDimension.cpp:1725 and the `.pyi` parameter at pyrx/PyAx.pyi:2952 from `bool` to `float` (rename `scale_flag` to `scale_factor`).
- [BLOCKER] WRAPPER_BODY — PyRxCore/PyAcadDimension.cpp:1771 (binding side) vs PyRxCore/PyAcadDimensionImpl.cpp:2049 (C++/SDK side)
  Evidence: Nine bool setters pass the bare `bool` to the SDK `put_` accessor instead of converting to `VARIANT_BOOL`: `setAltSuppressZeroInches` at PyRxCore/PyAcadDimensionImpl.cpp:2049, `setAltToleranceSuppressLeadingZeros` at :2061, `setAltToleranceSuppressTrailingZeros` at :2073, `setAltToleranceSuppressZeroFeet` at :2085, `setAltToleranceSuppressZeroInches` at :2097, `setSuppressZeroFeet` at :2109, `setSuppressZeroInches` at :2121, `setToleranceSuppressZeroFeet` at :2133, and `setToleranceSuppressZeroInches` at :2145 (bindings at PyRxCore/PyAcadDimension.cpp:1771, :1773, :1775, :1777, :1779, :1781, :1783, :1785, :1787). The SDK declares each of these `put_` accessors with a `VARIANT_BOOL` parameter at M:\Dev\ArxSdk\ARX2028\inc-x64\acadi.h:83022-83023, :83028-83029, :83034-83035, :83040-83041, :83046-83047, :83052-83053, :83058-83059, :83064-83065, :83070-83071, so `true` converts to `1` instead of `VARIANT_TRUE` (`-1`). Sibling bool setters in the same impl convert correctly, e.g. `SetAltSuppressZeroFeet` at PyRxCore/PyAcadDimensionImpl.cpp:2037 and `SetAltSuppressLeadingZeros` at :2013 use `val ? VARIANT_TRUE : VARIANT_FALSE`.
  Proposed fix: Change all nine `put_...(val)` calls listed above to `put_...(val ? VARIANT_TRUE : VARIANT_FALSE)`, matching the sibling bool setters.
- [WARNING] MISSING_BINDING — PyRxCore/PyAcadDimension.cpp:1718 (binding side) vs M:\Dev\ArxSdk\ARX2028\inc-x64\acadi.h:82881 (C++/SDK side)
  Evidence: The `class_<...>` chain at PyRxCore/PyAcadDimension.cpp:1718-1816 has no `.def` for `altRoundDistance`/`setAltRoundDistance` and pyrx/PyAx.pyi:2887-2993 has no corresponding methods; there is also no wrapper declaration in PyRxCore/PyAcadDimension.h:332-440 and no impl in PyRxCore/PyAcadDimensionImpl.h:314-417. The SDK declares `get_AltRoundDistance`/`put_AltRoundDistance` with `double Distance` at M:\Dev\ArxSdk\ARX2028\inc-x64\acadi.h:82881-82885, and every other dimension type exposes this pair (e.g. `PyAcadDimRotated` at PyRxCore/PyAcadDimension.h:459-460).
  Proposed fix: Add `altRoundDistance`/`setAltRoundDistance` to the wrapper, impl, binding chain, and `.pyi`, forwarding to the SDK `get_`/`put_AltRoundDistance`.
- [INFO] TEST_GAP — PyRxCore/PyAcadDimension.cpp:1718 (binding side) vs AI/Data/classes_without_tests.json:98 (C++/SDK side)
  Evidence: `PyAx.AcadDimDiametric` is listed in `AI/Data/classes_without_tests.json` at AI/Data/classes_without_tests.json:98-101 and has no entry in `AI/Data/tested_classes.json`; context only, not a defect by itself.
  Proposed fix: Add a CAD test exercising the bound getters/setters, `cast`, and `className`.

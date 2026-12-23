---
module: PyAx
class: AcadDimAligned
verdict: FINDINGS
pyi: pyrx/PyAx.pyi:2504
binding: PyRxCore/PyAcadDimension.cpp:396
---
## Findings
- [BLOCKER] SIG_DEF_VS_CPP — PyRxCore/PyAcadDimension.cpp:501 (binding side) vs PyRxCore/PyAcadDimension.h:202 (C++/SDK side)
  Evidence: `DS.ARGS({ "fixed_length: bool" })` at PyRxCore/PyAcadDimension.cpp:501 and `setExtLineFixedLen(self, fixed_length: bool, /)` at pyrx/PyAx.pyi:2607 say `bool`, but the wrapper declares `void setExtLineFixedLen(double val) const` at PyRxCore/PyAcadDimension.h:202, implements it as `double` at PyRxCore/PyAcadDimension.cpp:1082-1084, forwards to `SetExtLineFixedLen(double)` at PyRxCore/PyAcadDimensionImpl.h:194, and the SDK `put_ExtLineFixedLen` takes `double FixedLen` at M:\Dev\ArxSdk\ARX2028\inc-x64\axdb.h:76108-76109 (matching the `float` getter at pyrx/PyAx.pyi:2554).
  Proposed fix: Change the `DS.ARGS` type at PyRxCore/PyAcadDimension.cpp:501 and the `.pyi` parameter at pyrx/PyAx.pyi:2607 from `bool` to `float`.
- [WARNING] MISSING_BINDING — PyRxCore/PyAcadDimension.cpp:396 (binding side) vs PyRxCore/PyAcadDimension.h:100 (C++/SDK side)
  Evidence: The `class_<...>` chain at PyRxCore/PyAcadDimension.cpp:396-524 has no `.def` for `altUnitsScale`/`setAltUnitsScale` and pyrx/PyAx.pyi:2504-2641 has no corresponding methods, but the wrapper declares both at PyRxCore/PyAcadDimension.h:100-101, implements them at PyRxCore/PyAcadDimension.cpp:572-580 via `GetAltUnitsScale`/`SetAltUnitsScale(double)` at PyRxCore/PyAcadDimensionImpl.h:92-93, and the SDK declares `get_AltUnitsScale`/`put_AltUnitsScale` with `ACAD_NOUNITS` at M:\Dev\ArxSdk\ARX2028\inc-x64\axdb.h:75802-75806.
  Proposed fix: Bind `altUnitsScale` and `setAltUnitsScale` in the chain and add matching `.pyi` methods.
- [WARNING] MISSING_BINDING — PyRxCore/PyAcadDimension.cpp:396 (binding side) vs PyRxCore/PyAcadDimension.h:102 (C++/SDK side)
  Evidence: The `class_<...>` chain at PyRxCore/PyAcadDimension.cpp:396-524 has no `.def` for `altRoundDistance`/`setAltRoundDistance` and pyrx/PyAx.pyi:2504-2641 has no corresponding methods, but the wrapper declares both at PyRxCore/PyAcadDimension.h:102-103, implements them at PyRxCore/PyAcadDimension.cpp:582-590 via `GetAltRoundDistance`/`SetAltRoundDistance(double)` at PyRxCore/PyAcadDimensionImpl.h:94-95, and the SDK declares `get_AltRoundDistance`/`put_AltRoundDistance` with `double` at M:\Dev\ArxSdk\ARX2028\inc-x64\axdb.h:75808-75812.
  Proposed fix: Bind `altRoundDistance` and `setAltRoundDistance` in the chain and add matching `.pyi` methods.
- [WARNING] MISSING_BINDING — PyRxCore/PyAcadDimension.cpp:396 (binding side) vs PyRxCore/PyAcadDimension.h:104 (C++/SDK side)
  Evidence: The `class_<...>` chain at PyRxCore/PyAcadDimension.cpp:396-524 has no `.def` for `altTolerancePrecision`/`setAltTolerancePrecision` and pyrx/PyAx.pyi:2504-2641 has no corresponding methods, but the wrapper declares both at PyRxCore/PyAcadDimension.h:104-105, implements them at PyRxCore/PyAcadDimension.cpp:592-600 via `GetAltTolerancePrecision`/`SetAltTolerancePrecision` at PyRxCore/PyAcadDimensionImpl.h:96-97, and the SDK declares `get_AltTolerancePrecision`/`put_AltTolerancePrecision` with `AcDimPrecision` at M:\Dev\ArxSdk\ARX2028\inc-x64\axdb.h:75814-75818.
  Proposed fix: Bind `altTolerancePrecision` and `setAltTolerancePrecision` in the chain and add matching `.pyi` methods.
- [INFO] TEST_GAP — PyRxCore/PyAcadDimension.cpp:396 (binding side) vs AI/Data/classes_without_tests.json:86-89 (C++/SDK side)
  Evidence: `PyAx.AcadDimAligned` is listed in `AI/Data/classes_without_tests.json` at AI/Data/classes_without_tests.json:86-89 and has no entry in `AI/Data/tested_classes.json`; context only, not a defect by itself.
  Proposed fix: Add a CAD test exercising the bound getters/setters, `cast`, and `className`.

---
module: PyAx
class: AcadDimAligned
verdict: FINDINGS
pyi: pyrx/PyAx.pyi:2504
binding: PyRxCore/PyAcadDimension.cpp:396
---
## Findings


- [WARNING] MISSING_BINDING — PyRxCore/PyAcadDimension.cpp:396 (binding side) vs PyRxCore/PyAcadDimension.h:102 (C++/SDK side)
  Evidence: The `class_<...>` chain at PyRxCore/PyAcadDimension.cpp:396-524 has no `.def` for `altRoundDistance`/`setAltRoundDistance` and pyrx/PyAx.pyi:2504-2641 has no corresponding methods, but the wrapper declares both at PyRxCore/PyAcadDimension.h:102-103, implements them at PyRxCore/PyAcadDimension.cpp:582-590 via `GetAltRoundDistance`/`SetAltRoundDistance(double)` at PyRxCore/PyAcadDimensionImpl.h:94-95, and the SDK declares `get_AltRoundDistance`/`put_AltRoundDistance` with `double` at M:\Dev\ArxSdk\ARX2028\inc-x64\axdb.h:75808-75812.
  Proposed fix: Bind `altRoundDistance` and `setAltRoundDistance` in the chain and add matching `.pyi` methods.

- [WARNING] MISSING_BINDING — PyRxCore/PyAcadDimension.cpp:396 (binding side) vs PyRxCore/PyAcadDimension.h:104 (C++/SDK side)
  Evidence: The `class_<...>` chain at PyRxCore/PyAcadDimension.cpp:396-524 has no `.def` for `altTolerancePrecision`/`setAltTolerancePrecision` and pyrx/PyAx.pyi:2504-2641 has no corresponding methods, but the wrapper declares both at PyRxCore/PyAcadDimension.h:104-105, implements them at PyRxCore/PyAcadDimension.cpp:592-600 via `GetAltTolerancePrecision`/`SetAltTolerancePrecision` at PyRxCore/PyAcadDimensionImpl.h:96-97, and the SDK declares `get_AltTolerancePrecision`/`put_AltTolerancePrecision` with `AcDimPrecision` at M:\Dev\ArxSdk\ARX2028\inc-x64\axdb.h:75814-75818.
  Proposed fix: Bind `altTolerancePrecision` and `setAltTolerancePrecision` in the chain and add matching `.pyi` methods.
  
- [INFO] TEST_GAP — PyRxCore/PyAcadDimension.cpp:396 (binding side) vs AI/Data/classes_without_tests.json:86-89 (C++/SDK side)
  Evidence: `PyAx.AcadDimAligned` is listed in `AI/Data/classes_without_tests.json` at AI/Data/classes_without_tests.json:86-89 and has no entry in `AI/Data/tested_classes.json`; context only, not a defect by itself.
  Proposed fix: Add a CAD test exercising the bound getters/setters, `cast`, and `className`.

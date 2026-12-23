---
module: PyBrxCv
class: CvDbStylePartDisplaySettings
verdict: FINDINGS
pyi: pyrx/PyBrxCv.pyi:2293
binding: PyRxCore/PyBrxCvDbLabel.cpp:17
---
## Findings
- [INFO] TEST_GAP — PyRxCore/PyBrxCvDbLabel.cpp:17 (binding side) vs AI/Data/classes_without_tests.json:902-905 (C++/SDK side)
  Evidence: `PyBrxCv.CvDbStylePartDisplaySettings` is listed in AI/Data/classes_without_tests.json:902-905 and has no entry in AI/Data/tested_classes.json; context only, not a defect by itself. The binding itself matches across layers: the `class_<...>` chain at PyRxCore/PyBrxCvDbLabel.cpp:17-34 (`no_init`, 16 methods) matches the `.pyi` slice at pyrx/PyBrxCv.pyi:2293-2315 in names, return types, and `DS.ARGS` parameter names/types (e.g. `setColor` `clr: PyDb.Color`, `setLayer`/`setLineType`/`setPlotStyleNameId` `id: PyDb.ObjectId`, `setLineTypeScale`/`setLineWeight`/`setPlotStyleNameType`/`setVisible` `val`), the wrapper declarations at PyRxCore/PyBrxCvDbLabel.h:29-44, and the bodies at PyRxCore/PyBrxCvDbLabel.cpp:42-120, which each forward to the same-named SDK member and use `PyThrowBadEs` for the `ErrorStatus` setters. The SDK declarations at M:\Dev\ArxSdk\BRXSDK_PYRX_V27_1_05\inc\BrxSpecific\civil\BrxCvDbStylePartDisplaySettings.h:16-38 match (byte-identical header in all four SDK copies found).
  Proposed fix: Add a CAD test exercising representative accessors/setters bound at PyRxCore/PyBrxCvDbLabel.cpp:17-34, including `color`/`setColor`, `layer`/`setLayer`, `lineType`/`setLineType`, `plotStyleNameType`/`setPlotStyleNameType`, and `plotStyleNameId`/`setPlotStyleNameId`.

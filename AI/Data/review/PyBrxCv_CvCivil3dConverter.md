---
module: PyBrxCv
class: CvCivil3dConverter
verdict: FINDINGS
pyi: pyrx/PyBrxCv.pyi:478
binding: PyRxCore/PyBrxCvDbAlignments.cpp:118
---
## Findings
- [WARNING] MISSING_BINDING — PyRxCore/PyBrxCvDbAlignments.cpp:118 (binding side) vs PyRxCore/PyBrxCvDbAlignments.h:60 (C++/SDK side)
  Evidence: `PyBrxCvCivil3dConverter` declares `bool isValid() const` at PyRxCore/PyBrxCvDbAlignments.h:60 and implements it by forwarding to `impObj()->isValid()` at PyRxCore/PyBrxCvDbAlignments.cpp:140-143, matching the SDK declaration `bool isValid() const` at M:\Dev\ArxSdk\BRXSDK_PYRX_V27_1_05\inc\BrxSpecific\civil\BrxCvCivil3dConverter.h:133. The `class_<PyBrxCvCivil3dConverter>` chain at PyRxCore/PyBrxCvDbAlignments.cpp:118-127 binds only the two `init` overloads, `getCivilEntities`, `convert`, `attachedLabels`, `unattachedLabels`, `getInsertedEntities`, and `className` — there is no `.def("isValid", ...)`, and `pyrx/PyBrxCv.pyi:478-496` likewise has no `isValid` method.
  Proposed fix: Add `.def("isValid", &PyBrxCvCivil3dConverter::isValid, DS.ARGS())` to the chain at PyRxCore/PyBrxCvDbAlignments.cpp:118-127 and add `def isValid(self, /) -> bool: ...` to `pyrx/PyBrxCv.pyi:478-496` (regenerating the `.pyi` from the rebuilt binary if applicable).
- [INFO] TEST_GAP — PyRxCore/PyBrxCvDbAlignments.cpp:118 (binding side) vs AI/Data/classes_without_tests.json:758-761 (C++/SDK side)
  Evidence: `CvCivil3dConverter` is listed in AI/Data/classes_without_tests.json:758-761 and has no entry in AI/Data/tested_classes.json; context only, not a defect by itself. Apart from the missing `isValid` binding above, the bound methods match across layers: the constructors at PyRxCore/PyBrxCvDbAlignments.cpp:119-120,135-138 forward in order to the SDK constructor at M:\Dev\ArxSdk\BRXSDK_PYRX_V27_1_05\inc\BrxSpecific\civil\BrxCvCivil3dConverter.h:129, and `getCivilEntities`, `convert` (pair order `first` = entity info, `second` = `ObjectId` at PyRxCore/PyBrxCvDbAlignments.cpp:168, SDK typedef at BrxCvCivil3dConverter.h:28), `attachedLabels`, `unattachedLabels`, and `getInsertedEntities` forward to the corresponding SDK methods at BrxCvCivil3dConverter.h:136,140,144,148,152.
  Proposed fix: Add a CAD test exercising both constructors, `isValid()`, `getCivilEntities()`, `convert()`, `attachedLabels()`, `unattachedLabels()`, and `getInsertedEntities()`.

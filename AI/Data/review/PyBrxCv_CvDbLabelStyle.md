---
module: PyBrxCv
class: CvDbLabelStyle
verdict: FINDINGS
pyi: pyrx/PyBrxCv.pyi:1395
binding: PyRxCore/PyBrxCvDbLabel.cpp:545
---
## Findings
- [BLOCKER] SIG_PYI_VS_DEF — pyrx/PyBrxCv.pyi:1456 (binding side) vs PyRxCore/PyBrxCvDbLabel.cpp:837 (C++/SDK side)
  Evidence: `.pyi` declares `expressionAt(self, index: int, /) -> tuple[str, str]` at pyrx/PyBrxCv.pyi:1456 and the `.def` at PyRxCore/PyBrxCvDbLabel.cpp:577 imposes no return-type override, but the wrapper body at PyRxCore/PyBrxCvDbLabel.cpp:830-837 returns `boost::python::make_tuple(wstr_to_utf8(name), wstr_to_utf8(expr), type)` — a 3-tuple — after filling `name`, `expr`, and `BrxCvDataType type` via the SDK `expressionAt(Adesk::UInt32, AcString&, AcString&, BrxCvDataType&)` at M:\Dev\ArxSdk\BRXSDK_PYRX_V27_1_05\inc\BrxSpecific\civil\BrxCvDbLabelStyle.h:92. The third (type) element is missing from the `.pyi`.
  Proposed fix: Change pyrx/PyBrxCv.pyi:1456 to `-> tuple[str, str, PyBrxCv.CvDataType]` (see the `DataType` finding below for the correct enum name).
- [WARNING] SIG_DEF_VS_CPP — PyRxCore/PyBrxCvDbLabel.h:217-218,245-246,249-250,261-262 (binding side) vs M:\Dev\ArxSdk\BRXSDK_PYRX_V27_1_05\inc\BrxSpecific\civil\BrxCvDbLabelStyle.h:100-101,141-142,146-147,163-164 (C++/SDK side)
  Evidence: All eight `*ExprIndex` getters/setters (`draggedStateLeaderArrowHeadSizeExprIndex`, `draggedStateBorderAndLeaderGapExprIndex`, `draggedStateTextHeightExprIndex`, `draggedStateMaximumTextWidthExprIndex`) use `Adesk::UInt32` in the wrapper declarations and bodies (e.g. PyRxCore/PyBrxCvDbLabel.cpp:865-872), while the SDK declares all eight with `Adesk::Int32`. Negative Python values (e.g. `-1` for "no expression") are rejected by the `UInt32` conversion instead of being forwarded to the SDK.
  Proposed fix: Change the eight wrapper signatures in PyRxCore/PyBrxCvDbLabel.h:217-218,245-246,249-250,261-262 (and their bodies in PyRxCore/PyBrxCvDbLabel.cpp) from `Adesk::UInt32` to `Adesk::Int32`, matching the SDK.
- [WARNING] MISSING_BINDING — PyRxCore/PyBrxCvDbLabel.cpp:545-633 (binding side) vs PyRxCore/PyBrxCvDbLabel.h:185 (C++/SDK side)
  Evidence: The wrapper class declares `component(const std::string& name) const` at PyRxCore/PyBrxCvDbLabel.h:185, implemented at PyRxCore/PyBrxCvDbLabel.cpp:689-696 forwarding to the SDK `component(const AcString& name) const` at M:\Dev\ArxSdk\BRXSDK_PYRX_V27_1_05\inc\BrxSpecific\civil\BrxCvDbLabelStyle.h:56, but the `class_<...>` chain at PyRxCore/PyBrxCvDbLabel.cpp:545-633 contains no `.def("component", ...)` and pyrx/PyBrxCv.pyi:1395-1505 exposes no `component(name)` method.
  Proposed fix: Add `.def("component", &PyBrxCvDbLabelStyle::component, DS.ARGS({ "name: str" }))` to the chain and a corresponding `def component(self, name: str, /) -> CvDbLabelStyleComponent: ...` to the `.pyi`.
- [WARNING] SIG_PYI_VS_DEF — PyRxCore/PyBrxCvDbLabel.cpp:578 (binding side) vs PyRxCore/PyBrxCvDbLabel.h:212 (C++/SDK side)
  Evidence: `setExpressionAt` is documented as `val: PyBrxCv.DataType` in both the `DS.ARGS` at PyRxCore/PyBrxCvDbLabel.cpp:578 and the `.pyi` at pyrx/PyBrxCv.pyi:1493-1495, but no `DataType` type exists in `pyrx/PyBrxCv.pyi` (the only occurrence is that line). The wrapper takes `BrxCvDataType` at PyRxCore/PyBrxCvDbLabel.h:212, which is bound as the enum `"CvDataType"` at PyRxCore/PyBrxCv.cpp:865 and declared at pyrx/PyBrxCv.pyi:514.
  Proposed fix: Change `PyBrxCv.DataType` to `PyBrxCv.CvDataType` in the `DS.ARGS` at PyRxCore/PyBrxCvDbLabel.cpp:578 and in pyrx/PyBrxCv.pyi:1494.
- [WARNING] SIG_DEF_VS_CPP — PyRxCore/PyBrxCvDbLabel.cpp:555-556 (binding side) vs PyRxCore/PyBrxCvDbLabel.h:189-190 (C++/SDK side)
  Evidence: The component-only overload `removeComponent_1(const PyBrxCvDbLabelStyleComponent&)` at PyRxCore/PyBrxCvDbLabel.h:189 is bound at PyRxCore/PyBrxCvDbLabel.cpp:555 with no `DS.ARGS`, while the index-only overload `removeComponent_2(Adesk::UInt32)` at PyRxCore/PyBrxCvDbLabel.h:190 carries `DS.ARGS({ "val: int|PyBrxCv.CvDbLabelStyleComponent" })` at PyRxCore/PyBrxCvDbLabel.cpp:556 — a union description that matches neither overload's single parameter type (the merged union in pyrx/PyBrxCv.pyi:1467 is correct for the pair, but the per-`.def` doc strings are not).
  Proposed fix: Give each `.def` its own `DS.ARGS`: `removeComponent_1` → `{ "val: PyBrxCv.CvDbLabelStyleComponent" }`, `removeComponent_2` → `{ "val: int" }`.
- [INFO] TEST_GAP — PyRxCore/PyBrxCvDbLabel.cpp:545 (binding side) vs AI/Data/classes_without_tests.json:830-833 (C++/SDK side)
  Evidence: `PyBrxCv.CvDbLabelStyle` is listed in `AI/Data/classes_without_tests.json:830-833` and has no entry in `AI/Data/tested_classes.json`; context only, not a defect by itself.
  Proposed fix: Add a CAD test exercising the constructors and representative accessors/setters bound at PyRxCore/PyBrxCvDbLabel.cpp:545-633, including `expressionAt` and the `*ExprIndex` setters.

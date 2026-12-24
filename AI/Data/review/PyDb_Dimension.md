---
module: PyDb
class: Dimension
verdict: FINDINGS
pyi: pyrx/PyDb.pyi:11968
binding: PyRxCore/PyDbDimension.cpp:23
---
## Findings
- [BLOCKER] WRAPPER_BODY — PyRxCore/PyDbDimension.cpp:736 vs M:\Dev\ArxSdk\ARX2027\inc\dbdim.h:334
  Evidence: `.def("suppressAngularTrailingZeros", &PyDbDimension::suppressAngularTrailingZeros, ...)` at PyRxCore/PyDbDimension.cpp:106 dispatches to the wrapper at PyRxCore/PyDbDimension.cpp:736-739, which calls `impObj()->suppressAngularLeadingZeros()` (the sibling getter, SDK M:\Dev\ArxSdk\ARX2027\inc\dbdim.h:331) instead of `suppressAngularTrailingZeros()` (SDK M:\Dev\ArxSdk\ARX2027\inc\dbdim.h:334); header declaration is PyRxCore/PyDbDimension.h:100.
  Proposed fix: Change the wrapper body to `return impObj()->suppressAngularTrailingZeros();`.
- [BLOCKER] WRAPPER_BODY — PyRxCore/PyDbDimension.cpp:977 vs M:\Dev\ArxSdk\ARX2027\inc\dbdim.h:108
  Evidence: `.def("className", &PyDbDimension::className, ...)` at PyRxCore/PyDbDimension.cpp:140 dispatches to the wrapper at PyRxCore/PyDbDimension.cpp:977-980, which returns `"AcDbRegion"` (an unrelated class) instead of the SDK class name for this wrapper, `AcDbDimension` (declared at M:\Dev\ArxSdk\ARX2027\inc\dbdim.h:108); every sibling dimension wrapper in the same file returns its own `AcDb*` name.
  Proposed fix: Change the return value to `"AcDbDimension"`.
- [BLOCKER] SIG_PYI_VS_DEF — pyrx/PyDb.pyi:12253 vs PyRxCore/PyDbDimension.cpp:588
  Evidence: pyi says `def isConstraintObject(self, /) -> tuple[bool, bool]` (2 elements), but the binding at PyRxCore/PyDbDimension.cpp:91 forwards to the wrapper at PyRxCore/PyDbDimension.cpp:588-598, which uses the two-out-parameter SDK overload (M:\Dev\ArxSdk\ARX2027\inc\dbdim.h:313-314) and returns `make_tuple(flag, hasExpression, isReferenceConstraint)` — a 3-element tuple.
  Proposed fix: Change the pyi return annotation to `tuple[bool, bool, bool]`.
- [BLOCKER] DEFAULT — pyrx/PyDb.pyi:12282 vs PyRxCore/PyDbDimension.cpp:380
  Evidence: pyi says `def recomputeDimBlock(self, force: bool = False, /)`, but the no-argument binding at PyRxCore/PyDbDimension.cpp:61 forwards to `recomputeDimBlock1()` at PyRxCore/PyDbDimension.cpp:380-383, which calls `impObj()->recomputeDimBlock()` with no argument — using the SDK default `forceUpdate = true` (M:\Dev\ArxSdk\ARX2027\inc\dbdim.h:210). Only an explicit argument reaches `recomputeDimBlock2(bool)` at PyRxCore/PyDbDimension.cpp:385-388, so a no-argument Python call forces an update, contrary to the pyi default `False`.
  Proposed fix: Remove the `force: bool=False` default from the pyi (represent the two overloads separately) or make the no-argument wrapper pass `false` explicitly; align the DS.ARGS default at PyRxCore/PyDbDimension.cpp:62 with the chosen behaviour.
- [WARNING] MISSING_BINDING — PyRxCore/PyDbDimension.h:99 vs PyRxCore/PyDbDimension.cpp:105
  Evidence: The header declares `setSuppressAngularLeadingZeros(bool)` at PyRxCore/PyDbDimension.h:99 and the wrapper body exists at PyRxCore/PyDbDimension.cpp:731-734 (SDK M:\Dev\ArxSdk\ARX2027\inc\dbdim.h:332), but the binding chain binds only the getter `suppressAngularLeadingZeros` (PyRxCore/PyDbDimension.cpp:105) and the trailing-zeros setter (PyRxCore/PyDbDimension.cpp:107); no `.def("setSuppressAngularLeadingZeros", ...)` exists and the pyi has no such method.
  Proposed fix: Add `.def("setSuppressAngularLeadingZeros", &PyDbDimension::setSuppressAngularLeadingZeros, DS.ARGS({ "val : bool" }, 3985))` next to the getter, then regenerate the pyi.
- [WARNING] MISSING_BINDING — PyRxCore/PyDbDimension.h:135 vs PyRxCore/PyDbDimension.cpp:158
  Evidence: The header declares `centerMarkType()` at PyRxCore/PyDbDimension.h:135 (guarded `#if !defined(_BRXTARGET270)`) and the wrapper body exists at PyRxCore/PyDbDimension.cpp:970-975 (SDK M:\Dev\ArxSdk\ARX2027\inc\dbdim.h:380), but the binding chain has no `.def("centerMarkType", ...)` and the pyi has no such method; only the `CenterMarkType` enum itself is registered at PyRxCore/PyDbDimension.cpp:158-165.
  Proposed fix: Add `.def("centerMarkType", &PyDbDimension::centerMarkType, ...)` under the same `#if !defined(_BRXTARGET270)` guard, then regenerate the pyi.
- [WARNING] SIG_DEF_VS_CPP — PyRxCore/PyDbDimension.cpp:27 vs pyrx/doc_utils/resources/docstrings.json:20095
  Evidence: The binding uses `DS.ARGS(3951)`, which resolves to `acdbdimension__resettextdefinedsize` at pyrx/doc_utils/resources/docstrings.json:19780-19782 (the docstring for `resetTextDefinedSize`, correctly used at PyRxCore/PyDbDimension.cpp:29), so the generated pyi docstring at pyrx/PyDb.pyi:12606-12609 says "Resets dimension text defined width..." for the getter. The getter's own entry is `acdbdimension__textdefinedsize` (id 4014) at pyrx/doc_utils/resources/docstrings.json:20095-20097.
  Proposed fix: Change the `textDefinedSize` binding to `DS.ARGS(4014)`, then regenerate the pyi.
- [WARNING] SIG_DEF_VS_CPP — PyRxCore/PyDbDimension.cpp:107 vs pyrx/doc_utils/resources/docstrings.json:19955
  Evidence: The `setSuppressAngularTrailingZeros` binding uses `DS.ARGS({ "val : bool" }, 4008)`, which resolves to `acdbdimension__suppressangulartrailingzeros` at pyrx/doc_utils/resources/docstrings.json:20065-20067 (the getter's docstring, correctly used at PyRxCore/PyDbDimension.cpp:106). The setter's own entry is `acdbdimension__setsuppressangulartrailingzeros` (id 3986) at pyrx/doc_utils/resources/docstrings.json:19955-19957.
  Proposed fix: Change the helpkey at PyRxCore/PyDbDimension.cpp:107 from 4008 to 3986, then regenerate the pyi.

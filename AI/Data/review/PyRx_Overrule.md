---
module: PyRx
class: Overrule
verdict: FINDINGS
pyi: pyrx/PyRx.pyi:79
binding: PyRxCore/PyRxOverrule.cpp:11
---
## Findings
- [WARNING] SIG_PYI_VS_DEF — PyRxCore/PyRxOverrule.cpp:15-16 (binding side) vs PyRxCore/PyDocString.cpp:18-22 (C++/SDK side)
  Evidence: pyi declares both as `@staticmethod` with no `self` — `isOverruling() -> bool` at pyrx/PyRx.pyi:106-107 and `setIsOverruling(flag: bool, /) -> None` at pyrx/PyRx.pyi:110-111 — and the wrappers are `static` at PyRxCore/PyRxOverrule.h:18-19, but the `.def` chain uses `DS.ARGS({"flag: bool"})` / `DS.ARGS()` at PyRxCore/PyRxOverrule.cpp:15-16 before `.staticmethod(...)`. `DS.ARGS` prefixes the doc-string signature with `self` (PyRxCore/PyDocString.cpp:18-22), unlike the `DS.SARGS(...)` used for the other statics in this chain at PyRxCore/PyRxOverrule.cpp:12-14,17-19, so the generated doc signature shows a spurious `self` parameter.
  Proposed fix: Change PyRxCore/PyRxOverrule.cpp:15-16 to `DS.SARGS({ "flag: bool" })` and `DS.SARGS()`, matching the other static bindings; the `.pyi` signatures are already correct.
- [INFO] TEST_GAP — PyRxCore/PyRxOverrule.cpp:11 (binding side) vs AI/Data/classes_without_tests.json:2278-2281 (C++/SDK side)
  Evidence: `Overrule` is listed in `AI/Data/classes_without_tests.json:2278-2281` and has no entry in `tested_classes.json`; context only, not a defect by itself. The binding itself matches across layers: `no_init` at PyRxCore/PyRxOverrule.cpp:11 matches the non-instantiable `__init__` at pyrx/PyRx.pyi:80-84; `addOverrule`/`addOverruleLast`/`removeOverrule`/`setIsOverruling`/`isOverruling`/`hasOverrule` at PyRxCore/PyRxOverrule.cpp:12-17 forward in order to `AcRxOverrule::addOverrule`/`removeOverrule`/`setIsOverruling`/`isOverruling`/`hasOverrule` at M:\Dev\ArxSdk\ARX2022\inc\rxoverrule.h:95,109,121,130,148 (with `PyThrowBadEs` on the `ErrorStatus` returns); `className`/`desc` at PyRxCore/PyRxOverrule.cpp:18-19 match the `ACRX_DECLARE_MEMBERS` macro at M:\Dev\ArxSdk\ARX2022\inc\rxboiler.h:80,86 via the wrapper bodies at PyRxCore/PyRxOverrule.cpp:58-66.
  Proposed fix: Add a CAD test exercising `addOverrule`/`addOverruleLast`, `removeOverrule`, `setIsOverruling`/`isOverruling`, `hasOverrule`, `className()` and `desc()` through a concrete overrule subclass, since `Overrule` itself is abstract (`no_init`).

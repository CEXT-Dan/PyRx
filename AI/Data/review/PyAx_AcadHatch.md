---
module: PyAx
class: AcadHatch
verdict: FINDINGS
pyi: pyrx/PyAx.pyi:3822
binding: PyRxCore/PyAcadEntity.cpp:4798
---
## Findings
- [WARNING] SIG_PYI_VS_DEF — pyrx/PyAx.pyi:3865 vs PyRxCore/PyAcadEntity.h:1239
  Evidence: pyi says `setGradientCentered(self, centered: float, /) -> None` and the binding doc string at PyRxCore/PyAcadEntity.cpp:4833 says `DS.ARGS({ "centered:float" })`, but the C++ wrapper takes `bool` (`PyAcadEntity.h:1239`, `PyAcadEntity.cpp:5036-5039` calling `SetGradientCentered(bool)` at PyRxCore/PyAcadEntityImpl.cpp:5092-5094), matching the SDK `put_GradientCentered(VARIANT_BOOL)` at M:\Dev\ArxSdk\ARX2027\inc-x64\acadi.h:33709-33710. The `.def` target itself is correct; only the hand-entered `DS.ARGS` (and the generated `.pyi`) misstate the type.
  Proposed fix: change `DS.ARGS({ "centered:float" })` to `DS.ARGS({ "centered:bool" })` at PyRxCore/PyAcadEntity.cpp:4833 and regenerate `pyrx/PyAx.pyi`.

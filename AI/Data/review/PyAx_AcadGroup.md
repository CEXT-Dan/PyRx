---
module: PyAx
class: AcadGroup
verdict: FINDINGS
pyi: pyrx/PyAx.pyi:3772
binding: PyRxCore/PyAcadApplication.cpp:18
---
## Findings
- [BLOCKER] SIG_DEF_VS_CPP — PyRxCore/PyAcadApplication.cpp:35 vs PyRxCore/PyAcadApplication.cpp:141
  Evidence: pyi says `setMaterial(self, /) -> None` with no argument at pyrx/PyAx.pyi:3797 and the `.def` binds `DS.ARGS()` with no argument at PyRxCore/PyAcadApplication.cpp:35, but the wrapper takes `const std::string& val` at PyRxCore/PyAcadApplication.cpp:141 (declared at PyRxCore/PyAcadApplication.h:76), forwards it to `PyIAcadGroupImpl::SetMaterial(const CString&)` at PyRxCore/PyAcadDbObjectImpl.cpp:878-882, which calls the SDK `put_Material(BSTR)` at M:\Dev\ArxSdk\ARX2028\inc-x64\acadi.h:15143-15144. Calling `setMaterial()` as the stub/docstring advertise therefore fails at runtime for lack of the required string argument.
  Proposed fix: Change the binding to `DS.ARGS({ "material_name: str" })` (as in `AcadLayer`, PyRxCore/PyAcadApplication.cpp:1115) and regenerate the `.pyi` as `def setMaterial(self, material_name: str, /) -> None`.
- [WARNING] SIG_DEF_VS_CPP — PyRxCore/PyAcadApplication.cpp:29 vs PyRxCore/PyAcadApplication.h:70
  Evidence: pyi says `setLineWeight(self, line_weight: int, /)` at pyrx/PyAx.pyi:3794 and the `.def` binds `DS.ARGS({ "line_weight: int" })` at PyRxCore/PyAcadApplication.cpp:29, but the wrapper takes `PyAcLineWeight` at PyRxCore/PyAcadApplication.h:70 / PyRxCore/PyAcadApplication.cpp:105 and the impl forwards it cast to the SDK `ACAD_LWEIGHT` parameter of `put_LineWeight` at M:\Dev\ArxSdk\ARX2028\inc-x64\acadi.h:15126-15127. `PyAcLineWeight` is the exported `AcLineWeight` enum at PyRxCore/PyAcAx.cpp:370, and the sibling `AcadLayer.setLineWeight` is correctly typed `PyAx.AcLineWeight` at pyrx/PyAx.pyi:3989.
  Proposed fix: Change the `DS.ARGS` entry and the regenerated `.pyi` type from `int` to `PyAx.AcLineWeight`.
- [BLOCKER] WRAPPER_BODY — PyRxCore/PyAcadDbObjectImpl.cpp:843,886 vs M:\Dev\ArxSdk\ARX2028\inc-x64\acadi.h:15126,15146
  Evidence: `PyIAcadGroupImpl::SetLineWeight` calls `impObj()->put_Lineweight(...)` (lowercase `w`) at PyRxCore/PyAcadDbObjectImpl.cpp:843 and `SetColor` calls `impObj()->put_color(...)` (lowercase `c`) at PyRxCore/PyAcadDbObjectImpl.cpp:886, reached via `PyRxCore/PyAcadApplication.cpp:105-107` and `:146-149`. The ARX SDK declares `IAcadGroup::put_LineWeight` and `put_Color` (capital `W`/`C`) at M:\Dev\ArxSdk\ARX2028\inc-x64\acadi.h:15126,15146; only the BRX SDK uses the lowercase spellings (`put_Lineweight`, `put_color`) at M:\Dev\ArxSdk\BRXSDK_PYRX_V27_1_05\inc64\ax_bricscaddb.h:54496,54523. A single spelling therefore cannot match both SDK families.
  Proposed fix: Guard both calls with `#if defined(_BRXTARGET)` (lowercase spellings) `#else` (`put_LineWeight` / `put_Color`) `#endif` in `PyIAcadGroupImpl::SetLineWeight` and `::SetColor`.

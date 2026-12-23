---
module: PyAx
class: AcadMText
verdict: FINDINGS
pyi: pyrx/PyAx.pyi:4388
binding: PyRxCore/PyAcadEntity.cpp:2770
---
## Findings
- [BLOCKER] SIG_DEF_VS_CPP — PyRxCore/PyAcadEntity.cpp:2793 vs PyRxCore/PyAcadEntity.h:739
  Evidence: .def binds `&PyAcadMText::setLineSpacingStyle` with `DS.ARGS({ "spacing_style : str" })` and the .pyi says `setLineSpacingStyle(self, spacing_style: str, /)` at pyrx/PyAx.pyi:4417, but C++ takes `PyAcLineSpacingStyle` (PyRxCore/PyAcadEntity.h:739, PyRxCore/PyAcadEntityImpl.cpp:2919-2921 casts it to `AcLineSpacingStyle` for `put_LineSpacingStyle`), matching the SDK `put_LineSpacingStyle(AcLineSpacingStyle)` (M:\Dev\ArxSdk\ARX2005\inc\acadi.h:37649). The getter counterpart is correctly enum-typed (pyrx/PyAx.pyi:4407, PyRxCore/PyAcadEntity.h:738). A `str` argument will not convert to the Boost.Python enum at runtime.
  Proposed fix: change the DS.ARGS type to `"spacing_style : PyAx.AcLineSpacingStyle"` and regenerate the .pyi parameter to `PyAx.AcLineSpacingStyle`.
- [WARNING] WRAPPER_BODY — PyRxCore/PyAcadEntityImpl.cpp:2914 vs PyRxCore/PyAcAxCommon.h:503
  Evidence: `PyIAcadMTextImpl::GetLineSpacingStyle` initialises its result with `(AcLineSpacingStyle)PyAcAttachmentPoint::pyacAttachmentPointTopLeft` — the wrong enum (copy-pasted from `GetAttachmentPoint`, PyRxCore/PyAcadEntityImpl.cpp:2810). `PyAcLineSpacingStyle` is defined at PyRxCore/PyAcAxCommon.h:503-506 (`pyacLineSpacingStyleAtLeast = 1`, `pyacLineSpacingStyleExactly = 2`), and the sibling `PyIAcadMLeaderImpl::GetTextLineSpacingStyle` correctly uses `PyAcLineSpacingStyle::pyacLineSpacingStyleAtLeast` (PyRxCore/PyAcadEntityImpl.cpp:6149). Harmless only because the initialiser is numerically coincidentally 1 and is overwritten by `get_LineSpacingStyle` at PyRxCore/PyAcadEntityImpl.cpp:2915, which throws via `PyThrowBadHr` on failure.
  Proposed fix: initialise with `(AcLineSpacingStyle)PyAcLineSpacingStyle::pyacLineSpacingStyleAtLeast`.

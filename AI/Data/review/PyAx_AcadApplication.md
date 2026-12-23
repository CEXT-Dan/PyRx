---
module: PyAx
class: AcadApplication
verdict: FINDINGS
pyi: pyrx/PyAx.pyi:1728
binding: PyRxCore/PyAcadApplication.cpp:1027
---
## Findings
- [BLOCKER] WRAPPER_BODY — PyRxCore/PyAcadApplication.cpp:1042 (binding side) vs PyRxCore/PyAcadApplicationImpl.cpp:1932-1935 (C++/SDK side)
  Evidence: pyi says `zoomPrevious(self, /) -> None` at pyrx/PyAx.pyi:1773 and the `.def` at PyRxCore/PyAcadApplication.cpp:1042 binds `PyAcadApplication::zoomPrevious`, whose body at PyRxCore/PyAcadApplication.cpp:1153-1156 correctly forwards to `impObj()->ZoomPrevious()`. However `PyAcadApplicationImpl::ZoomPrevious` at PyRxCore/PyAcadApplicationImpl.cpp:1932-1935 calls `impObj()->ZoomPickWindow()` — a copy-paste of `ZoomPickWindow` at PyRxCore/PyAcadApplicationImpl.cpp:1927-1930 — instead of `ZoomPrevious`. The SDK declares them as distinct methods: `ZoomPickWindow` at M:\Dev\ArxSdk\ARX2024\inc-x64\acadi.h:104001 and `ZoomPrevious` at M:\Dev\ArxSdk\ARX2024\inc-x64\acadi.h:104006. Calling `zoomPrevious()` therefore prompts for a pick window instead of restoring the previous view.
  Proposed fix: Change PyRxCore/PyAcadApplicationImpl.cpp:1934 to `PyThrowBadHr(impObj()->ZoomPrevious());`.

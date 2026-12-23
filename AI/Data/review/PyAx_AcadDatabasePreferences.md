---
module: PyAx
class: AcadDatabasePreferences
verdict: FINDINGS
pyi: pyrx/PyAx.pyi:2323
binding: PyRxCore/PyAcadObject.cpp:916
---
## Findings
- [BLOCKER] WRAPPER_BODY — PyRxCore/PyAcadObject.cpp:953 (binding side) vs PyRxCore/PyAcadObjectImpl.cpp:1534 (C++/SDK side)
  Evidence: pyi says `setLineWeightDisplay(self, val: bool, /) -> None` at pyrx/PyAx.pyi:2363 and the `.def` binds `DS.ARGS({ "val:bool" })` at PyRxCore/PyAcadObject.cpp:953; the wrapper forwards the bool unchanged at PyRxCore/PyAcadObject.cpp:1144-1147 and the impl declares `void SetLineWeightDisplay(bool val) const` at PyRxCore/PyAcadObjectImpl.h:242, but the impl body passes `(AcLineWeight)val` to `put_LineWeightDisplay` at PyRxCore/PyAcadObjectImpl.cpp:1534. The SDK accessor takes `VARIANT_BOOL` (M:\Dev\ArxSdk\ARX2024\inc-x64\acadi.h:101008-101009; likewise M:\Dev\ArxSdk\GRXSDK24\inc-x64\gcdb.h:80876-80877), and every other bool setter in this impl converts with `val ? VARIANT_TRUE : VARIANT_FALSE` (e.g. PyRxCore/PyAcadObjectImpl.cpp:1508-1511). The cast is copied from the adjacent `SetLineweight` at PyRxCore/PyAcadObjectImpl.cpp:1520-1523, where an `AcLineWeight` argument is correct; here it yields 0/1 instead of `VARIANT_FALSE`/`VARIANT_TRUE` (-1).
  Proposed fix: Change PyRxCore/PyAcadObjectImpl.cpp:1534 to `impObj()->put_LineWeightDisplay(val ? VARIANT_TRUE : VARIANT_FALSE)`, matching the sibling bool setters.

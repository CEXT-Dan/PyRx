---
module: PyAx
class: AcadHyperlinks
verdict: FINDINGS
pyi: pyrx/PyAx.pyi:3897
binding: PyRxCore/PyAcadObject.cpp:251
---
## Findings
- [INFO] TEST_GAP — PyRxCore/PyAcadObject.cpp:251 (binding side) vs AI/Data/classes_without_tests.json:150-153 (C++/SDK side)
  Evidence: `PyAx.AcadHyperlinks` is listed in AI/Data/classes_without_tests.json:150-153 and has no entry in AI/Data/tested_classes.json; context only, not a defect by itself. The bindings at PyRxCore/PyAcadObject.cpp:251-257 match pyrx/PyAx.pyi:3897-3909, PyRxCore/PyAcadObject.h:116-124, and the wrapper bodies at PyRxCore/PyAcadObject.cpp:265-285 against the impl at PyRxCore/PyAcadObjectImpl.cpp:649-671 and `IAcadHyperlinks` at M:\Dev\ArxSdk\ARX2004\inc\axdb.h:15231-15248: `item`/`__getitem__` (long index -> `Item`), `count` (-> `get_Count`), `add` (name, description, namedLocation in order -> `Add`), and static `className`.
  Proposed fix: Add a CAD test exercising `count`, `item`/`__getitem__`, `add`, and `className` for `AcadHyperlinks`.

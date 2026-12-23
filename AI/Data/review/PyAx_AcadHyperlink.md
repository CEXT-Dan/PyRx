---
module: PyAx
class: AcadHyperlink
verdict: FINDINGS
pyi: pyrx/PyAx.pyi:3880
binding: PyRxCore/PyAcadObject.cpp:181
---
## Findings
- [INFO] TEST_GAP — PyRxCore/PyAcadObject.cpp:181 (binding side) vs AI/Data/classes_without_tests.json:146-149 (test inventory side)
  Evidence: `PyAx.AcadHyperlink` is listed in `AI/Data/classes_without_tests.json:146-149` and has no entry in `AI/Data/tested_classes.json`; context only, not a defect by itself. The binding itself matches across layers: the `class_<PyAcadHyperlink>("AcadHyperlink", boost::python::no_init)` chain at `PyRxCore/PyAcadObject.cpp:181-190` binds `url`, `setURL(url_val:str)`, `urlDescription`, `setURLDescription(description:str)`, `clear`, `urlNamedLocation`, `setURLNamedLocation(named_location:str)`, and static `className` with the same names, arity, and argument names as `pyrx/PyAx.pyi:3880-3895` and the declarations at `PyRxCore/PyAcadObject.h:97-105`; the wrapper bodies at `PyRxCore/PyAcadObject.cpp:198-236` forward each method to the matching `PyIAcadHyperlinkImpl` getter/setter/`Delete()`, whose bodies at `PyRxCore/PyAcadObjectImpl.cpp:590-632` call the corresponding `get_URL`/`put_URL`, `get_URLDescription`/`put_URLDescription`, `get_URLNamedLocation`/`put_URLNamedLocation`, and `Delete()` on the SDK `IAcadHyperlink` at `M:\Dev\ArxSdk\ARX2027\inc-x64\acadi.h:10054-10075` (no swapped arguments or wrong receiver/member). `__reduce__` at `pyrx/PyAx.pyi:3886` is a generated stub entry, not a separate `.def`.
  Proposed fix: Add a CAD test exercising `url`/`setURL`, `urlDescription`/`setURLDescription`, `urlNamedLocation`/`setURLNamedLocation`, `clear`, and static `className()` via an `AcadHyperlinks` collection.

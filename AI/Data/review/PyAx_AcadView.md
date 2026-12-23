---
module: PyAx
class: AcadView
verdict: FINDINGS
pyi: pyrx/PyAx.pyi:6525
binding: PyRxCore/PyAcadDbObject.cpp:710
---
## Findings
- [BLOCKER] SIG_DEF_VS_CPP — PyRxCore/PyAcadDbObject.cpp:730 and pyrx/PyAx.pyi:6547 (binding side) vs PyRxCore/PyAcadDbObject.h:248 and PyRxCore/PyAcadDbObject.cpp:836-839 (C++/SDK side)
  Evidence: pyi says `setHasVpAssociation(self, association_state: str, /) -> None` and the `.def` at PyRxCore/PyAcadDbObject.cpp:730 documents it as `DS.ARGS({ "association_state:str" })`, but the bound C++ function is `void setHasVpAssociation(bool val) const` (PyRxCore/PyAcadDbObject.h:248, PyRxCore/PyAcadDbObject.cpp:836-839), which forwards `bool` through `PyIAcadViewImpl::SetHasVpAssociation(bool)` at PyRxCore/PyAcadDbObjectImpl.cpp:749-751 to SDK `put_HasVpAssociation(VARIANT_BOOL)` at M:\Dev\ArxSdk\ARX2009\inc-x64\axdb.h:17153-17154. The runtime `.def` binds the `bool` C++ function, so only the `DS.ARGS` doc string and the `.pyi` misstate the parameter type; the getter `hasVpAssociation` correctly returns `bool` at pyrx/PyAx.pyi:6539 / PyRxCore/PyAcadDbObject.cpp:729.
  Proposed fix: Change the `DS.ARGS` at PyRxCore/PyAcadDbObject.cpp:730 to `"association_state: bool"` and regenerate/fix `pyrx/PyAx.pyi:6547` to `association_state: bool`; do not change the C++ signature.
- [INFO] TEST_GAP — PyRxCore/PyAcadDbObject.cpp:710 (binding side) vs AI/Data/classes_without_tests.json:378-381 (test inventory side)
  Evidence: `PyAx.AcadView` is listed in `AI/Data/classes_without_tests.json:378-381` and has no entry in `AI/Data/tested_classes.json`; context only, not a defect by itself. The binding otherwise matches across layers: `no_init` at PyRxCore/PyAcadDbObject.cpp:710 matches the non-instantiable `__init__` docstring at pyrx/PyAx.pyi:6526-6530, `__reduce__` at pyrx/PyAx.pyi:6531 is generated stub boilerplate not shadowed by this class's own chain, and all other bound methods at PyRxCore/PyAcadDbObject.cpp:711-729,731-732 match pyrx/PyAx.pyi:6534-6555 and PyRxCore/PyAcadDbObject.h:229-251, with wrapper bodies at PyRxCore/PyAcadDbObject.cpp:741-849 forwarding 1:1 to the namesake `Get*`/`Set*` methods at PyRxCore/PyAcadDbObjectImpl.cpp:617-752, in turn calling the matching `get_*`/`put_*` members of SDK `IAcadView` at M:\Dev\ArxSdk\ARX2009\inc-x64\axdb.h:17096-17154. There are no overload, property, default, or copy-paste/receiver errors in this class's own chain.
  Proposed fix: Add a CAD test exercising the `AcadView` getters/setters (especially `setHasVpAssociation(bool)`), `cast`, and `className` on a view obtained via `AcadViews.add()`/`AcadDocument` views.

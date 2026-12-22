---
module: PyAp
class: LayerGroup
verdict: FINDINGS
pyi: pyrx/PyAp.pyi:872
binding: PyRxCore/PyLayerFilter.cpp:188
---
## Findings
- [INFO] TEST_GAP — PyRxCore/PyLayerFilter.cpp:188 (binding side) vs AI/Data/classes_without_tests.json:34-37 (C++/SDK side)
  Evidence: `LayerGroup` is listed in `AI/Data/classes_without_tests.json:34-37` and has no entry in `AI/Data/tested_classes.json`; context only, not a defect by itself. The binding itself matches across layers: the `class_<...>` chain at PyRxCore/PyLayerFilter.cpp:188-195 matches pyrx/PyAp.pyi:872-889 (`__init__`, `addLayerId`, `removeLayerId`, `layerIds`, static `desc`, static `className`; `__reduce__` at pyrx/PyAp.pyi:874 is the generated stub entry, not a separate `.def`), and each wrapper calls the correct SDK member — `addLayerId`/`removeLayerId` forward `id.m_id` and throw on error status at PyRxCore/PyLayerFilter.cpp:208-216 for `AcLyLayerGroup::addLayerId`/`removeLayerId` at M:\Dev\ArxSdk\BRXSDK_PYRX_V27_1_05\inc\AcLy\AcLyLayerGroup.h:17-18, `layerIds` converts the returned array at PyRxCore/PyLayerFilter.cpp:218-221 for `AcLyLayerGroup::layerIds` at M:\Dev\ArxSdk\BRXSDK_PYRX_V27_1_05\inc\AcLy\AcLyLayerGroup.h:19, and `desc`/`className` use `AcLyLayerGroup` at PyRxCore/PyLayerFilter.cpp:223-231 against the declarations at PyRxCore/PyLayerFilter.h:55-59. The no-argument `init<>` at PyRxCore/PyLayerFilter.cpp:189 matches the no-argument constructor at M:\Dev\ArxSdk\BRXSDK_PYRX_V27_1_05\inc\AcLy\AcLyLayerGroup.h:15 via PyRxCore/PyLayerFilter.cpp:198-201. There are no missing or extra bindings, overload, property, default, or `DS.ARGS` mismatches in this class's own chain.
  Proposed fix: Add a CAD test exercising construction, `addLayerId`/`removeLayerId`, and `layerIds` on a `LayerGroup`.

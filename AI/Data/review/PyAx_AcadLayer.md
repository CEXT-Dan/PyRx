---
module: PyAx
class: AcadLayer
verdict: FINDINGS
pyi: pyrx/PyAx.pyi:3963
binding: PyRxCore/PyAcadDbObject.cpp:1088
---
## Findings
- [INFO] TEST_GAP — PyRxCore/PyAcadDbObject.cpp:1088 (binding side) vs AI/Data/classes_without_tests.json:159-161 (test inventory side)
  Evidence: `PyAx.AcadLayer` is listed in `AI/Data/classes_without_tests.json:159-161` and has no entry in `AI/Data/tested_classes.json`; context only, not a defect by itself. The binding itself matches across layers: `no_init` at PyRxCore/PyAcadDbObject.cpp:1088 matches the non-instantiable `__init__` docstring at pyrx/PyAx.pyi:3964-3968, and `__reduce__` at pyrx/PyAx.pyi:3969 is generated stub boilerplate (also present on the base `AcadObject` at pyrx/PyAx.pyi:4515), not shadowed by this class's own chain. All 28 bound methods match: the 14 property getters/setters at PyRxCore/PyAcadDbObject.cpp:1089-1115 vs pyrx/PyAx.pyi:3974-3999 (including getter-only `used` at PyRxCore/PyAcadDbObject.cpp:1113 / pyrx/PyAx.pyi:3999, matching the SDK's get-only `get_Used` at M:\Dev\ArxSdk\ARX2027\inc-x64\acadi.h:11903-11904) and static `cast`/`className` at PyRxCore/PyAcadDbObject.cpp:1116-1117 vs pyrx/PyAx.pyi:3970-3973. Declarations in PyRxCore/PyAcadDbObject.h:334-363 match the wrapper bodies at PyRxCore/PyAcadDbObject.cpp:1126-1269, which forward 1:1 to the namesake `Get*`/`Set*` methods at PyRxCore/PyAcadDbObjectImpl.cpp:1051-1217, in turn calling the matching `get_*`/`put_*` members of SDK `IAcadLayer` at M:\Dev\ArxSdk\ARX2027\inc-x64\acadi.h:11831-11910. Setter `DS.ARGS` names at PyRxCore/PyAcadDbObject.cpp:1090-1115 match the pyi parameter names.
  Proposed fix: Add a CAD test exercising `AcadLayer` properties (`color`/`setColor`, `trueColor`/`setTrueColor`, `freeze`/`setFreeze`, `layerOn`/`setLayerOn`, `linetype`/`setLinetype`, `lock`/`setLock`, `name`/`setName`, `plottable`/`setPlottable`, `viewportDefault`/`setViewportDefault`, `plotStyleName`/`setPlotStyleName`, `lineweight`/`setLineWeight`, `description`/`setDescription`, `used`, `material`/`setMaterial`) via a layer obtained from `AcadLayers`.

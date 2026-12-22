---
module: PyBrxBim
class: BimPolicies
verdict: FINDINGS
pyi: pyrx/PyBrxBim.pyi:591
binding: PyRxCore/PyBrxBimObject.cpp:22
---
## Findings
- [INFO] TEST_GAP — PyRxCore/PyBrxBimObject.cpp:22 (binding side) vs AI/Data/classes_without_tests.json:626-629 (C++/SDK side)
  Evidence: `BimPolicies` is listed in `AI/Data/classes_without_tests.json:626-629` and has no entry in `AI/Data/tested_classes.json`; context only, not a defect by itself. The binding itself matches across layers: `class_<BrxBimPolicies>("BimPolicies", boost::python::no_init)` at PyRxCore/PyBrxBimObject.cpp:22 matches the non-instantiable `__init__` at pyrx/PyBrxBim.pyi:592-596, and `__reduce__` at pyrx/PyBrxBim.pyi:597 is the generated stub entry, not a separate `.def`. The three static `.def`s at PyRxCore/PyBrxBimObject.cpp:23-25 (`getPolicy`, `setPolicy`, `className`) match pyrx/PyBrxBim.pyi:599-603 and the declarations at PyRxCore/PyBrxBimObject.h:15-21 (the index entry lists `header: null`, but the declaration is in the included `PyRxBimObject.h`), with `DS.SARGS` names `option` / `option, enable` matching pyrx/PyBrxBim.pyi:601-603. The wrapper bodies at PyRxCore/PyBrxBimObject.cpp:29-50 forward argument order, types, and return values unchanged to the SDK statics at M:\Dev\ArxSdk\BRXSDK_PYRX_V27_1_05\inc\BrxSpecific\bim\BuildingElements.h:157-160 (`setPolicy(EPolicyOptions, bool)`, `getPolicy(EPolicyOptions) -> bool`); the `EPolicyOptions` enum at M:\Dev\ArxSdk\BRXSDK_PYRX_V27_1_05\inc\BrxSpecific\bim\BuildingElements.h:147-154 matches the `BimPolicyOptions` enum binding at PyRxCore/PyBrxBim.cpp:84-88 and pyrx/PyBrxBim.pyi:605-607. The `_BRXTARGET240` `PyNotimplementedByHost` guards at PyRxCore/PyBrxBimObject.cpp:31-32 and :40-41 apply symmetrically to both methods. `className` returns `"BrxBimPolicies"` at PyRxCore/PyBrxBimObject.cpp:47-50. There are no properties, defaults, overloads, or `DS.ARGS`/`arg()` mismatches in this class's own chain, and no wrapper-declared method is left unbound.
  Proposed fix: Add a CAD test exercising `BimPolicies.getPolicy`/`setPolicy` (round-trip for `eInstantSave`) and `className()`.

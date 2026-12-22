---
module: PyAp
class: ResourceOverride
verdict: FINDINGS
pyi: pyrx/PyAp.pyi:1253
binding: PyRxCore/PyApApplication.cpp:681
---
## Findings
- [BLOCKER] WRAPPER_BODY — PyRxCore/PyApApplication.cpp:683 (binding side) vs PyRxCore/PyApApplication.cpp:214-217 (C++/SDK side)
  Evidence: The `ResourceOverride` chain binds `className` to `&PyApApplication::className` at PyRxCore/PyApApplication.cpp:683, which returns `"AcApApplication"` at PyRxCore/PyApApplication.cpp:214-217. The class's own `PyApResourceOverride::className()` declared at PyRxCore/PyApApplication.h:67 and defined at PyRxCore/PyApApplication.cpp:687-690, returning `"CAcModuleResourceOverride"`, is never bound, so `ResourceOverride.className()` (pyrx/PyAp.pyi:1271-1272) returns the wrong class name.
  Proposed fix: Bind `&PyApResourceOverride::className` instead of `&PyApApplication::className` at PyRxCore/PyApApplication.cpp:683.
- [WARNING] MISSING_BINDING — PyRxCore/PyApApplication.cpp:682 (binding side) vs M:\Dev\ArxSdk\ARX2026\inc\AcExtensionModule.h:180-181 (C++/SDK side)
  Evidence: Only the no-argument constructor is bound (`init<>` at PyRxCore/PyApApplication.cpp:682, matching `def __init__(self, /)` at pyrx/PyAp.pyi:1254 and the default-only `PyApResourceOverride() = default` at PyRxCore/PyApApplication.h:65, whose member initializer uses the default `CAcModuleResourceOverride()` at PyRxCore/PyApApplication.h:69). The SDK also provides `CAcModuleResourceOverride(HINSTANCE hInst)` at M:\Dev\ArxSdk\ARX2026\inc\AcExtensionModule.h:180-181 (same in ARX2013 at M:\Dev\ArxSdk\ARX2013\inc\AcExtensionModule.h:169-170), and the pyi docstring at pyrx/PyAp.pyi:1256-1268 describes passing NULL/0 or a non-NULL handle; no `HINSTANCE` overload exists in the binding, wrapper class, or pyi.
  Proposed fix: Add a `PyApResourceOverride(HINSTANCE)` wrapper constructor initializing `myResources` with that handle, bind it with `init<HINSTANCE>` alongside `init<>` at PyRxCore/PyApApplication.cpp:682, and add the corresponding `@overload` to pyrx/PyAp.pyi.
- [INFO] TEST_GAP — PyRxCore/PyApApplication.cpp:681 (binding side) vs AI/Data/classes_without_tests.json:50-53 (C++/SDK side)
  Evidence: `PyAp.ResourceOverride` is listed in `classes_without_tests.json` at AI/Data/classes_without_tests.json:50-53 and has no entry in `AI/Data/tested_classes.json`; context only, not a defect by itself. This leaves the wrong-`className` binding above undetected by the CAD suite.
  Proposed fix: Add a CAD test exercising `ResourceOverride()`, `ResourceOverride.className()`, and (once added) the `HINSTANCE` constructor.

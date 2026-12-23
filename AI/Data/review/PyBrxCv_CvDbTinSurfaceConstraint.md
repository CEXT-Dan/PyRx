---
module: PyBrxCv
class: CvDbTinSurfaceConstraint
verdict: FINDINGS
pyi: pyrx/PyBrxCv.pyi:2716
binding: PyRxCore/PyBrxCvDbTinSurface.cpp:19
---
## Findings
- [WARNING] OVERLOAD — PyRxCore/PyBrxCvDbTinSurface.cpp:20 (binding side) vs pyrx/PyBrxCv.pyi:2717 (pyi side)
  Evidence: `.def(init<>())` at PyRxCore/PyBrxCvDbTinSurface.cpp:20 binds a zero-argument constructor whose body at PyRxCore/PyBrxCvDbTinSurface.cpp:35-38 creates `new BrxCvDbTinSurfaceConstraint()`, matching the SDK default constructor at M:\Dev\ArxSdk\BRXSDK_PYRX_V24_2_03\inc\BrxSpecific\civil\BrxCvDbTinSurface.h:35, but the `.pyi` declares only the single `__init__(self, type: PyBrxCv.TinConstraintType, /) -> None` at pyrx/PyBrxCv.pyi:2717 for the typed `init<BrxCvDbTinSurfaceConstraint::ETinConstraintType>` at PyRxCore/PyBrxCvDbTinSurface.cpp:21 (SDK at M:\Dev\ArxSdk\BRXSDK_PYRX_V24_2_03\inc\BrxSpecific\civil\BrxCvDbTinSurface.h:36), with no `@overload` for `__init__()`.
  Proposed fix: Add a `@overload def __init__(self, /) -> None: ...` alongside pyrx/PyBrxCv.pyi:2717, or remove `init<>()` at PyRxCore/PyBrxCvDbTinSurface.cpp:20 if the default constructor is not intended to be exposed.
- [INFO] TEST_GAP — PyRxCore/PyBrxCvDbTinSurface.cpp:19 (binding side) vs AI/Data/classes_without_tests.json:942-945 (C++/SDK side)
  Evidence: `PyBrxCv.CvDbTinSurfaceConstraint` is listed in AI/Data/classes_without_tests.json:942-945 and has no entry in AI/Data/tested_classes.json; context only, not a defect by itself. Apart from the finding above, the `class_<PyBrxCvDbTinSurfaceConstraint>` chain at PyRxCore/PyBrxCvDbTinSurface.cpp:19-32 matches the `.pyi` slice at pyrx/PyBrxCv.pyi:2716-2729 (the `__reduce__` at pyrx/PyBrxCv.pyi:2718 is a generated stub, not a separate `.def`), the declarations at PyRxCore/PyBrxCvDbTinSurface.h:58-77, and the wrapper bodies at PyRxCore/PyBrxCvDbTinSurface.cpp:35-103, each forwarding to the same-named `BrxCvDbTinSurfaceConstraint` member at M:\Dev\ArxSdk\BRXSDK_PYRX_V24_2_03\inc\BrxSpecific\civil\BrxCvDbTinSurface.h:42-56 in the correct order (including `setData` overloads at :44-45 via `setData1`/`setData2` at PyRxCore/PyBrxCvDbTinSurface.cpp:60-68, using `PyListToPoint3dArray` and `id.m_id`); the copy/pointer constructors at PyRxCore/PyBrxCvDbTinSurface.h:63-64 / PyRxCore/PyBrxCvDbTinSurface.cpp:45-53 are internal only.
  Proposed fix: Add a CAD test exercising `CvDbTinSurfaceConstraint()` and `CvDbTinSurfaceConstraint(type)`, `constraintType`, both `setData` overloads / `data` / `id`, `setMidOrdinateDistance` / `midOrdinateDistance`, `setIsDbResident` / `isDbResident`, and the static `className`.

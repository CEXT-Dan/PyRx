---
module: PyBrxCv
class: CvDbTinSurfaceDefinitionAddPointGroups
verdict: FINDINGS
pyi: pyrx/PyBrxCv.pyi:2926
binding: PyRxCore/PyBrxCvDbTinSurfaceDef.cpp:1785
---
## Findings
- [WARNING] OVERLOAD — PyRxCore/PyBrxCvDbTinSurfaceDef.cpp:1787 (binding side) vs pyrx/PyBrxCv.pyi:2927 (pyi side) and PyRxCore/PyBrxCvDbTinSurfaceDef.h:576 (C++/SDK side)
  Evidence: The binding exposes two constructors, `init<>()` and `init<const boost::python::list&>()`, but the pyi declares only the no-argument `def __init__(self, /) -> None`. The list `init` at PyRxCore/PyBrxCvDbTinSurfaceDef.cpp:1787 has no `DS.ARGS`/`arg()` names; the wrapper declaration at PyRxCore/PyBrxCvDbTinSurfaceDef.h:576 and body at PyRxCore/PyBrxCvDbTinSurfaceDef.cpp:1801-1804 forward `PyListToObjectIdArray(ids)` in the correct order for the SDK constructor at M:\Dev\ArxSdk\BRXSDK_PYRX_V24_2_03\inc\BrxSpecific\civil\BrxCvDbTinSurfaceDefinition.h:705, alongside the no-argument constructor at M:\Dev\ArxSdk\BRXSDK_PYRX_V24_2_03\inc\BrxSpecific\civil\BrxCvDbTinSurfaceDefinition.h:704.
  Proposed fix: Add an `@overload def __init__(self, ids: list[PyDb.ObjectId], /) -> None: ...` to pyrx/PyBrxCv.pyi, and/or supply `DS.ARGS`/`arg()` names on the `init` at PyRxCore/PyBrxCvDbTinSurfaceDef.cpp:1787 so regeneration emits it.
- [INFO] TEST_GAP — PyRxCore/PyBrxCvDbTinSurfaceDef.cpp:1785 (binding side) vs AI/Data/classes_without_tests.json:974-977 (C++/SDK side)
  Evidence: `CvDbTinSurfaceDefinitionAddPointGroups` is listed in AI/Data/classes_without_tests.json:974-977 and has no entry in AI/Data/tested_classes.json; context only, not a defect by itself. Apart from the finding above, the `class_<...>` chain at PyRxCore/PyBrxCvDbTinSurfaceDef.cpp:1785-1793 matches the pyi slice at pyrx/PyBrxCv.pyi:2926-2948, the declarations at PyRxCore/PyBrxCvDbTinSurfaceDef.h:572-587, and the wrapper bodies at PyRxCore/PyBrxCvDbTinSurfaceDef.cpp:1796-1842, each forwarding to the same-named SDK member at M:\Dev\ArxSdk\BRXSDK_PYRX_V24_2_03\inc\BrxSpecific\civil\BrxCvDbTinSurfaceDefinition.h:712-713 with correct receiver, argument order, and return type.
  Proposed fix: Add a CAD test covering the default and list constructors, `pointGroupsIds`, and `setPointGroupsIds`.

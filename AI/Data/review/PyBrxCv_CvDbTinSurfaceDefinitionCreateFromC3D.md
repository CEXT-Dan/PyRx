---
module: PyBrxCv
class: CvDbTinSurfaceDefinitionCreateFromC3D
verdict: FINDINGS
pyi: pyrx/PyBrxCv.pyi:2974
binding: PyRxCore/PyBrxCvDbTinSurfaceDef.cpp:1849
---
## Findings
- [WARNING] OVERLOAD — PyRxCore/PyBrxCvDbTinSurfaceDef.cpp:1851 (binding side) vs pyrx/PyBrxCv.pyi:2975 (pyi side) and PyRxCore/PyBrxCvDbTinSurfaceDef.h:597 (C++/SDK side)
  Evidence: binding registers two constructors, `init<>()` at PyRxCore/PyBrxCvDbTinSurfaceDef.cpp:1850 and `init<const std::string&, const std::string&>()` at PyRxCore/PyBrxCvDbTinSurfaceDef.cpp:1851, but the pyi declares only the no-argument `def __init__(self, /) -> None` at pyrx/PyBrxCv.pyi:2975. The 2-argument `init` at PyRxCore/PyBrxCvDbTinSurfaceDef.cpp:1851 has no `DS.ARGS`/`arg()` names; the wrapper declaration at PyRxCore/PyBrxCvDbTinSurfaceDef.h:597 is `PyBrxCvDbTinSurfaceDefinitionCreateFromC3D(const std::string& path, const std::string& name)`, whose body at PyRxCore/PyBrxCvDbTinSurfaceDef.cpp:1867-1870 correctly forwards `AsWStr(path), AsWStr(name)` in order to the SDK constructor `BrxCvDbTinSurfaceDefinitionCreateFromC3D(const ACHAR* filePath, const ACHAR* surfaceName)` at M:\Dev\ArxSdk\BRXSDK_PYRX_V27_1_05\inc\BrxSpecific\civil\BrxCvDbTinSurfaceDefinition.h:722.
  Proposed fix: Add an `@overload def __init__(self, filePath: str, surfaceName: str, /) -> None: ...` alongside the no-argument overload in pyrx/PyBrxCv.pyi, and/or supply `DS.ARGS`/`arg()` names on the `init` at PyRxCore/PyBrxCvDbTinSurfaceDef.cpp:1851 so regeneration emits it.
- [INFO] TEST_GAP — PyRxCore/PyBrxCvDbTinSurfaceDef.cpp:1849 (binding side) vs AI/Data/classes_without_tests.json:982-985 (C++/SDK side)
  Evidence: `CvDbTinSurfaceDefinitionCreateFromC3D` is listed in AI/Data/classes_without_tests.json:982-985 and has no entry in AI/Data/tested_classes.json; context only, not a defect by itself. Apart from the finding above, the `class_<...>` chain at PyRxCore/PyBrxCvDbTinSurfaceDef.cpp:1849-1859 matches the pyi and the SDK: `filePath`/`surfaceName` (cpp:1852,1854; pyi:2995,2998; SDK:728,731) convert via `wstr_to_utf8` at cpp:1877-1890, `setFilePath`/`setSurfaceName` (cpp:1853,1855; pyi:2996,2997; SDK:729,732) forward via `AsWStr` at cpp:1882-1895, and static `className`/`desc`/`cast` (cpp:1856-1858; pyi:2978-2980) match the wrapper declarations at PyRxCore/PyBrxCvDbTinSurfaceDef.h:604-606.
  Proposed fix: Add a CAD test exercising `CvDbTinSurfaceDefinitionCreateFromC3D()`, `CvDbTinSurfaceDefinitionCreateFromC3D(filePath, surfaceName)`, `filePath()`, `setFilePath()`, `surfaceName()`, `setSurfaceName()`, and static `className()`/`desc()`/`cast()`.

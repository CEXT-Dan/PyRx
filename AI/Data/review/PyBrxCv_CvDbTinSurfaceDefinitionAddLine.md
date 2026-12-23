---
module: PyBrxCv
class: CvDbTinSurfaceDefinitionAddLine
verdict: FINDINGS
pyi: pyrx/PyBrxCv.pyi:2854
binding: PyRxCore/PyBrxCvDbTinSurfaceDef.cpp:896
---
## Findings
- [WARNING] OVERLOAD — PyRxCore/PyBrxCvDbTinSurfaceDef.cpp:898 (binding side) vs pyrx/PyBrxCv.pyi:2855 (pyi side) and PyRxCore/PyBrxCvDbTinSurfaceDef.h:299 (C++/SDK side)
  Evidence: The binding exposes two constructors, `init<>()` at PyRxCore/PyBrxCvDbTinSurfaceDef.cpp:897 and `init<const AcGeLineSeg2d&>()` at PyRxCore/PyBrxCvDbTinSurfaceDef.cpp:898, but the pyi declares only `def __init__(self, /) -> None` at pyrx/PyBrxCv.pyi:2855. The wrapper declaration at PyRxCore/PyBrxCvDbTinSurfaceDef.h:299 and body at PyRxCore/PyBrxCvDbTinSurfaceDef.cpp:912-915 forward the `AcGeLineSeg2d` correctly for the SDK constructor at M:\Dev\ArxSdk\BRXSDK_PYRX_V27_1_05\inc\BrxSpecific\civil\BrxCvDbTinSurfaceDefinition.h:334, so the gap is pyi-only; the `init` also has no `DS.ARGS`/`arg()` name.
  Proposed fix: Add an `@overload def __init__(self, line: PyGe.LineSeg2d, /) -> None: ...` to pyrx/PyBrxCv.pyi, and/or supply a `DS.ARGS`/`arg()` name on the `init` at PyRxCore/PyBrxCvDbTinSurfaceDef.cpp:898 so regeneration emits it.
- [INFO] TEST_GAP — PyRxCore/PyBrxCvDbTinSurfaceDef.cpp:896 (binding side) vs AI/Data/classes_without_tests.json:962-965 (C++/SDK side)
  Evidence: `CvDbTinSurfaceDefinitionAddLine` is listed in AI/Data/classes_without_tests.json:962-965 and has no entry in AI/Data/tested_classes.json; context only, not a defect by itself. Apart from the overload finding above, the `class_<...>` chain at PyRxCore/PyBrxCvDbTinSurfaceDef.cpp:896-904 matches the pyi slice at pyrx/PyBrxCv.pyi:2854-2876, the declarations at PyRxCore/PyBrxCvDbTinSurfaceDef.h:295-310, and the wrapper bodies at PyRxCore/PyBrxCvDbTinSurfaceDef.cpp:907-953, each forwarding to the same-named SDK member at M:\Dev\ArxSdk\BRXSDK_PYRX_V27_1_05\inc\BrxSpecific\civil\BrxCvDbTinSurfaceDefinition.h:340-341 with correct receiver, argument order, and return type (`line()` wraps `impObj()->line()` as `PyGeLineSeg2d`; `setLine` dereferences `*line.impObj()`); `DS.ARGS`/`DS.SARGS` names match the pyi, the statics are marked `.staticmethod`, and `__reduce__` at pyrx/PyBrxCv.pyi:2856 is a generated stub entry, not a separate `.def`.
  Proposed fix: Add a CAD test covering the default and `LineSeg2d` constructors, `line`/`setLine`, and the static `className`/`desc`/`cast`.

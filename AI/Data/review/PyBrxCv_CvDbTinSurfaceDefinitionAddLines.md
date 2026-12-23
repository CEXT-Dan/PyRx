---
module: PyBrxCv
class: CvDbTinSurfaceDefinitionAddLines
verdict: FINDINGS
pyi: pyrx/PyBrxCv.pyi:2878
binding: PyRxCore/PyBrxCvDbTinSurfaceDef.cpp:960
---
## Findings
- [BLOCKER] SIG_PYI_VS_DEF — pyrx/PyBrxCv.pyi:2899 vs PyRxCore/PyBrxCvDbTinSurfaceDef.cpp:963
  Evidence: pyi says `def lines(self, /) -> list[PyGe.LineSeg3d]`; `.def("lines", &PyBrxCvDbTinSurfaceDefinitionAddLines::lines, ...)` at PyRxCore/PyBrxCvDbTinSurfaceDef.cpp:963 dispatches to the wrapper at PyRxCore/PyBrxCvDbTinSurfaceDef.cpp:986-988, which returns `AcGeLineSeg2dArrayToPyList(impObj()->lines())` (PyGe.LineSeg2d elements, PyRxCore/PyGeLinearEnt2d.cpp:482-488); SDK declares `AcGeLineSeg2dArray lines() const` at M:\Dev\ArxSdk\BRXSDK_PYRX_V27_1_05\inc\BrxSpecific\civil\BrxCvDbTinSurfaceDefinition.h:357.
  Proposed fix: Change the `.pyi` return type to `list[PyGe.LineSeg2d]`; no C++ change needed.
- [WARNING] OVERLOAD — PyRxCore/PyBrxCvDbTinSurfaceDef.cpp:962 vs pyrx/PyBrxCv.pyi:2879
  Evidence: binding registers two constructors, `init<>()` at PyRxCore/PyBrxCvDbTinSurfaceDef.cpp:961 and `init<const boost::python::list&>()` at PyRxCore/PyBrxCvDbTinSurfaceDef.cpp:962, the latter delegating via `PyListAcGeLineSeg2dArray(mtx)` to the SDK constructor `explicit BrxCvDbTinSurfaceDefinitionAddLines(const AcGeLineSeg2dArray& line)` at M:\Dev\ArxSdk\BRXSDK_PYRX_V27_1_05\inc\BrxSpecific\civil\BrxCvDbTinSurfaceDefinition.h:351 (wrapper PyRxCore/PyBrxCvDbTinSurfaceDef.cpp:976-979); `.pyi` declares only a single no-argument `__init__` at pyrx/PyBrxCv.pyi:2879 with no `@overload` for the list constructor.
  Proposed fix: Add a second `@overload` `__init__(self, lines: list[PyGe.LineSeg2d], /) -> None` (or equivalent list parameter) alongside the no-argument overload in the `.pyi`.
- [INFO] TEST_GAP — pyrx/PyBrxCv.pyi:2878 vs AI/Data/classes_without_tests.json:968
  Evidence: class is listed in `classes_without_tests.json` (AI/Data/classes_without_tests.json:968) with no CAD test coverage found for `CvDbTinSurfaceDefinitionAddLines`; this is context only and not a binding defect by itself.
  Proposed fix: Add a CAD test exercising the default and list constructors, `lines()`, and `setLines()`.

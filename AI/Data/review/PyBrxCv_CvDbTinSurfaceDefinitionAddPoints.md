---
module: PyBrxCv
class: CvDbTinSurfaceDefinitionAddPoints
verdict: FINDINGS
pyi: pyrx/PyBrxCv.pyi:2950
binding: PyRxCore/PyBrxCvDbTinSurfaceDef.cpp:343
---
## Findings
- [BLOCKER] SIG_PYI_VS_DEF — pyrx/PyBrxCv.pyi:2971 vs PyRxCore/PyBrxCvDbTinSurfaceDef.cpp:346
  Evidence: pyi says `def positions(self, /) -> list[PyGe.Point2d]`; the `.def("positions", ...)` at PyRxCore/PyBrxCvDbTinSurfaceDef.cpp:346 dispatches to the wrapper at PyRxCore/PyBrxCvDbTinSurfaceDef.cpp:369-372, which returns `Point3dArrayToPyList(impObj()->positions())`; SDK declares `AcGePoint3dArray positions() const` at M:\Dev\ArxSdk\BRXSDK_PYRX_V27_1_05\inc\BrxSpecific\civil\BrxCvDbTinSurfaceDefinition.h:194.
  Proposed fix: Change the `.pyi` return type to `list[PyGe.Point3d]`; no C++ change needed.
- [WARNING] OVERLOAD — PyRxCore/PyBrxCvDbTinSurfaceDef.cpp:345 vs pyrx/PyBrxCv.pyi:2951
  Evidence: binding registers two constructors, `init<>()` at PyRxCore/PyBrxCvDbTinSurfaceDef.cpp:344 and `init<const boost::python::list&>()` at PyRxCore/PyBrxCvDbTinSurfaceDef.cpp:345, the latter delegating via `PyListToPoint3dArray(positions)` to the SDK constructor `explicit BrxCvDbTinSurfaceDefinitionAddPoints(const AcGePoint3dArray& positions)` at M:\Dev\ArxSdk\BRXSDK_PYRX_V27_1_05\inc\BrxSpecific\civil\BrxCvDbTinSurfaceDefinition.h:188 (wrapper PyRxCore/PyBrxCvDbTinSurfaceDef.cpp:359-362, declaration PyRxCore/PyBrxCvDbTinSurfaceDef.h:118); `.pyi` declares only a single no-argument `__init__` at pyrx/PyBrxCv.pyi:2951 with no `@overload` for the list constructor.
  Proposed fix: Add a second `@overload` `__init__(self, positions: list[PyGe.Point3d], /) -> None` alongside the no-argument overload in the `.pyi`.
- [BLOCKER] WRAPPER_BODY — PyRxCore/PyBrxCvDbTinSurfaceDef.cpp:348 vs PyRxCore/PyBrxCvDbTinSurfaceDef.cpp:379-382
  Evidence: The `.def("className", ...)` at PyRxCore/PyBrxCvDbTinSurfaceDef.cpp:348 binds `PyBrxCvDbTinSurfaceDefinitionAddPoints::className`, but the wrapper body at PyRxCore/PyBrxCvDbTinSurfaceDef.cpp:381 returns `"BrxCvDbTinSurfaceDefinitionAddPoint"` (singular) — a copy-paste of the sibling `PyBrxCvDbTinSurfaceDefinitionAddPoint::className` at PyRxCore/PyBrxCvDbTinSurfaceDef.cpp:315-318, where it is correct. The SDK class is `BrxCvDbTinSurfaceDefinitionAddPoints` (plural) at M:\Dev\ArxSdk\BRXSDK_PYRX_V27_1_05\inc\BrxSpecific\civil\BrxCvDbTinSurfaceDefinition.h:182.
  Proposed fix: Change PyRxCore/PyBrxCvDbTinSurfaceDef.cpp:381 to return `"BrxCvDbTinSurfaceDefinitionAddPoints"`.
- [BLOCKER] WRAPPER_BODY — PyRxCore/PyBrxCvDbTinSurfaceDef.cpp:349 vs PyRxCore/PyBrxCvDbTinSurfaceDef.cpp:384-387
  Evidence: The `.def("desc", ...)` at PyRxCore/PyBrxCvDbTinSurfaceDef.cpp:349 binds `PyBrxCvDbTinSurfaceDefinitionAddPoints::desc`, but the wrapper body at PyRxCore/PyBrxCvDbTinSurfaceDef.cpp:386 returns `PyRxClass(BrxCvDbTinSurfaceDefinitionAddPoint::desc(), false)` (singular) — a copy-paste of the sibling `PyBrxCvDbTinSurfaceDefinitionAddPoint::desc` at PyRxCore/PyBrxCvDbTinSurfaceDef.cpp:320-323. The SDK class `BrxCvDbTinSurfaceDefinitionAddPoints` at M:\Dev\ArxSdk\BRXSDK_PYRX_V27_1_05\inc\BrxSpecific\civil\BrxCvDbTinSurfaceDefinition.h:182 provides its own `desc()` via `ACRX_DECLARE_MEMBERS` at line 185, so `desc()` returns the AddPoint descriptor instead of the AddPoints descriptor.
  Proposed fix: Change PyRxCore/PyBrxCvDbTinSurfaceDef.cpp:386 to `return PyRxClass(BrxCvDbTinSurfaceDefinitionAddPoints::desc(), false);`.
- [INFO] TEST_GAP — pyrx/PyBrxCv.pyi:2950 vs AI/Data/classes_without_tests.json:978-981
  Evidence: class is listed in `classes_without_tests.json` (AI/Data/classes_without_tests.json:978-981) with no entry in `AI/Data/tested_classes.json`; context only and not a binding defect by itself. `setPositions` itself matches across layers: pyi `list[PyGe.Point3d]` at pyrx/PyBrxCv.pyi:2972, `DS.ARGS({ "pt : list[PyGe.Point3d]" })` at PyRxCore/PyBrxCvDbTinSurfaceDef.cpp:347, wrapper converting via `PyListToPoint3dArray` at PyRxCore/PyBrxCvDbTinSurfaceDef.cpp:374-377, and SDK `bool setPositions(const AcGePoint3dArray& positions)` at M:\Dev\ArxSdk\BRXSDK_PYRX_V27_1_05\inc\BrxSpecific\civil\BrxCvDbTinSurfaceDefinition.h:195.
  Proposed fix: Add a CAD test exercising the default and list constructors, `positions()`/`setPositions()` round-trip, and static `className()`/`desc()`/`cast()`.

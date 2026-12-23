---
module: PyBrxCv
class: CvDbTinSurfaceWall
verdict: FINDINGS
pyi: pyrx/PyBrxCv.pyi:3455
binding: PyRxCore/PyBrxCvDbTinSurface.cpp:159
---
## Findings
- [WARNING] MISSING_BINDING — PyRxCore/PyBrxCvDbTinSurface.cpp:159 (binding side) vs M:\Dev\ArxSdk\BRXSDK_PYRX_V27_1_05\inc\BrxSpecific\civil\BrxCvDbTinSurface.h:111 (C++/SDK side)
  Evidence: SDK declares `double height() const` at M:\Dev\ArxSdk\BRXSDK_PYRX_V27_1_05\inc\BrxSpecific\civil\BrxCvDbTinSurface.h:111, the wrapper declares it at PyRxCore/PyBrxCvDbTinSurface.h:110, and it is implemented correctly at PyRxCore/PyBrxCvDbTinSurface.cpp:179-182 (`return impObj()->height();`), but the `class_<...>` chain at PyRxCore/PyBrxCvDbTinSurface.cpp:159-166 binds only `wallType`, `setHeight`, `setWallSide`, `wallSide`, and `className` — no `.def("height", ...)`. Accordingly `pyrx/PyBrxCv.pyi:3455-3463` also has no `height()` (it is generated from the binary, so `.pyi` == `.def` still contradicts the C++/SDK layers). All other bound members match across layers: `init<ETinWallType>` (PyRxCore/PyBrxCvDbTinSurface.cpp:160) vs `__init__(self, type: PyBrxCv.TinWallType, /)` (pyrx/PyBrxCv.pyi:3456), wrapper ctor (PyRxCore/PyBrxCvDbTinSurface.cpp:169-172) vs SDK ctor (M:\Dev\ArxSdk\BRXSDK_PYRX_V27_1_05\inc\BrxSpecific\civil\BrxCvDbTinSurface.h:107); `wallType`/`setHeight`/`setWallSide`/`wallSide` bodies (PyRxCore/PyBrxCvDbTinSurface.cpp:174-197) forward to the correct SDK members (M:\Dev\ArxSdk\BRXSDK_PYRX_V27_1_05\inc\BrxSpecific\civil\BrxCvDbTinSurface.h:109-115) with matching types, and `className` (PyRxCore/PyBrxCvDbTinSurface.cpp:199-202) is static as in the `.pyi`.
  Proposed fix: Add `.def("height", &PyBrxCvDbTinSurfaceWall::height, DS.ARGS())` to the chain at PyRxCore/PyBrxCvDbTinSurface.cpp:159-166 (e.g. after `wallType`), then regenerate `pyrx/PyBrxCv.pyi` so `CvDbTinSurfaceWall` exposes `def height(self, /) -> float: ...`.

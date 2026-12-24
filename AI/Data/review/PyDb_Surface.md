---
module: PyDb
class: Surface
verdict: FINDINGS
pyi: pyrx/PyDb.pyi:29033
binding: PyRxCore/PyDbSurface.cpp:19
---
## Findings
- [BLOCKER] SIG_DEF_VS_CPP — PyRxCore/PyDbSurface.cpp:43-44 (binding side) vs PyRxCore/PyDbSurface.h:57 (C++/SDK side)
  Evidence: `.def("createRevolvedSurface", &PyDbSurface::createRevolvedSurface, DS.SARGS({ ..., "sweepOptions: PyDb.SweepOptions" }, 8941))` at PyRxCore/PyDbSurface.cpp:43-44 and the `.pyi` at pyrx/PyDb.pyi:29087-29095 both declare the last parameter as `sweepOptions: PyDb.SweepOptions`, but the bound function is declared as `createRevolvedSurface(..., PyDbRevolveOptions& options)` at PyRxCore/PyDbSurface.h:57 and defined at PyRxCore/PyDbSurface.cpp:213, passing `*options.impObj()` to the SDK overload `AcDbSurface::createRevolvedSurface(..., AcDbRevolveOptions& revolveOptions, ...)` at M:\Dev\ArxSdk\ARX2027\inc\dbsurf.h:176-181. The wrapper body is correct; the `.def` doc string and `.pyi` advertise the wrong options type (and name), so a caller following them passes a `PyDb.SweepOptions` where the binding expects a `PyDb.RevolveOptions`.
  Proposed fix: Change the last `DS.SARGS` entry at PyRxCore/PyDbSurface.cpp:44 to `revolveOptions: PyDb.RevolveOptions` (matching the C++ role; the sibling revolve binding uses `revolveOptions` at PyRxCore/PyDb3dSolid.cpp:19) and regenerate/correct pyrx/PyDb.pyi:29094 to `revolveOptions: PyDb.RevolveOptions`; no wrapper-body change is needed.
- [INFO] TEST_GAP — PyRxCore/PyDbSurface.cpp:19 (binding side) vs AI/Data/classes_without_tests.json:1706-1709 (C++/SDK side)
  Evidence: `PyDb.Surface` is listed in `AI/Data/classes_without_tests.json:1706-1709` and has no entry in `AI/Data/tested_classes.json`; context only, not a defect by itself. Apart from the finding above, the chain at PyRxCore/PyDbSurface.cpp:19-50 matches pyrx/PyDb.pyi:29033-29132 and the declarations at PyRxCore/PyDbSurface.h:26-65 (constructors at PyRxCore/PyDbSurface.cpp:65-88, `getArea`/`getPerimeter`/isoline/wireframe/rayTest/projectOnToSurface bodies at PyRxCore/PyDbSurface.cpp:90-194 forwarding to the SDK declarations in M:\Dev\ArxSdk\ARX2027\inc\dbsurf.h, and the `SurfaceEdgeExtensionType`/`SurfaceWireframeType` enums at PyRxCore/PyDbSurface.cpp:53-62).
  Proposed fix: Add a CAD test exercising the bound methods, in particular `createRevolvedSurface` with a `PyDb.RevolveOptions` after the doc/`.pyi` fix, and `createExtrudedSurface`, `extendEdges`, and `rayTest`.

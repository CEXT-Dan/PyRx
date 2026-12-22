---
module: PyBr
class: Brep
verdict: FINDINGS
pyi: pyrx/PyBr.pyi:55
binding: PyRxCore/PyBrEntity.cpp:366
---
## Findings
- [BLOCKER] SIG_PYI_VS_DEF — pyrx/PyBr.pyi:71 vs PyRxCore/PyBrEntity.cpp:371 (PyRxCore/PyBrEntity.h:98; PyRxCore/PyBrEntity.cpp:415-419)
  Evidence: pyi says `getSurface() -> PyGe.Surface` / `.def` binds `&PyBrBrep::getSurface`, which returns `PyDbSurface` wrapping an `AcDbSurface*` obtained via `AcBrBrep::get(AcDbSurface*&) const` (M:\Dev\ArxSdk\ARX2026\utils\brep\inc\brbrep.h:82), i.e. Python type `PyDb.Surface` (PyRxCore/PyDbSurface.cpp:19), not `PyGe.Surface` (`PyGeSurface`/`AcGeSurface`, PyRxCore/PyGeSurface.cpp:24).
  Proposed fix: Change pyrx/PyBr.pyi:71 return annotation to `PyDb.Surface`.

---
module: PyDb
class: Polyline3d
verdict: FINDINGS
pyi: pyrx/PyDb.pyi:24368
binding: PyRxCore/PyDbEnts.cpp:1824
---
## Findings
- [BLOCKER] DEFAULT — PyRxCore/PyDbEnts.cpp:1826 (binding side) vs PyRxCore/PyDbEnts.cpp:1901 (C++/SDK side)
  Evidence: The single-id `.def(init<const PyDbObjectId&>())` at PyRxCore/PyDbEnts.cpp:1826 (matching `pyrx/PyDb.pyi:24387` `__init__(self, id: PyDb.ObjectId, /)`) delegates in `PyDb3dPolyline::PyDb3dPolyline(const PyDbObjectId& id)` at PyRxCore/PyDbEnts.cpp:1900-1901 to `PyDb3dPolyline(id, AcDb::OpenMode::kForNotify)`. Every other single-id constructor in `PyRxCore/` opens with `kForRead` instead — e.g. the sibling `PyDb3dPolylineVertex` at PyRxCore/PyDbEnts.cpp:930, `PyDb2dPolyline` at PyRxCore/PyDbEnts.cpp:1508, and `PyDbArc` at PyRxCore/PyDbEnts.cpp:2161 — and `kForNotify` is the only such delegation in the tree, so `Polyline3d(id)` opens for notify rather than for read. The existing test at `tests/test_core/test_PyDb/test_Polyline3d.py:51,68,95,127,147` always passes an explicit `Db.OpenMode.kForWrite`, so it never exercises this overload.
  Proposed fix: Change `AcDb::OpenMode::kForNotify` to `AcDb::OpenMode::kForRead` at PyRxCore/PyDbEnts.cpp:1901.

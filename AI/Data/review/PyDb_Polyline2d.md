---
module: PyDb
class: Polyline2d
verdict: FINDINGS
pyi: pyrx/PyDb.pyi:23998
binding: PyRxCore/PyDbEnts.cpp:1451
---
## Findings
- [BLOCKER] WRAPPER_BODY — PyRxCore/PyDbEnts.cpp:1490 (binding side) vs PyRxCore/PyDbEnts.h:374 and PyRxCore/PyDbEnts.cpp:1722-1724 (C++/SDK side)
  Evidence: `.def("vertexPosition", &PyDb2dPolyline::vertexPosition, DS.ARGS({ "vt : PyDb.Vertex2d" }, 1194))` at PyRxCore/PyDbEnts.cpp:1490 and `vertexPosition(self, vt: PyDb.Vertex2d, /) -> PyGe.Point3d` at pyrx/PyDb.pyi:24359 promise a `PyDb.Vertex2d` argument, but the wrapper is declared `AcGePoint3d vertexPosition(const AcDb2dVertex& vert) const` at PyRxCore/PyDbEnts.h:374 and forwards the raw reference unchanged at PyRxCore/PyDbEnts.cpp:1722-1724. `AcDb2dVertex` is never registered as a Boost.Python type (only the wrapper `class_<PyDb2dVertex, bases<PyDbVertex>>("Vertex2d")` at PyRxCore/PyDbEnts.cpp:686 is), and `PyDb2dVertex` has no conversion operator to `AcDb2dVertex&`, so a `Vertex2d` argument cannot be converted to the bound parameter type. The SDK declaration `AcGePoint3d vertexPosition(const AcDb2dVertex& vert) const` at M:\Dev\ArxSdk\ARX2026\inc\dbents.h:681 was copied verbatim into the wrapper instead of taking the wrapper type, unlike the sibling vertex methods `appendVertex1(const PyDb2dVertex& vt)` at PyRxCore/PyDbEnts.cpp:1681-1684 and `insertVertexAt1(const PyDb2dVertex& pIndexVert, PyDb2dVertex& pNewVertex)` at PyRxCore/PyDbEnts.cpp:1691-1694, which take `PyDb2dVertex` and call `vt.impObj()` / `pIndexVert.impObj()`. `vertexPosition` is not exercised by tests/test_core/test_PyDb/test_Polyline2d.py.
  Proposed fix: Change the declaration at PyRxCore/PyDbEnts.h:374 and definition at PyRxCore/PyDbEnts.cpp:1722 to `AcGePoint3d vertexPosition(const PyDb2dVertex& vert) const` and forward with `return impObj()->vertexPosition(*vert.impObj());`, mirroring `appendVertex1`/`insertVertexAt1`.

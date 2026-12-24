---
module: PyDb
class: ObjectIdGraphNode
verdict: FINDINGS
pyi: pyrx/PyDb.pyi:21947
binding: PyRxCore/PyDbGraph.cpp:202
---
## Findings
- [INFO] TEST_GAP — PyRxCore/PyDbGraph.cpp:202 (binding side) vs AI/Data/classes_without_tests.json:1510-1513 (C++/SDK side)
  Evidence: `ObjectIdGraphNode` is listed in `AI/Data/classes_without_tests.json:1510-1513` and has no entry in `AI/Data/tested_classes.json`; context only, not a defect by itself. The binding itself matches across layers: `__init__(val: PyDb.ObjectId)` at pyrx/PyDb.pyi:21948 matches `init<const PyDbObjectId&>(DS.ARGS({ "val:PyDb.ObjectId" }, 7060))` at PyRxCore/PyDbGraph.cpp:203, the declaration at PyRxCore/PyDbGraph.h:50, and the body at PyRxCore/PyDbGraph.cpp:216-219 forwarding `id.m_id` to `new AcDbObjectIdGraphNode(...)` for SDK `AcDbObjectIdGraphNode(const AcDbObjectId id)` at M:\Dev\ArxSdk\ARX2027\inc\idgraph.h:36 (the `_BRXTARGET270` branch at PyRxCore/PyDbGraph.cpp:209-214 throwing `PyNotimplementedByHost` is a host guard); `id` at pyrx/PyDb.pyi:21956 matches `.def("id", ...)` at PyRxCore/PyDbGraph.cpp:204, the declaration at PyRxCore/PyDbGraph.h:54, and the body at PyRxCore/PyDbGraph.cpp:232-235 returning `PyDbObjectId{ impObj()->id() }` for SDK `AcDbObjectId id() const` at M:\Dev\ArxSdk\ARX2027\inc\idgraph.h:39,68-69; static `className` at pyrx/PyDb.pyi:21954-21955 matches `.def("className", ...).staticmethod("className")` at PyRxCore/PyDbGraph.cpp:205, the declaration at PyRxCore/PyDbGraph.h:55, and the body at PyRxCore/PyDbGraph.cpp:237-240 returning `"AcDbObjectIdGraphNode"`. `bases<PyDbGraphNode>` at PyRxCore/PyDbGraph.cpp:202 matches `class ObjectIdGraphNode(PyDb.GraphNode)` at pyrx/PyDb.pyi:21947, and `__reduce__` at pyrx/PyDb.pyi:21953 is the generated stub entry, not a separate `.def`. There are no overloads, defaults, properties, or other bindings in this class's own chain.
  Proposed fix: Add a CAD test constructing `Db.ObjectIdGraphNode(id)` and asserting `id()` round-trips and `className() == "AcDbObjectIdGraphNode"`.

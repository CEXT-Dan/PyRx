---
module: PyDb
class: FaceRecord
verdict: FINDINGS
pyi: pyrx/PyDb.pyi:15428
binding: PyRxCore/PyDbEnts.cpp:1190
---
## Findings
- [WARNING] SIG_DEF_VS_CPP — PyRxCore/PyDbEnts.cpp:1197 (binding side) vs PyRxCore/PyDbEnts.h:285 (C++/SDK side)
  Evidence: `setVertexAt` is documented as `DS.ARGS({ "vertexId : int", "index : int" })` at PyRxCore/PyDbEnts.cpp:1197 and the generated stub repeats the order/names: `setVertexAt(self, vertexId: int, index: int, /)` at pyrx/PyDb.pyi:15534. The wrapper declaration at PyRxCore/PyDbEnts.h:285 is `void setVertexAt(Adesk::UInt16 faceIdx, Adesk::Int16 vtxIdx) const`, the body forwards `impObj()->setVertexAt(faceIdx, vtxIdx)` at PyRxCore/PyDbEnts.cpp:1245-1248, and the SDK declares `setVertexAt(Adesk::UInt16 faceIdx, Adesk::Int16 vtxIdx)` at M:\Dev\ArxSdk\ARX2026\inc\dbents.h:592-593. The first parameter is therefore the face-corner index (0-3), not a vertex id, and the second is the vertex index (vtxIdx, >= 1), not a generic index; the Python names are swapped relative to the C++/SDK parameters and to the method's own docstring at pyrx/PyDb.pyi:15536-15540. Runtime dispatch is unaffected for positional calls because the `.def` binds the typed function pointer and the wrapper forwards in C++ order; only keyword callers using the documented names are misled. All other bindings match: the five `init<>` overloads at PyRxCore/PyDbEnts.cpp:1191-1195 match the overloads at pyrx/PyDb.pyi:15429-15468 and the `ctords` string at PyRxCore/PyDbEnts.cpp:1182-1187; `getVertexAt`, `isEdgeVisibleAt`, `makeEdgeVisibleAt`, and `makeEdgeInvisibleAt` at PyRxCore/PyDbEnts.cpp:1196,1198-1200 forward to the same-named SDK members at M:\Dev\ArxSdk\ARX2026\inc\dbents.h:590-599 via PyRxCore/PyDbEnts.cpp:1238-1265 with matching return kinds; and the statics `className`/`desc`/`cloneFrom`/`cast` at PyRxCore/PyDbEnts.cpp:1201-1204 match PyRxCore/PyDbEnts.h:290-293 and pyrx/PyDb.pyi:15478-15483.
  Proposed fix: Rename the `DS.ARGS` entries at PyRxCore/PyDbEnts.cpp:1197 to `{ "faceIdx : int", "vtxIdx : int" }` (or `{ "index : int", "vertexId : int" }`) to match PyRxCore/PyDbEnts.h:285 and the SDK, then regenerate pyrx/PyDb.pyi:15534.
- [INFO] TEST_GAP — PyRxCore/PyDbEnts.cpp:1190 (binding side) vs AI/Data/classes_without_tests.json:1314-1317 (test inventory side)
  Evidence: `FaceRecord` is listed in AI/Data/classes_without_tests.json:1314-1317 and has no entry in AI/Data/tested_classes.json; context only, not a defect by itself.
  Proposed fix: Add a CAD test covering the five constructors and the five instance methods bound at PyRxCore/PyDbEnts.cpp:1191-1200.

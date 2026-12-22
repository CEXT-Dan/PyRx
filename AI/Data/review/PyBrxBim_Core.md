---
module: PyBrxBim
class: Core
verdict: FINDINGS
pyi: pyrx/PyBrxBim.pyi:890
binding: PyRxCore/PyBimCore.cpp:41
---
## Findings
- [BLOCKER] WRAPPER_BODY — PyRxCore/PyBimCore.cpp:17-19 (helper `py_list_ObjectIds`) vs M:\Dev\ArxSdk\BRXSDK_PYRX_V27_1_05\inc\BrxSpecific\bim\Blockify.h:22 (SDK `ObjectIds` is `std::vector<AcDbObjectId>`)
  Evidence: `BimApi::ObjectIds ids(vpyids.size())` constructs `N` default-constructed ids, then the loop `ids.push_back(id.m_id)` appends the `N` real ids after them, so every caller receives `2N` ids with `N` leading defaults. Callers are `isSimilarGeometry` (PyRxCore/PyBimCore.cpp:100-102), `findSimilarGeometry` (PyRxCore/PyBimCore.cpp:110-112), `findSimilar3dSolids` (PyRxCore/PyBimCore.cpp:123-124), `findMatchingBlockDefinition` (PyRxCore/PyBimCore.cpp:142), `matchEntitiesToBlockDefinitions` (PyRxCore/PyBimCore.cpp:151), and `tupleToGeomObjectIdsNoLock` (PyRxCore/PyBimCore.cpp:33).
  Proposed fix: Use `ids.reserve(vpyids.size())` (or default-construct `ids` with no size) before the `push_back` loop.
- [BLOCKER] WRAPPER_BODY — PyRxCore/PyBimCore.cpp:33 (`tupleToGeomObjectIdsNoLock`) vs PyRxCore/PyBimCore.cpp:23-28 (`geomObjectIdsToTupleNoLock`) and M:\Dev\ArxSdk\BRXSDK_PYRX_V27_1_05\inc\BrxSpecific\bim\Blockify.h:23 (SDK `GeomObjectIds` is `std::pair<ObjectIds, AcGeMatrix3d>`)
  Evidence: The inverse helper returns `make_tuple(pylist, item.second)` at PyRxCore/PyBimCore.cpp:28, so the matrix is element `[1]`, but `tupleToGeomObjectIdsNoLock` extracts `AcGeMatrix3d` from `item[0]` (the id list) instead of `item[1]`.
  Proposed fix: Extract the matrix from `item[1]`; keep `item[0]` for the id list.
- [BLOCKER] WRAPPER_BODY — PyRxCore/PyBimCore.cpp:167 (`replaceGeometryByBlocks`) vs PyRxCore/PyBimCore.cpp:166 and PyRxCore/PyBimCore.cpp:175
  Evidence: Line 166 already extracts `similarGroups[0]` as the `boost::python::list` of entity sets, but line 167 also extracts the `AcGePoint3d` insertion point from `similarGroups[0]`; that point is then assigned to `sets.m_insertionPoint` at line 175, so it must come from the second element.
  Proposed fix: Extract `pnt` from `similarGroups[1]`.
- [BLOCKER] WRAPPER_BODY — PyRxCore/PyBimCore.cpp:172 (`replaceGeometryByBlocks` loop) vs PyRxCore/PyBimCore.cpp:169-171
  Evidence: The loop iterates `idx` over `len(geomObjectIds)`, but the body always reads `geomObjectIds[0]`, so the first entity set is pushed `nsize` times and every other set is dropped.
  Proposed fix: Read `geomObjectIds[idx]`.
- [BLOCKER] WRAPPER_BODY — PyRxCore/PyBimCore.cpp:179-180 (`replaceGeometryByBlocks` result loop) vs PyRxCore/PyBimCore.cpp:113-115 and PyRxCore/PyBimCore.cpp:156-159 (`.append` pattern used by sibling loops)
  Evidence: `pyids(PyDbObjectId(id))` does not append to `pyids`, so no created id is ever added and the returned list is always empty despite `createdRefs` being populated at PyRxCore/PyBimCore.cpp:177.
  Proposed fix: Use `pyids.append(PyDbObjectId(id))`.
- [INFO] TEST_GAP — PyRxCore/PyBimCore.cpp:41 (binding side) vs AI/Data/classes_without_tests.json:658-661 (C++/SDK side)
  Evidence: `Core` is listed in `AI/Data/classes_without_tests.json:658-661` and has no entry in `AI/Data/tested_classes.json`; context only, not a defect by itself. The 12 `.def`s at PyRxCore/PyBimCore.cpp:42-54 match the declarations at PyRxCore/PyBimCore.h:15-26 and the `.pyi` at pyrx/PyBrxBim.pyi:898-930 in name, arity, staticness, and `DS.SARGS` parameter names; the defects above are in the helper/wrapper bodies, not in the binding set.
  Proposed fix: Add a CAD test exercising the AnchorFeature methods and the Blockify round-trip (`findSimilarGeometry`/`findSimilar3dSolids` followed by `replaceGeometryByBlocks`), asserting the returned ids and insertion point.

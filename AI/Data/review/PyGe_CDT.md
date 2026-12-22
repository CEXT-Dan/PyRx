---
module: PyGe
class: CDT
verdict: FINDINGS
pyi: pyrx/PyGe.pyi:391
binding: PyRxCore/PyGePoint3dTree.cpp:659
---
## Findings
- [BLOCKER] WRAPPER_BODY — PyRxCore/PyGePoint3dTree.cpp:510 vs External/CDT/CDT/include/Triangulation.hpp:117
  Evidence: `triangulate1` calls `eraseSuperTriangle()` (PyRxCore/PyGePoint3dTree.cpp:510-511), then `eraseOuterTriangles()` (PyRxCore/PyGePoint3dTree.cpp:513-514), then `eraseOuterTrianglesAndHoles()` (PyRxCore/PyGePoint3dTree.cpp:516-517), whenever the corresponding flag is set. Each `erase*` method finalizes the triangulation (External/CDT/CDT/include/Triangulation.hpp:117-131), and `finalizeTriangulation` throws `FinalizedError` if `isFinalized()` is already true (External/CDT/CDT/include/Triangulation.hpp:239-240, :2206-2208). Combining any two erase flags — e.g. `KEraseSuperTriangle | kEraseOuterTriangles` — therefore throws instead of applying both cleanups.
  Proposed fix: Collect the triangle sets with the const `collectSuperTriangle()` / `collectOuterTriangles()` / `collectOuterTrianglesAndHoles()` methods and apply one `finalizeTriangulation(union)` call, or reject more than one erase flag with `PyThrowBadEs(eInvalidInput)` mirroring the `useInsert && useConform` guard at PyRxCore/PyGePoint3dTree.cpp:413-414.
- [BLOCKER] WRAPPER_BODY — PyRxCore/PyGePoint3dTree.cpp:502 vs External/CDT/CDT/include/Triangulation.h:683
  Evidence: The edge dispatch is `if (useConform) cdt.conformToEdges(validEdges); else cdt.insertEdges(validEdges);` (PyRxCore/PyGePoint3dTree.cpp:502-505). `useInsert` (PyRxCore/PyGePoint3dTree.cpp:407) is only read by the mutual-exclusion guard at PyRxCore/PyGePoint3dTree.cpp:413-414, so `KInsertEdges` has no effect: with neither `KInsertEdges` nor `KConformToEdges` set (e.g. `CDTOpts.kNone`), the `else` branch still constrains the edges via `insertEdges` (External/CDT/CDT/include/Triangulation.h:683), a distinct operation from `conformToEdges` (External/CDT/CDT/include/Triangulation.h:752).
  Proposed fix: Make the dispatch three-way — `if (useConform) conformToEdges(...); else if (useInsert) insertEdges(...);` — and do not touch the edges when neither flag is set.
- [INFO] TEST_GAP — PyRxCore/PyGePoint3dTree.cpp:659 vs AI/Data/classes_without_tests.json:1918
  Evidence: `PyGe.CDT` is listed in AI/Data/classes_without_tests.json:1918-1921 and has no entry in AI/Data/tested_classes.json (context only; not a defect by itself). Only PySamples/PyGe/CDT.py exercises `triangulate`, and it never combines erase flags or passes an opts value with neither edge flag set.
  Proposed fix: Add a dedicated CAD test covering both `triangulate` overloads (Python `list` and `PyGe.Point3dArray` input), conform/insert/neither edge modes, and combined erase flags.

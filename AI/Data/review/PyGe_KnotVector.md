---
module: PyGe
class: KnotVector
verdict: FINDINGS
pyi: pyrx/PyGe.pyi:2468
binding: PyRxCore/PyGeKnotVector.cpp:22
---
## Findings
- [BLOCKER] SIG_PYI_VS_DEF — PyRxCore/PyGeKnotVector.cpp:44-45 (binding side) vs PyRxCore/PyGeKnotVector.h:34-35 (C++/SDK side)
  Evidence: `pyi` declares `append(tail: PyGe.KnotVector, /) -> int` at pyrx/PyGe.pyi:2498 and `append(tail: PyGe.KnotVector, knotRatio: float, /) -> int` at pyrx/PyGe.pyi:2500, but `append2` (PyRxCore/PyGeKnotVector.h:34, PyRxCore/PyGeKnotVector.cpp:180-183) and `append3` (PyRxCore/PyGeKnotVector.h:35, PyRxCore/PyGeKnotVector.cpp:185-188) return `void`, so Python receives `None`. The SDK `append(AcGeKnotVector&, double knotRatio = 0.)` at M:\Dev\ArxSdk\ARX2027\inc\gekvec.h:90-91 returns `AcGeKnotVector&`, not `int`; only `append(double)` at gekvec.h:89 returns `int`, matching the first overload at pyrx/PyGe.pyi:2496.
  Proposed fix: Change the two `tail` overloads at pyrx/PyGe.pyi:2498 and pyrx/PyGe.pyi:2500 to `-> None` (matching the `void` wrappers), then regenerate the stub.
- [WARNING] OVERLOAD — PyRxCore/PyGeKnotVector.cpp:40 (binding side) vs PyRxCore/PyGeKnotVector.h:30-31 (C++/SDK side)
  Evidence: The binding exposes two `insertAt` overloads — `insertAt1(int, double)` at PyRxCore/PyGeKnotVector.cpp:40 (header PyRxCore/PyGeKnotVector.h:30) and `insertAt2(int, double, int)` at PyRxCore/PyGeKnotVector.cpp:41 (header PyRxCore/PyGeKnotVector.h:31), forwarding to the SDK `insertAt(int indx, double u, int multiplicity = 1)` at M:\Dev\ArxSdk\ARX2027\inc\gekvec.h:86-87 — but `pyi` lists only the three-argument `insertAt(idx: int, u: float, multiplicity: int, /)` at pyrx/PyGe.pyi:2511. The two-argument binding at PyRxCore/PyGeKnotVector.cpp:40 also carries no `DS.ARGS`, unlike the three-argument binding at PyRxCore/PyGeKnotVector.cpp:41.
  Proposed fix: Add an `@overload def insertAt(self, idx: int, u: float, /) -> None` to pyrx/PyGe.pyi:2511 and give PyRxCore/PyGeKnotVector.cpp:40 a `DS.ARGS` (or use `DS.OVRL` on line 41 covering both overloads), then regenerate the stub.
- [WARNING] DEFAULT — PyRxCore/PyGeKnotVector.cpp:23-25 (binding side) vs M:\Dev\ArxSdk\ARX2027\inc\gekvec.h:34-36,42 (C++/SDK side)
  Evidence: The `init<>`, `init<int, int>`, and `init<const boost::python::list&>` bindings at PyRxCore/PyGeKnotVector.cpp:23-25 (mirrored at pyrx/PyGe.pyi:2470, 2475, 2480) take no tolerance/`eps` parameter; the wrappers at PyRxCore/PyGeKnotVector.cpp:64-82 construct `m_imp()` / `m_imp(size, growSize)` / `m_imp(PyListToDoubleArray(dbls))`, silently using the SDK defaults `eps = globalKnotTolerance` at M:\Dev\ArxSdk\ARX2027\inc\gekvec.h:34-36 and :42. A custom knot tolerance is therefore unreachable from Python.
  Proposed fix: Add `eps` overloads (or `arg()` defaults) forwarding to the SDK `eps` parameter for the `()`, `(size, growSize)`, and `list[float]` constructors, then regenerate pyrx/PyGe.pyi.
- [INFO] TEST_GAP — PyRxCore/PyGeKnotVector.cpp:22 (binding side) vs AI/Data/classes_without_tests.json:1986-1989 (C++/SDK side)
  Evidence: `KnotVector` is listed in AI/Data/classes_without_tests.json and has no entry in AI/Data/tested_classes.json; context only, not a defect by itself. No CAD test exercises the constructors, `append` overloads, `insertAt` overloads, or `split`.
  Proposed fix: Add a CAD test covering the constructors and the `append`/`insertAt`/`split` overloads.

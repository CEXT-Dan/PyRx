---
module: PyGe
class: SurfSurfInt
verdict: FINDINGS
pyi: pyrx/PyGe.pyi:4471
binding: PyRxCore/PyGeSurfSurfInt.cpp:18
---
## Findings
- [BLOCKER] WRAPPER_BODY — PyRxCore/PyGeSurfSurfInt.cpp:131-144 (binding side) vs M:\Dev\ArxSdk\ARX2027\inc\gessint.h:75-77 (C++/SDK side)
  Evidence: The wrapper captures `AcGe::ssiType intType` (PyRxCore/PyGeSurfSurfInt.cpp:138) and passes it to the SDK `getIntConfigs(int, ssiConfig&, ssiConfig&, ssiConfig&, ssiConfig&, ssiType&, int&, AcGeIntersectError&)` (M:\Dev\ArxSdk\ARX2027\inc\gessint.h:75-77), but `make_tuple` at PyRxCore/PyGeSurfSurfInt.cpp:144 returns only `(surf1Left, surf1Right, surf2Left, surf2Right, dim)` — 5 elements, dropping `intType`, which the SDK places between `surf2Right` and `dim`. The untyped `-> tuple` at pyrx/PyGe.pyi:4500 hides the arity loss from the stub.
  Proposed fix: Include `intType` in the returned tuple, e.g. `make_tuple(surf1Left, surf1Right, surf2Left, surf2Right, intType, dim)`, and type the pyi return as `tuple[AcGeSSIConfig, AcGeSSIConfig, AcGeSSIConfig, AcGeSSIConfig, AcGeSSIType, int]`.
- [WARNING] SIG_DEF_VS_CPP — PyRxCore/PyGeSurfSurfInt.cpp:32,156-159 (binding side) vs M:\Dev\ArxSdk\ARX2027\inc\gessint.h:79 (C++/SDK side)
  Evidence: The SDK declares `AcGe::ssiType getType(int, AcGe::AcGeIntersectError&) const` (M:\Dev\ArxSdk\ARX2027\inc\gessint.h:79), but the wrapper declares and returns plain `int` (PyRxCore/PyGeSurfSurfInt.h:34, PyRxCore/PyGeSurfSurfInt.cpp:156-159), bound at PyRxCore/PyGeSurfSurfInt.cpp:32, and pyrx/PyGe.pyi:4502 mirrors it as `-> int`. The numeric value survives via implicit enum-to-int conversion, but callers receive a plain int instead of the registered `AcGeSSIType` enum (PyRxCore/PyAcGe.cpp:2784-2788).
  Proposed fix: Change `PyGeSurfSurfInt::getType` to return `AcGe::ssiType` directly (header and body), and change pyrx/PyGe.pyi:4502 to `-> AcGeSSIType`.
- [INFO] TEST_GAP — PyRxCore/PyGeSurfSurfInt.cpp:18 (binding side) vs AI/Data/classes_without_tests.json:2098-2101 (C++/SDK side)
  Evidence: `PyGe.SurfSurfInt` is listed in AI/Data/classes_without_tests.json:2098-2101 and has no entry in AI/Data/tested_classes.json (context only; not a defect by itself).
  Proposed fix: Add a dedicated CAD test covering all three constructors, `surface1`/`surface2`/`tolerance`/`numResults`, `intCurve`/`intParamCurve`/`intPoint`, `getIntPointParams`/`getIntConfigs`/`getDimension`/`getType`, and both `set` overloads.

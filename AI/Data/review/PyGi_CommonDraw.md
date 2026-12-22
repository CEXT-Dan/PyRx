---
module: PyGi
class: CommonDraw
verdict: FINDINGS
pyi: pyrx/PyGi.pyi:205
binding: PyRxCore/PyGiCommonDraw.cpp:12
---
## Findings
- [INFO] TEST_GAP — PyRxCore/PyGiCommonDraw.cpp:12 (binding side) vs AI/Data/classes_without_tests.json:2114-2117 (C++/SDK side)
  Evidence: `PyGi` / `CommonDraw` is listed in `classes_without_tests.json:2114-2117` and has no entry in `AI/Data/tested_classes.json`; context only, not a defect by itself. The binding itself matches across layers: `no_init` at PyRxCore/PyGiCommonDraw.cpp:12 matches `pyrx/PyGi.pyi:206-210`; `regenType`/`regenAbort`/`isDragging`/`subEntityTraits` at PyRxCore/PyGiCommonDraw.cpp:13-16 forward directly (or, for `subEntityTraits`, via `std::addressof` with `autoDelete=false`) to the SDK `AcGiCommonDraw` declarations at M:\Dev\ArxSdk\ARX2027\inc\acgi.h:841-845, matching `pyrx/PyGi.pyi:224-256` (all no-argument, `bool`/`RegenType`/`SubEntityTraits` returns); `DS.ARGS` ids 12942/12945/12946/12948 map to the correct `acgicommondraw__*` doc entries in pyrx/doc_utils/resources/docstrings.json:64735-64768; static `className`/`desc` at PyRxCore/PyGiCommonDraw.cpp:17-18 return `"AcGiCommonDraw"` / `AcGiCommonDraw::desc()` (PyRxCore/PyGiCommonDraw.cpp:47-55).
  Proposed fix: Add a CAD test exercising `regenType()`/`regenAbort()`/`isDragging()`/`subEntityTraits()` (and static `className()`/`desc()`) on a `WorldDraw`/`ViewportDraw` instance obtained from a draw callback.

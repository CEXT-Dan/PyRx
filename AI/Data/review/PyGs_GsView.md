---
module: PyGs
class: GsView
verdict: FINDINGS
pyi: pyrx/PyGs.pyi:65
binding: PyRxCore/PyGsView.cpp:89
---
## Findings
- [WARNING] DEFAULT — PyRxCore/PyGsView.cpp:97 (binding side) vs PyRxCore/PyAcGs.cpp:22-24 (C++/SDK side)
  Evidence: pyi says `setView(..., projection: PyGs.ViewProjection = PyGs.ViewProjection.kParallel, /)` at pyrx/PyGs.pyi:93-102 and the `.def("setView", &PyGsView::setView2)` `DS.ARGS` at PyRxCore/PyGsView.cpp:97 repeats `projection: PyGs.ViewProjection = PyGs.ViewProjection.kParallel`, but no `kParallel` member exists in the Python `ViewProjection` enum: it binds only `"kNoMap"` to `AcGsView::Projection::kParallel` and `"kAerial"` to `AcGsView::Projection::kPerspective` at PyRxCore/PyAcGs.cpp:22-24 (mirrored at pyrx/PyGs.pyi:121-123). The SDK default is `Projection projection = kParallel` at M:\Dev\ArxSdk\ARX2027\inc\gs.h:308-313, where `kParallel` is value 0 (gs.h:234-238), i.e. the same value as Python `kNoMap`. Runtime callability of the 5-argument form is preserved by the separate `setView1` overload at PyRxCore/PyGsView.cpp:96 / PyRxCore/PyGsView.cpp:178-181 (SDK default), so this is DS.ARGS/.pyi-only drift, not a wrong runtime default.
  Proposed fix: Change the `DS.ARGS` default at PyRxCore/PyGsView.cpp:97 to `PyGs.ViewProjection.kNoMap` and regenerate pyrx/PyGs.pyi:100 to match (or, if the Python enum is renamed, rename both enum values in PyRxCore/PyAcGs.cpp:22-24 and the `.pyi` together).

- [INFO] TEST_GAP — PyRxCore/PyGsView.cpp:89 (binding side) vs AI/Data/classes_without_tests.json:2210-2213 (C++/SDK side)
  Evidence: `GsView` is listed in `classes_without_tests.json` (PyGs/GsView at lines 2210-2213) and has no entry in `tested_classes.json`; context only, not a defect by itself. The binding otherwise matches across layers: all 27 bound names at PyRxCore/PyGsView.cpp:89-118 match the `.pyi` slice at pyrx/PyGs.pyi:65-108, the wrapper declarations at PyRxCore/PyGsView.h:51-85, and the SDK `AcGsView` declarations at M:\Dev\ArxSdk\ARX2027\inc\gs.h:277-340 (including `getViewport` argument order at PyRxCore/PyGsView.cpp:160-166 vs gs.h:284-285 and the front/back clip pairs at PyRxCore/PyGsView.cpp:218-256 vs gs.h:324-332).
  Proposed fix: Add a CAD test exercising `GsView` (e.g. obtained via `GsManager`) covering `setView`/`position`/`target`/`upVector`, `setViewport`/`getViewport`, front/back clip setters and getters, and the matrix getters.

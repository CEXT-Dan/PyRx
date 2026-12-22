---
module: PyGi
class: WorldDraw
verdict: FINDINGS
pyi: pyrx/PyGi.pyi:1213
binding: PyRxCore/PyGiCommonDraw.cpp:70
---
## Findings
- [INFO] TEST_GAP — PyRxCore/PyGiCommonDraw.cpp:70 (binding side) vs AI/Data/classes_without_tests.json:2190-2193 (C++/SDK side)
  Evidence: `PyGi` / `WorldDraw` is listed in `AI/Data/classes_without_tests.json:2190-2193` and has no entry in `AI/Data/tested_classes.json`; context only, not a defect by itself. The binding itself matches across layers: `no_init` at PyRxCore/PyGiCommonDraw.cpp:70 matches `pyrx/PyGi.pyi:1214-1218`; `geometry()` at PyRxCore/PyGiCommonDraw.cpp:71 forwards via `std::addressof(impObj()->geometry())` with `autoDelete=false` (PyRxCore/PyGiCommonDraw.cpp:82-85) to the SDK `AcGiWorldDraw::geometry() const` returning `AcGiWorldGeometry&` (M:\Dev\ArxSdk\ARX2024\inc\acgi.h:866,875), matching `pyrx/PyGi.pyi:1232` (`-> WorldGeometry`); `DS.ARGS(14119)` maps to `acgiworlddraw__geometry` in pyrx/doc_utils/resources/docstrings.json:70620-70622; static `className`/`desc` at PyRxCore/PyGiCommonDraw.cpp:72-73 return `"AcGiWorldDraw"` / `AcGiWorldDraw::desc()` (PyRxCore/PyGiCommonDraw.cpp:87-95; `desc()` declared via `ACRX_DECLARE_MEMBERS` at M:\Dev\ArxSdk\ARX2024\inc\acgi.h:874 and M:\Dev\ArxSdk\ARX2024\inc\rxboiler.h:83,93-94), matching `pyrx/PyGi.pyi:1220-1231`.
  Proposed fix: Add a CAD test exercising `geometry()` (and static `className()`/`desc()`) on a `WorldDraw` instance obtained from a draw callback.

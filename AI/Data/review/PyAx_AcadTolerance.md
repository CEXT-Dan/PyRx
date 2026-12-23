---
module: PyAx
class: AcadTolerance
verdict: FINDINGS
pyi: pyrx/PyAx.pyi:6300
binding: PyRxCore/PyAcadEntity.cpp:4240
---
## Findings
- [BLOCKER] SIG_DEF_VS_CPP — PyRxCore/PyAcadEntity.cpp:4260 (binding side) vs PyRxCore/PyAcadEntity.cpp:4366 (C++/SDK side)
  Evidence: The `.def("setDimensionLineColor", ...)` doc string declares `color_index:float` at PyRxCore/PyAcadEntity.cpp:4260 and the generated stub repeats `setDimensionLineColor(self, color_index: float, /)` at pyrx/PyAx.pyi:6316, but the wrapper takes `PyAcColor val` at PyRxCore/PyAcadEntity.cpp:4366 (declared at PyRxCore/PyAcadEntity.h:1085), forwards it unchanged at PyRxCore/PyAcadEntityImpl.cpp:4375-4377, and the SDK declares `put_DimensionLineColor(ACAD_COLOR Type)` at M:\Dev\ArxSdk\ARX2027\inc-x64\acadi.h:46481-46482 — mirroring `setTextColor`/`PyAcColor`, not a float. A float call per the stub will not convert to the `AcColor` enum.
  Proposed fix: Change the `DS.ARGS` entry to `{"color: PyAx.AcColor"}` at PyRxCore/PyAcadEntity.cpp:4260 and regenerate pyrx/PyAx.pyi so `setDimensionLineColor` takes `AcColor` (as `setTextColor` does at pyrx/PyAx.pyi:6322).
- [INFO] TEST_GAP — PyRxCore/PyAcadEntity.cpp:4240 (binding side) vs AI/Data/classes_without_tests.json:350 (C++/SDK side)
  Evidence: `PyAx` / `AcadTolerance` is listed in AI/Data/classes_without_tests.json:350-353 and has no entry in AI/Data/tested_classes.json; context only, not a defect by itself.
  Proposed fix: Add a CAD test exercising the bound `AcadTolerance` getters/setters, including `setDimensionLineColor` with an `AcColor` value.

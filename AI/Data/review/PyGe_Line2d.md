---
module: PyGe
class: Line2d
verdict: FINDINGS
pyi: pyrx/PyGe.pyi:2535
binding: PyRxCore/PyGeLinearEnt2d.cpp:180
---
## Findings
- [INFO] WRAPPER_BODY — PyRxCore/PyGeLinearEnt2d.cpp:158 vs PyRxCore/PyGeLinearEnt2d.cpp:147
  Evidence: `PyGeLine2dpickle::setstate` reports `"Invalid state for LineSeg3d"` at PyRxCore/PyGeLinearEnt2d.cpp:158, a copy-paste from a sibling pickle, although the struct at PyRxCore/PyGeLinearEnt2d.cpp:147 is for `Line2d` and the state layout/order (`getStartPoint()`, `direction()` at lines 148-153, restored via `set1` at line 164) is otherwise correct.
  Proposed fix: Change the message to `"Invalid state for Line2d"`.

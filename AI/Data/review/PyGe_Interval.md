---
module: PyGe
class: Interval
verdict: FINDINGS
pyi: pyrx/PyGe.pyi:2392
binding: PyRxCore/PyGeInterval.cpp:20
---
## Findings
- [BLOCKER] SIG_PYI_VS_DEF — pyrx/PyGe.pyi:2427 (binding side) vs PyRxCore/PyGeInterval.cpp:169-174 (C++/SDK side)
  Evidence: pyi says `def getMerge(self, val: float, /) -> Interval` at pyrx/PyGe.pyi:2427 and the binding's `DS.ARGS({ "val: float" })` at PyRxCore/PyGeInterval.cpp:36 says the same, but `PyGeInterval::getMerge(const PyGeInterval& otherInterval)` at PyRxCore/PyGeInterval.h:30 forwards `otherInterval.imp` to the SDK `AcGeInterval::getMerge(const AcGeInterval& otherInterval, AcGeInterval& result) const` at M:\Dev\ArxSdk\ARX2027\inc\geintrvl.h:64. A call per the stub passes a float, which matches no overload; only an `Interval` argument works at runtime.
  Proposed fix: Change pyrx/PyGe.pyi:2427 to `def getMerge(self, val: PyGe.Interval, /) -> Interval` and `DS.ARGS` at PyRxCore/PyGeInterval.cpp:36 to `{ "val: PyGe.Interval" }`, then regenerate the pyi.
- [WARNING] DEFAULT — PyRxCore/PyGeInterval.cpp:21-23 (binding side) vs M:\Dev\ArxSdk\ARX2027\inc\geintrvl.h:35-39 (C++/SDK side)
  Evidence: The chain binds only `init<>()`, `init<double, double>()`, and `init<Adesk::Boolean, double>()` at PyRxCore/PyGeInterval.cpp:21-23 (wrapper ctors at PyRxCore/PyGeInterval.h:11-13), but the SDK declares `AcGeInterval(double tol = 1.e-12)`, `AcGeInterval(double lower, double upper, double tol = 1.e-12)`, and `AcGeInterval(Adesk::Boolean boundedBelow, double bound, double tol = 1.e-12)` at M:\Dev\ArxSdk\ARX2027\inc\geintrvl.h:35-39. No 1-argument tolerance or 3-argument constructor is bound, so an explicit construction tolerance is unreachable from Python (only `setTolerance` after construction works).
  Proposed fix: Add `PyGeInterval(double tol)`, `PyGeInterval(double, double, double)`, and `PyGeInterval(Adesk::Boolean, double, double)` wrapper ctors forwarding `tol` to `imp`, bind them with `init<double>()`, `init<double, double, double>()`, and `init<Adesk::Boolean, double, double>()`, and add matching `tol` overloads to pyrx/PyGe.pyi.
- [WARNING] SIG_PYI_VS_DEF — pyrx/PyGe.pyi:2408 (binding side) vs PyRxCore/PyGeInterval.h:13 (C++/SDK side)
  Evidence: pyi names the bool constructor's parameters `bounded: bool, upper: float` at pyrx/PyGe.pyi:2408 (and `set` at pyrx/PyGe.pyi:2451), and the `DS.CTOR`/`setOverloads` doc strings repeat `bounded:bool, upper: float` at PyRxCore/PyGeInterval.cpp:12 and PyRxCore/PyGeInterval.cpp:17, but the wrapper takes `PyGeInterval(Adesk::Boolean boundedBelow, double bound)` at PyRxCore/PyGeInterval.h:13 and the SDK takes `AcGeInterval(Adesk::Boolean boundedBelow, double bound, double tol = 1.e-12)` at M:\Dev\ArxSdk\ARX2027\inc\geintrvl.h:38-39. The second parameter is `bound`, not unconditionally `upper`: when `boundedBelow` is true it is the lower bound. Arity and types are correct and the parameters are positional-only, so this is a naming drift only.
  Proposed fix: Rename the parameters to `boundedBelow: bool, bound: float` in the pyi `__init__` and `set` overloads and in the `DS.CTOR`/`setOverloads` strings at PyRxCore/PyGeInterval.cpp:12 and PyRxCore/PyGeInterval.cpp:17.

---
module: PyBrxBim
class: BimHatchPattern
verdict: FINDINGS
pyi: pyrx/PyBrxBim.pyi:447
binding: PyRxCore/PyBrxBimObject.cpp:1621
---
## Findings
- [BLOCKER] DEFAULT — PyRxCore/PyBrxBimObject.cpp:1623 (binding side) vs M:\Dev\ArxSdk\BRXSDK_PYRX_V27_1_05\inc\BrxSpecific\bim\BuildingElements.h:846 (C++/SDK side)
  Evidence: pyrx/PyBrxBim.pyi:451-453 declares `__init__(scaleOrSpacing, angle=0.0, cross=False)` and the `DS.CTOR` text at PyRxCore/PyBrxBimObject.cpp:1617 repeats those defaults, but `init<double, double, bool>()` at PyRxCore/PyBrxBimObject.cpp:1623 supplies no `arg()` defaults and the wrapper constructor at PyRxCore/PyBrxBimObject.h:364 / PyRxCore/PyBrxBimObject.cpp:1634-1635 requires all three arguments; the SDK `HatchPattern(double, double angle = 0.0, bool cross = false)` at BuildingElements.h:846 has the defaults. 1- and 2-argument calls fail at runtime despite the stub.
  Proposed fix: add `arg("angle") = 0.0` and `arg("cross") = false` to the `init<>` (and matching defaults to the wrapper declaration), or bind shorter `init<>` overloads forwarding the SDK defaults.
- [BLOCKER] DEFAULT — PyRxCore/PyBrxBimObject.cpp:1624 (binding side) vs M:\Dev\ArxSdk\BRXSDK_PYRX_V27_1_05\inc\BrxSpecific\bim\BuildingElements.h:850 (C++/SDK side)
  Evidence: pyrx/PyBrxBim.pyi:455-462 declares `__init__(hType, name, scaleOrSpacing=1.0, angle=0.0)` and the `DS.CTOR` text at PyRxCore/PyBrxBimObject.cpp:1618 repeats those defaults, but `init<BrxBimMaterial::EHatchType, const std::string&, double, double>(DS.CTOR(ctor))` at PyRxCore/PyBrxBimObject.cpp:1624 supplies no `arg()` defaults and the wrapper constructor at PyRxCore/PyBrxBimObject.h:365 / PyRxCore/PyBrxBimObject.cpp:1639-1640 requires all four arguments; the SDK `HatchPattern(EHatchType, const ACHAR*, double scaleOrSpacing = 1.0, double angle = 0.0)` at BuildingElements.h:850 has the defaults. Argument order, enum type, and `AsWStr(name)` conversion in the body are otherwise correct. 2- and 3-argument calls fail at runtime despite the stub.
  Proposed fix: add `arg("scaleOrSpacing") = 1.0` and `arg("angle") = 0.0` to the `init<>` (and matching defaults to the wrapper declaration), or bind shorter `init<>` overloads forwarding the SDK defaults.
- [INFO] TEST_GAP — PyRxCore/PyBrxBimObject.cpp:1621 (binding side) vs AI/Data/classes_without_tests.json:598-601 (C++/SDK side)
  Evidence: `BimHatchPattern` is listed in `classes_without_tests.json`; no CAD test covers this class, including the default-argument defects above.
  Proposed fix: add a CAD test exercising the 1-, 2-, and 3-argument forms of both parametrized constructors.

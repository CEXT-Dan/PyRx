---
module: PyGe
class: Position3d
verdict: FINDINGS
pyi: pyrx/PyGe.pyi:4155
binding: PyRxCore/PyGePointEnt3d.cpp:581
---
## Findings
- [BLOCKER] WRAPPER_BODY — PyRxCore/PyGePointEnt3d.cpp:608-611 (binding side) vs M:\Dev\ArxSdk\ARX2026\inc\gepos3d.h:30 (C++/SDK side)
  Evidence: pyi says `__init__(self, x: float, y: float, z: float, /)` at pyrx/PyGe.pyi:4166-4169 and the binding `init<double, double, double>` at PyRxCore/PyGePointEnt3d.cpp:584 declares three distinct doubles, but the wrapper body constructs `new AcGePosition3d(x, y, x)` at PyRxCore/PyGePointEnt3d.cpp:609, discarding `z` and passing `x` as the third argument. The SDK constructor is `AcGePosition3d(double x, double y, double z)` at M:\Dev\ArxSdk\ARX2026\inc\gepos3d.h:30, and the wrapper declaration at PyRxCore/PyGePointEnt3d.h:126 also takes `(double x, double y, double z)`.
  Proposed fix: Change PyRxCore/PyGePointEnt3d.cpp:609 to `new AcGePosition3d(x, y, z)`.
- [BLOCKER] WRAPPER_BODY — PyRxCore/PyGePointEnt3d.cpp:622-629 (binding side) vs M:\Dev\ArxSdk\ARX2026\inc\gepos3d.h:36 (C++/SDK side)
  Evidence: pyi says `set(self, x: float, y: float, z: float, /)` at pyrx/PyGe.pyi:4185-4186 and the binding `set2` at PyRxCore/PyGePointEnt3d.cpp:586 (with `setOverloads` listing `x, y, z` at PyRxCore/PyGePointEnt3d.cpp:576-578) declares three distinct doubles, but the wrapper body calls `impObj()->set(x, y, x)` at PyRxCore/PyGePointEnt3d.cpp:627, discarding `z` and passing `x` as the third argument. The SDK overload is `set(double x, double y, double z)` at M:\Dev\ArxSdk\ARX2026\inc\gepos3d.h:36, and the wrapper declaration at PyRxCore/PyGePointEnt3d.h:131 also takes `(double x, double y, double z)`.
  Proposed fix: Change PyRxCore/PyGePointEnt3d.cpp:627 to `impObj()->set(x, y, z)`.
- [INFO] TEST_GAP — PyRxCore/PyGePointEnt3d.cpp:581 (binding side) vs AI/Data/classes_without_tests.json:2074-2077 (C++/SDK side)
  Evidence: `Position3d` is listed in `classes_without_tests.json` and has no entry in `tested_classes.json`; context only, not a defect by itself.
  Proposed fix: Add a CAD test covering the `(x, y, z)` constructor and `set(x, y, z)` with distinct `x`/`y`/`z` values, which would have caught the two `x`-for-`z` substitutions above.

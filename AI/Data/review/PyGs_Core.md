---
module: PyGs
class: Core
verdict: FINDINGS
pyi: pyrx/PyGs.pyi:15
binding: PyRxCore/GsCore.cpp:221
---
## Findings
- [WARNING] SIG_PYI_VS_DEF — pyrx/PyGs.pyi:39 (binding side) vs PyRxCore/GsCore.h:79 (C++/SDK side)
  Evidence: pyi says `view: PyGs.View` and the `.def` at PyRxCore/GsCore.cpp:224 says `"view : PyGs.View"`, but no `View` class exists in pyrx/PyGs.pyi (only `GsView` at pyrx/PyGs.pyi:65); C++ declares `getViewParameters(int vpNum, PyGsView& view)` and the body at PyRxCore/GsCore.cpp:258-261 passes `view.impObj()` to `acgsGetViewParameters` (M:\Dev\ArxSdk\ARX2028\inc\acgs.h:154).
  Proposed fix: Change `PyGs.View` to `PyGs.GsView` in pyrx/PyGs.pyi:39 and in the `DS.SARGS` at PyRxCore/GsCore.cpp:224.
- [WARNING] SIG_PYI_VS_DEF — pyrx/PyGs.pyi:41-43 (binding side) vs PyRxCore/GsCore.h:80-81 (C++/SDK side)
  Evidence: pyi says `view: PyGs.View` and the `.def` at PyRxCore/GsCore.cpp:227-228 says `"view : PyGs.View"`, but no `View` class exists in pyrx/PyGs.pyi (only `GsView` at pyrx/PyGs.pyi:65); C++ declares `setViewParameters1`/`setViewParameters2` taking `const PyGsView& obj`, and the bodies at PyRxCore/GsCore.cpp:263-271 pass `obj.impObj()` to `acgsSetViewParameters` (M:\Dev\ArxSdk\ARX2028\inc\acgs.h:151-153).
  Proposed fix: Change `PyGs.View` to `PyGs.GsView` in pyrx/PyGs.pyi:41-43 and in the `DS.SARGS` at PyRxCore/GsCore.cpp:227-228.
- [WARNING] DEFAULT — PyRxCore/GsCore.cpp:227-228 (binding side) vs PyRxCore/GsCore.h:81 (C++/SDK side)
  Evidence: The `DS.SARGS` for `setViewParameters2` claims `"bSync: bool=False"`, but the `.def` at PyRxCore/GsCore.cpp:227-228 has no `arg("bSync") = false` (unlike `getBlockImage2`/`getBlockImages`, which set `arg()` defaults at PyRxCore/GsCore.cpp:233,236). `GsCore.h:81` declares all five `setViewParameters2` parameters required, whereas the SDK `acgsSetViewParameters` defaults `bSyncRequired = false` (M:\Dev\ArxSdk\ARX2028\inc\acgs.h:151-153). A 4-arg call currently works only because the undocumented `setViewParameters1` overload at PyRxCore/GsCore.cpp:226 / PyRxCore/GsCore.h:80 covers it.
  Proposed fix: Add `arg("bSync") = false` to the `setViewParameters2` `.def` at PyRxCore/GsCore.cpp:227-228 (and give `setViewParameters1` a `DS.SARGS`), or drop `=False` from its `DS.SARGS`.
- [INFO] SIG_DEF_VS_CPP — PyRxCore/GsCore.cpp:238 (binding side) vs PyRxCore/GsCore.h:87 (C++/SDK side)
  Evidence: pyi:19, the `DS.SARGS` at PyRxCore/GsCore.cpp:238 and the definition at PyRxCore/GsCore.cpp:332 all name the third parameter `originBottom`, but the declaration at PyRxCore/GsCore.h:87 names it `originTop` (matching the SDK `originTop` at M:\Dev\ArxSdk\ARX2028\inc\acgs.h:94-96). No runtime effect: the body correctly converts with `originBottom + imageHeight` at PyRxCore/GsCore.cpp:404-407 before calling `acgsDisplayImage`.
  Proposed fix: Rename the parameter in PyRxCore/GsCore.h:87 from `originTop` to `originBottom` for consistency.
- [INFO] TEST_GAP — PyRxCore/GsCore.cpp:221 (binding side) vs AI/Data/classes_without_tests.json:2199-2200 (C++/SDK side)
  Evidence: `PyGs.Core` is listed in `classes_without_tests.json` at AI/Data/classes_without_tests.json:2199-2200 and has no entry in `tested_classes.json`; the only existing test file, tests/test_core/test_PyGs/test_GsCore.py:9-28, covers only `getBlockImage` and `getBlockImages`, leaving `getCurrentAcGsView`, `getCurrent3DAcGsView`, `getViewParameters`, `setViewParameters`, `displayImage`, and `slideToWxImage` untested. Context only, not a defect by itself.
  Proposed fix: Add CAD tests for the six untested static methods bound at PyRxCore/GsCore.cpp:222-240.

---
module: PyGi
class: SubEntityTraits
verdict: FINDINGS
pyi: pyrx/PyGi.pyi:928
binding: PyRxCore/PyGiSubEntityTraits.cpp:13
---
## Findings
- [WARNING] MISSING_BINDING — PyRxCore/PyGiSubEntityTraits.cpp:53-66 (binding side) vs M:\Dev\ArxSdk\ARX2027\inc\acgi.h:1046 (C++/SDK side)
  Evidence: The `DrawFlags` enum registration in `makePyGiSubEntityTraitsWrapper()` binds `kNoDrawFlags` then `kDrawHatchGroup` (PyRxCore/PyGiSubEntityTraits.cpp:54-55), skipping the SDK value `kDrawBackfaces = 1` at M:\Dev\ArxSdk\ARX2027\inc\acgi.h:1046 (also present in the latest BRX SDK at BRXSDK_PYRX_V27_1_05/inc/AcGi/AcGiSubEntityTraits.h:22). The generated `pyrx/PyGi.pyi:263-277` likewise has no `kDrawBackfaces`. All bound values use the SDK constants directly, so only this member is missing.
  Proposed fix: Add `.value("kDrawBackfaces", AcGiSubEntityTraits::DrawFlags::kDrawBackfaces)` between `kNoDrawFlags` and `kDrawHatchGroup` at PyRxCore/PyGiSubEntityTraits.cpp:54-55, then regenerate `pyrx/PyGi.pyi`.
- [WARNING] SIG_DEF_VS_CPP — PyRxCore/PyGiSubEntityTraits.cpp:79 (binding side) vs M:\Dev\ArxSdk\ARX2027\inc\acgi.h:1117 (C++/SDK side)
  Evidence: The `ShadowFlags` enum registration binds the value 0 as `.value("kNoDrawFlags", AcGiSubEntityTraits::ShadowFlags::kShadowsCastAndReceive)` at PyRxCore/PyGiSubEntityTraits.cpp:79, but the SDK member is named `kShadowsCastAndReceive = 0x00` at M:\Dev\ArxSdk\ARX2027\inc\acgi.h:1117 (the `kNoDrawFlags` name belongs to `DrawFlags` at acgi.h:1037, bound correctly at PyRxCore/PyGiSubEntityTraits.cpp:54). The generated `pyrx/PyGi.pyi:923` repeats the wrong name `kNoDrawFlags`; the bound value itself is correct.
  Proposed fix: Rename the string at PyRxCore/PyGiSubEntityTraits.cpp:79 to `"kShadowsCastAndReceive"` (keeping the SDK constant), then regenerate `pyrx/PyGi.pyi`.
- [WARNING] MISSING_BINDING — PyRxCore/PyGiSubEntityTraits.cpp:13-51 (binding side) vs M:\Dev\ArxSdk\ARX2027\inc\acgi.h:1145,1151,1167,1173,1175-1177 (C++/SDK side)
  Evidence: The `class_<PyGiSubEntityTraits>` chain at PyRxCore/PyGiSubEntityTraits.cpp:13-51, the wrapper declaration at PyRxCore/PyGiSubEntityTraits.h:18-53, and `pyrx/PyGi.pyi:928-981` bind every other SDK trait method but none of `setMapper(const AcGiMapper*)` (acgi.h:1145), `setFill(const AcGiFill*)` (acgi.h:1151), `mapper() const` (acgi.h:1167), `fill() const` (acgi.h:1173), or `pushMarkerOverride(bool, const Adesk::LongPtr)` / `popMarkerOverride()` / `clearMarkerOverride()` (acgi.h:1175-1177). `PyGiMapper` with `impObj()` already exists at PyRxCore/PyGiParameter.h:62-74, but no `AcGiFill` wrapper exists anywhere in `PyRxCore`.
  Proposed fix: Add `PyGiSubEntityTraits` wrappers forwarding to `impObj()->setMapper` / `mapper` (returning a non-owning `PyGiMapper` for the `const AcGiMapper*`), to `pushMarkerOverride` / `popMarkerOverride` / `clearMarkerOverride`, and — after adding an `AcGiFill` wrapper — to `setFill` / `fill`; bind them in the chain at PyRxCore/PyGiSubEntityTraits.cpp:13-51, then regenerate `pyrx/PyGi.pyi`.
- [INFO] TEST_GAP — PyRxCore/PyGiSubEntityTraits.cpp:13 (binding side) vs AI/Data/classes_without_tests.json:2166-2169 (C++/SDK side)
  Evidence: `PyGi` / `SubEntityTraits` is listed in AI/Data/classes_without_tests.json:2166-2169 and has no entry in AI/Data/tested_classes.json; context only, not a defect by itself. The bound methods themselves match across layers: the `no_init` chain at PyRxCore/PyGiSubEntityTraits.cpp:13-51 matches the raising `__init__` at pyrx/PyGi.pyi:929-933, the setters/getters forward directly (or via `PyDbObjectId` / `PyThrowBadEs` for `setDrawFlags`/`setShadowFlags`) to the SDK declarations at M:\Dev\ArxSdk\ARX2027\inc\acgi.h:1131-1172, and `DS.ARGS` names match the pyi parameters.
  Proposed fix: Add a CAD test exercising the setters and getters (and static `className()`/`desc()`) on a `SubEntityTraits` instance obtained via `DrawableTraits` or `CommonDraw.subEntityTraits()`, since the class is non-instantiable from Python.

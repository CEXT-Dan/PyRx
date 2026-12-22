---
module: PyPl
class: DSDData
verdict: FINDINGS
pyi: pyrx/PyPl.pyi:129
binding: PyRxCore/PyPlObject.cpp:199
---
## Findings
- [WARNING] OVERLOAD — PyRxCore/PyPlObject.cpp:216 (binding side) vs pyrx/PyPl.pyi:198 (C++/SDK side)
  Evidence: The `.def` chain binds two `setUnrecognizedData` overloads: `setUnrecognizedData1` with `sectionName:str, sectionData:str` at PyRxCore/PyPlObject.cpp:215 and `setUnrecognizedData2` with `sectionName:list[str], sectionData:list[str]` at PyRxCore/PyPlObject.cpp:216. The wrapper `setUnrecognizedData2` at PyRxCore/PyPlObject.cpp:392-399 forwards two `boost::python::list` arguments via `PyListToAcStringArray` to the SDK `setUnrecognizedData(const AcStringArray&, const AcStringArray&)` at M:\Dev\ArxSdk\ARX2026\inc\AcPlDSDData.h:81-83. The `.pyi` slice declares only the single `(str, str)` overload at pyrx/PyPl.pyi:198, with no `@overload` for the `list[str]` form.
  Proposed fix: Add a second `@overload def setUnrecognizedData(self, sectionName: list[str], sectionData: list[str], /) -> None: ...` to pyrx/PyPl.pyi:198 (regenerate the stub if possible), and rename the `DS.ARGS` parameters at PyRxCore/PyPlObject.cpp:216 to `sectionArray`/`dataArray` to match the wrapper at PyRxCore/PyPlObject.cpp:392.
- [WARNING] MISSING_BINDING — PyRxCore/PyPlObject.h:85 (binding side) vs PyRxCore/PyPlObject.cpp:199 (C++/SDK side)
  Evidence: `PyPlDSDData::DSDEntryAt(int idx)` is declared at PyRxCore/PyPlObject.h:85 and implemented at PyRxCore/PyPlObject.cpp:343-345, forwarding to the SDK `AcPlDSDEntry& DSDEntryAt(int idx)` at M:\Dev\ArxSdk\ARX2026\inc\AcPlDSDData.h:63 (also declared at M:\Dev\ArxSdk\BRXSDK_PYRX_V27_1_05\inc\AcPl\AcPlDSDData.h:22). No `.def("DSDEntryAt", ...)` appears in the `class_<PyPlDSDData>` chain at PyRxCore/PyPlObject.cpp:199-257 and no `DSDEntryAt` entry appears in the `.pyi` slice at pyrx/PyPl.pyi:129-202, so the wrapper is dead code.
  Proposed fix: Bind it in the chain, e.g. `.def("DSDEntryAt", &PyPlDSDData::DSDEntryAt, DS.ARGS({ "idx: int" }))` after PyRxCore/PyPlObject.cpp:209, and add `def DSDEntryAt(self, idx: int, /) -> PyPl.DSDEntry: ...` to pyrx/PyPl.pyi; or delete the unbound declaration/definition if the method is intentionally not exposed.
- [WARNING] SIG_PYI_VS_DEF — pyrx/PyPl.pyi:154 (binding side) vs PyRxCore/PyPlObject.cpp:368-384 (C++/SDK side)
  Evidence: The `.pyi` declares `getUnrecognizedData(self, /) -> tuple` at pyrx/PyPl.pyi:154 and the `.def` at PyRxCore/PyPlObject.cpp:214 uses empty `DS.ARGS()`. The wrapper at PyRxCore/PyPlObject.cpp:368-384 always returns `boost::python::make_tuple(sectionArray, dataArray)`, two `boost::python::list` objects built from `wstr_to_utf8` conversions of the `AcStringArray` out-parameters of the SDK `getUnrecognizedData(AcStringArray&, AcStringArray&) const` at M:\Dev\ArxSdk\ARX2026\inc\AcPlDSDData.h:84-86.
  Proposed fix: Change pyrx/PyPl.pyi:154 to `def getUnrecognizedData(self, /) -> tuple[list[str], list[str]]: ...`.
- [INFO] TEST_GAP — PyRxCore/PyPlObject.cpp:199 (binding side) vs AI/Data/classes_without_tests.json:2222-2225 (C++/SDK side)
  Evidence: `PyPl` / `DSDData` is listed in AI/Data/classes_without_tests.json:2222-2225 and has no entry in AI/Data/tested_classes.json; no CAD test covers the binding chain at PyRxCore/PyPlObject.cpp:199-257. Context only, not a defect by itself.
  Proposed fix: Add a CAD test exercising the getters/setters, both `setUnrecognizedData` overloads, `getDSDEntries`/`setDSDEntries`, and `get3dDwfOptions`/`set3dDwfOptions`.

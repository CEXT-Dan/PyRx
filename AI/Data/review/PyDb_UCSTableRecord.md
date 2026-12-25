---
module: PyDb
class: UCSTableRecord
verdict: FINDINGS
pyi: pyrx/PyDb.pyi:33016
binding: PyRxCore/PyDbSymbolTableRecord.cpp:4025
---
## Findings
- [BLOCKER] WRAPPER_BODY — PyRxCore/PyDbSymbolTableRecord.cpp:4035 (binding side) vs M:\Dev\ArxSdk\ARX2026\inc\dbsymtb.h:763 (C++/SDK side)
  Evidence: `.def("setYAxis", &PyDbUCSTableRecord::setYAxis, ...)` at PyRxCore/PyDbSymbolTableRecord.cpp:4035 binds `setYAxis` (pyi at pyrx/PyDb.pyi:33094-33099, header at PyRxCore/PyDbSymbolTableRecord.h:729), but the wrapper body at PyRxCore/PyDbSymbolTableRecord.cpp:4095-4097 calls `impObj()->setXAxis(yAxis)` instead of the SDK `void setYAxis(const AcGeVector3d& yAxis)` at M:\Dev\ArxSdk\ARX2026\inc\dbsymtb.h:763 (cf. `setXAxis` at M:\Dev\ArxSdk\ARX2026\inc\dbsymtb.h:760, correctly called by the sibling wrapper at PyRxCore/PyDbSymbolTableRecord.cpp:4085-4087). Calling `setYAxis` therefore overwrites the X axis and leaves the Y axis unchanged.
  Proposed fix: Change PyRxCore/PyDbSymbolTableRecord.cpp:4097 to `return impObj()->setYAxis(yAxis);`.
- [INFO] TEST_GAP — PyRxCore/PyDbSymbolTableRecord.cpp:4025 (binding side) vs AI/Data/classes_without_tests.json:1770-1773 (C++/SDK side)
  Evidence: `PyDb.UCSTableRecord` is listed in AI/Data/classes_without_tests.json:1770-1773 and has no entry in AI/Data/tested_classes.json; context only, not a defect by itself. Apart from the `setYAxis` body above, the four `init` overloads at PyRxCore/PyDbSymbolTableRecord.cpp:4026-4029 match the constructors at PyRxCore/PyDbSymbolTableRecord.cpp:4045-4068, the header at PyRxCore/PyDbSymbolTableRecord.h:718-722, and the concrete `__init__` overloads at pyrx/PyDb.pyi:33018-33043 (the `*args` overload at pyrx/PyDb.pyi:33046 is the generated fallback); the remaining bindings at PyRxCore/PyDbSymbolTableRecord.cpp:4030-4041 match the pyi signatures at pyrx/PyDb.pyi:33069-33117 and the wrapper declarations at PyRxCore/PyDbSymbolTableRecord.h:724-736, and their bodies at PyRxCore/PyDbSymbolTableRecord.cpp:4070-4136 call the corresponding SDK methods at M:\Dev\ArxSdk\ARX2026\inc\dbsymtb.h:756-767 (including `PyThrowBadEs` for the `Acad::ErrorStatus`-returning `setUcsBaseOrigin`); the inherited `__reduce__` at pyrx/PyDb.pyi:33052 is not shadowed in this chain (cf. `SymbolTableRecord.__reduce__` at pyrx/PyDb.pyi:29489).
  Proposed fix: Add a dedicated CAD test for `UCSTableRecord` covering construction by id/mode/erased and the `origin`/`xAxis`/`yAxis` setters and getters.

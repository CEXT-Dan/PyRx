---
module: PyDb
class: RasterImageDefReactor
verdict: FINDINGS
pyi: pyrx/PyDb.pyi:25323
binding: PyRxCore/PyDbImage.cpp:322
---
## Findings
- [INFO] TEST_GAP — PyRxCore/PyDbImage.cpp:322 (binding side) vs AI/Data/classes_without_tests.json:1623 (C++/SDK side)
  Evidence: No test covers this class; AI/Data/classes_without_tests.json:1623-1624 lists `PyDb` / `RasterImageDefReactor` and it has no entry in AI/Data/tested_classes.json, while the binding chain is at PyRxCore/PyDbImage.cpp:322. The binding itself matches across layers: `init<>()`, `init<const PyDbObjectId&>()`, and `init<const PyDbObjectId&, AcDb::OpenMode>` at PyRxCore/PyDbImage.cpp:323-325 match the three concrete `__init__` overloads at pyrx/PyDb.pyi:25324-25358 and the constructors at PyRxCore/PyDbImage.h:85-88; static `setEnable` at PyRxCore/PyDbImage.cpp:326 matches pyrx/PyDb.pyi:25389-25390, PyRxCore/PyDbImage.h:91, the forwarding body at PyRxCore/PyDbImage.cpp:354-357, and SDK `static void setEnable(Adesk::Boolean enable)` at M:\Dev\ArxSdk\ARX2028\inc\imgdef.h:346; `className`, `desc`, `cloneFrom`, and `cast` at PyRxCore/PyDbImage.cpp:327-330 match pyrx/PyDb.pyi:25373-25378, PyRxCore/PyDbImage.h:93-96, and their bodies at PyRxCore/PyDbImage.cpp:359-377, which use the correct `AcDbRasterImageDefReactor` receiver, template arguments, and return value.
  Proposed fix: Add a CAD test exercising the three constructors, `setEnable`, `className`, `desc`, `cloneFrom`, and `cast`; context only, not a defect by itself.

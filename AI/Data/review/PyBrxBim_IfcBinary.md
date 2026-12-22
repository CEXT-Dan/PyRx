---
module: PyBrxBim
class: IfcBinary
verdict: FINDINGS
pyi: pyrx/PyBrxBim.pyi:932
binding: PyRxCore/PyBrxIFC.cpp:163
---
## Findings
- [INFO] TEST_GAP — PyRxCore/PyBrxIFC.cpp:163 (binding side) vs AI/Data/classes_without_tests.json:662-665 (C++/SDK side)
  Evidence: `IfcBinary` is listed in AI/Data/classes_without_tests.json:662-665 and has no entry in AI/Data/tested_classes.json; context only, not a defect by itself. The binding itself matches across layers: the `class_<PyIfcBinary>` chain at PyRxCore/PyBrxIFC.cpp:163-172 (no explicit `init<>`/`no_init`, so the default constructor applies) matches pyrx/PyBrxBim.pyi:932-943 (`__init__`, generated `__reduce__`, static `className`, `clear`, `getBit`, `getEncodedString`, `isEmpty`, `numBits`, `reset`, `resize`), the declarations at PyRxCore/PyBrxIFC.h:71-84, and the wrapper bodies at PyRxCore/PyBrxIFC.cpp:175-228 forwarding with correct receiver, argument, and return to the SDK `Ice::IfcApi::Binary` at M:\Dev\ArxSdk\BRXSDK_PYRX_V27_1_05\inc\BrxSpecific\bim\ifc\IfcApi.h:115-135 (`getEncodedString`/`reset(const char*)`/`numBits`/`getBit(size_t)`/`isEmpty`/`resize(size_t)`/`clear`); `className` returns `"IfcBinary"` at PyRxCore/PyBrxIFC.cpp:225-228. The `DS.ARGS` argument names `val: str`/`val: int` at PyRxCore/PyBrxIFC.cpp:165,167,169 match pyrx/PyBrxBim.pyi:938,942,943.
  Proposed fix: Add a CAD test exercising `IfcBinary` construction, `reset`/`getEncodedString`, `numBits`/`getBit`, `resize`, `isEmpty`, `clear`, and static `className` at PyRxCore/PyBrxIFC.cpp:163-172.
- [INFO] SIG_PYI_VS_DEF — PyRxCore/PyBrxIFC.cpp:164 (binding side) vs PyRxCore/PyBrxIFC.cpp:166-171 (C++/SDK side)
  Evidence: `.def("getEncodedString", &PyIfcBinary::getEncodedString)` at PyRxCore/PyBrxIFC.cpp:164 supplies no doc-string argument, unlike every other binding in the same chain (`DS.ARGS()`/`DS.ARGS({...})`/`DS.SARGS()` at PyRxCore/PyBrxIFC.cpp:165-171). `DS.ARGS()` generates the `![(self)]!<[{-1}]` doc marker at PyRxCore/PyDocString.cpp:9-16, so `getEncodedString` lacks that marker while its signature itself matches pyrx/PyBrxBim.pyi:939 and the wrapper at PyRxCore/PyBrxIFC.cpp:190-193.
  Proposed fix: Change PyRxCore/PyBrxIFC.cpp:164 to `.def("getEncodedString", &PyIfcBinary::getEncodedString, DS.ARGS())`.

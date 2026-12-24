---
module: PyDb
class: Hyperlink
verdict: FINDINGS
pyi: pyrx/PyDb.pyi:18495
binding: PyRxCore/PyDbHyperlink.cpp:13
---
## Findings
- [INFO] TEST_GAP — PyRxCore/PyDbHyperlink.cpp:13 (binding side) vs AI/Data/classes_without_tests.json:1394-1397 (test inventory side)
  Evidence: `PyDb.Hyperlink` is listed in `AI/Data/classes_without_tests.json:1394-1397` and has no entry in `AI/Data/tested_classes.json`; context only, not a defect by itself. The binding itself matches across layers: `no_init` at PyRxCore/PyDbHyperlink.cpp:13 matches the non-instantiable `__init__` at pyrx/PyDb.pyi:18496-18500; all 12 `.def`s at PyRxCore/PyDbHyperlink.cpp:14-25 match pyrx/PyDb.pyi:18502-18514 as a set (`name`, `setName(val: str)`, `description`, `setDescription(val: str)`, `subLocation`, `setSubLocation(val: str)`, `getDisplayString`, `isOutermostContainer`, `getNestedLevel`, `flags`, `setFlags(val: int)`, static `className`), with setter `DS.ARGS({ "val: str" })` / `DS.ARGS({ "val: int" })` matching the pyi parameter name and type, and the declarations at PyRxCore/PyDbHyperlink.h:18-29; the wrapper bodies at PyRxCore/PyDbHyperlink.cpp:34-92 forward each method to the same-named `AcDbHyperlink` member (string getters via `wstr_to_utf8`, string setters via `utf8_to_wstr(...).c_str()`, `flags`/`setFlags` via `Adesk::Int32`), matching the SDK declarations at M:\Dev\ArxSdk\ARX2028\inc\achapi.h:38-65 (also M:\Dev\ArxSdk\BRXSDK_PYRX_V27_1_05\inc\AcDb\AcDbHyperlink.h:22-32, where `flags`/`setFlags` use `long`). `__reduce__` at pyrx/PyDb.pyi:18501 is a generated stub entry, not shadowed by this class's own chain.
  Proposed fix: Add a CAD test exercising `name`/`setName`, `description`/`setDescription`, `subLocation`/`setSubLocation`, `getDisplayString`, `isOutermostContainer`, `getNestedLevel`, `flags`/`setFlags`, and static `className()` via a `HyperlinkCollection`.

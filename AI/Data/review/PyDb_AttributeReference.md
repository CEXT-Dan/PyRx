---
module: PyDb
class: AttributeReference
verdict: FINDINGS
pyi: pyrx/PyDb.pyi:3761
binding: PyRxCore/PyDbMText.cpp:1327
---
## Findings
- [BLOCKER] WRAPPER_BODY — PyRxCore/PyDbMText.cpp:1340 vs M:\Dev\ArxSdk\ARX2027\inc\dbents.h:328
  Evidence: pyi says `fieldLength(self, /) -> int` (pyrx/PyDb.pyi:3798) and the `.def` at PyRxCore/PyDbMText.cpp:1340 binds `PyDbAttribute::fieldLength`, declared as `Adesk::UInt16 fieldLength() const` at PyRxCore/PyDbMText.h:214. The wrapper at PyRxCore/PyDbMText.cpp:1424-1427 instead returns `impObj()->isPreset()` — the `Adesk::Boolean` getter at M:\Dev\ArxSdk\ARX2027\inc\dbents.h:326 — rather than `impObj()->fieldLength()` (`Adesk::UInt16`, M:\Dev\ArxSdk\ARX2027\inc\dbents.h:328), so it returns 0/1 (preset flag) instead of the field length. The sibling `PyDbAttributeDefinition::fieldLength()` at PyRxCore/PyDbMText.cpp:1217-1219 correctly calls `impObj()->fieldLength()`.
  Proposed fix: Change PyRxCore/PyDbMText.cpp:1426 to `return impObj()->fieldLength();`.

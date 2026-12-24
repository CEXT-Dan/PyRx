---
module: PyDb
class: SectionSymbol
verdict: FINDINGS
pyi: pyrx/PyDb.pyi:26338
binding: PyRxCore/PyDbViewSymbol.cpp:500
---
## Findings
- [WARNING] OVERLOAD — PyRxCore/PyDbViewSymbol.cpp:515-516 (binding side) vs pyrx/PyDb.pyi:26378 (C++/SDK side)
  Evidence: The binding registers two `setSectionPoints` overloads — `setSectionPoints1(pts)` at PyRxCore/PyDbViewSymbol.cpp:515 and `setSectionPoints2(pts, bulges)` at PyRxCore/PyDbViewSymbol.cpp:516 (declarations at PyRxCore/PyDbViewSymbol.h:130-131, bodies at PyRxCore/PyDbViewSymbol.cpp:624-640 forwarding to the SDK overloads `setSectionPoints(const AcGePoint3dArray&)` and `setSectionPoints(const AcGePoint3dArray&, const AcGeDoubleArray&)` at M:\Dev\ArxSdk\ARX2028\inc\dbSectionSymbol.h:50-51) — but the `.pyi` declares only the single 1-argument form `setSectionPoints(self, pts: list[PyGe.Point3d], /)` at pyrx/PyDb.pyi:26378. The 2-argument call works at runtime but is invisible to type checkers.
  Proposed fix: Add a second `@overload` `setSectionPoints(self, pts: list[PyGe.Point3d], bulges: list[float], /) -> None: ...` at pyrx/PyDb.pyi:26378 (regenerate the stub from the binary).
- [WARNING] OVERLOAD — PyRxCore/PyDbViewSymbol.cpp:525-526 (binding side) vs pyrx/PyDb.pyi:26370 (C++/SDK side)
  Evidence: The binding registers two `resetLabelOffsets` overloads — `resetLabelOffsets1()` at PyRxCore/PyDbViewSymbol.cpp:525 and `resetLabelOffsets2(allOffsets: bool)` at PyRxCore/PyDbViewSymbol.cpp:526 (declarations at PyRxCore/PyDbViewSymbol.h:140-141, bodies at PyRxCore/PyDbViewSymbol.cpp:714-730 forwarding to `resetLabelOffsets()` and `resetLabelOffsets(bool allOffsets = true)` at M:\Dev\ArxSdk\ARX2028\inc\dbSectionSymbol.h:60) — but the `.pyi` declares only the no-argument form `resetLabelOffsets(self, /)` at pyrx/PyDb.pyi:26370. The `allOffsets` call works at runtime but is invisible to type checkers.
  Proposed fix: Add a second `@overload` `resetLabelOffsets(self, allOffsets: bool, /) -> None: ...` at pyrx/PyDb.pyi:26370 (regenerate the stub from the binary).
- [WARNING] DEFAULT — PyRxCore/PyDbViewSymbol.cpp:517 (binding side) vs M:\Dev\ArxSdk\ARX2028\inc\dbSectionSymbol.h:52 (C++/SDK side)
  Evidence: The binding exposes only the 2-argument `addSectionPoint(pt, bulge)` at PyRxCore/PyDbViewSymbol.cpp:517 (wrapper `addSectionPoint(const AcGePoint3d&, double)` at PyRxCore/PyDbViewSymbol.h:132, body at PyRxCore/PyDbViewSymbol.cpp:642-648, `.pyi` requires `bulge: float` at pyrx/PyDb.pyi:26350), although the SDK declares `addSectionPoint(const AcGePoint3d& pt, double bulge = 0)` at M:\Dev\ArxSdk\ARX2028\inc\dbSectionSymbol.h:52 (also `double = 0.0` at M:\Dev\ArxSdk\BRXSDK_PYRX_V27_1_05\inc\AcDb\AcDbSectionSymbol.h:32). A 1-argument `addSectionPoint(pt)` call permitted by the SDK therefore fails overload resolution in Python.
  Proposed fix: Add a 1-argument `addSectionPoint` overload (or bind the full-arity wrapper with `arg("bulge") = 0.0`) forwarding to the SDK default, and regenerate pyrx/PyDb.pyi:26350.
- [WARNING] DEFAULT — PyRxCore/PyDbViewSymbol.cpp:519 (binding side) vs M:\Dev\ArxSdk\ARX2028\inc\dbSectionSymbol.h:54 (C++/SDK side)
  Evidence: The binding exposes only the 3-argument `setSectionPointAt(idx, pt, bulge)` at PyRxCore/PyDbViewSymbol.cpp:519 (wrapper `setSectionPointAt(int, const AcGePoint3d&, double)` at PyRxCore/PyDbViewSymbol.h:134, body at PyRxCore/PyDbViewSymbol.cpp:660-667, `.pyi` requires `bulge: float` at pyrx/PyDb.pyi:26377), although the SDK declares `setSectionPointAt(int idx, const AcGePoint3d& pt, double bulge = 0)` at M:\Dev\ArxSdk\ARX2028\inc\dbSectionSymbol.h:54 (also `double = 0.0` at M:\Dev\ArxSdk\BRXSDK_PYRX_V27_1_05\inc\AcDb\AcDbSectionSymbol.h:34). A 2-argument `setSectionPointAt(idx, pt)` call permitted by the SDK therefore fails overload resolution in Python.
  Proposed fix: Add a 2-argument `setSectionPointAt` overload (or bind the full-arity wrapper with `arg("bulge") = 0.0`) forwarding to the SDK default, and regenerate pyrx/PyDb.pyi:26377.
- [INFO] TEST_GAP — PyRxCore/PyDbViewSymbol.cpp:500 (binding side) vs AI/Data/classes_without_tests.json:1666-1669 (C++/SDK side)
  Evidence: `PyDb.SectionSymbol` is listed in `classes_without_tests.json` at AI/Data/classes_without_tests.json:1666-1669 and has no entry in `tested_classes.json`; the binding chain at PyRxCore/PyDbViewSymbol.cpp:500 therefore has no CAD test coverage. Context only, not a defect by itself.
  Proposed fix: Add a CAD test exercising the `SectionSymbol` bindings at PyRxCore/PyDbViewSymbol.cpp:500-535.

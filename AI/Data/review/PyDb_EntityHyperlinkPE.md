---
module: PyDb
class: EntityHyperlinkPE
verdict: FINDINGS
pyi: pyrx/PyDb.pyi:14315
binding: PyRxCore/PyDbHyperlink.cpp:227
---
## Findings
- [WARNING] OVERLOAD — PyRxCore/PyDbHyperlink.cpp:229-232 (binding side) vs M:\Dev\ArxSdk\ARX2027\inc\achapi.h:132-164 (C++/SDK side)
  Evidence: The `.pyi` declares `getHyperlinkCollection` with `bOneOnly: bool = False, bIgnoreBlockDefinition: bool = True` for both the `obj` form (pyrx/PyDb.pyi:14330-14333) and the `ids` form (pyrx/PyDb.pyi:14334-14341), implying arities 1, 2, and 3 for each, and `getHyperlinkCollectionOverloads` at PyRxCore/PyDbHyperlink.cpp:214-216 repeats both defaults. The binding provides only 1-argument `getHyperlinkCollection1`/`getHyperlinkCollection3` (PyRxCore/PyDbHyperlink.cpp:229,231; bodies at :257-260 and :269-272 forwarding `false, true`) and 3-argument `getHyperlinkCollection2`/`getHyperlinkCollection4` (PyRxCore/PyDbHyperlink.cpp:230,232; declarations at PyRxCore/PyDbHyperlink.h:76,78), with no `arg()` defaults on the 3-argument `.def`s. A 2-argument call `getHyperlinkCollection(obj, bOneOnly)` or `getHyperlinkCollection(ids, bOneOnly)` therefore fails overload resolution, although the SDK defaults both trailing parameters at M:\Dev\ArxSdk\ARX2027\inc\achapi.h:132-135 and :161-164 (same defaults at M:\Dev\ArxSdk\BRXSDK_PYRX_V27_1_05\inc\AcDb\AcDbEntityHyperlinkPE.h:16-17).
  Proposed fix: Add 2-argument `getHyperlinkCollection` overloads for the `obj` and `ids` forms forwarding `bIgnoreBlockDefinition = true` (or bind `getHyperlinkCollection2`/`getHyperlinkCollection4` with `arg("bIgnoreBlockDefinition") = true`), so the bound arity set matches the `.pyi`.
- [WARNING] WRAPPER_BODY — PyRxCore/PyDbHyperlink.cpp:314-354 (binding side) vs M:\Dev\ArxSdk\BRXSDK_PYRX_V27_1_05\inc\AcDb\AcDbEntityHyperlinkPE.h:20-21 (C++/SDK side)
  Evidence: All four `hasHyperlink1`-`hasHyperlink4` bodies throw `PyNotimplementedByHost()` unconditionally under `#if defined(_BRXTARGET270)` at PyRxCore/PyDbHyperlink.cpp:316-317, :325-326, :336-337, and :345-346. `_BRXTARGET270` is defined for every `_BRXTARGET <= 270` at PyRxCore/StdAfx.h:93-95, so `hasHyperlink` is dead on all current BRX builds, although the BRX V27 SDK declares `hasHyperlink(AcDbObject*, bool&, bool = true)` and the `AcDbObjectIdArray` overload at M:\Dev\ArxSdk\BRXSDK_PYRX_V27_1_05\inc\AcDb\AcDbEntityHyperlinkPE.h:20-21 (and every other BRX SDK copy found, e.g. BRXSDK23-2 at inc\AcDb\AcDbEntityHyperlinkPE.h:17), as well as ARX at M:\Dev\ArxSdk\ARX2027\inc\achapi.h:190-200. The `#else` bodies forward correctly in order at PyRxCore/PyDbHyperlink.cpp:328-330 and :350-352.
  Proposed fix: Remove the `_BRXTARGET270` guards from `hasHyperlink1`-`hasHyperlink4` at PyRxCore/PyDbHyperlink.cpp:314-354 so the SDK calls run on BRX as well.
- [INFO] TEST_GAP — AI/Data/classes_without_tests.json:1274 (binding side) vs PyRxCore/PyDbHyperlink.cpp:227 (C++/SDK side)
  Evidence: `PyDb.EntityHyperlinkPE` is listed in `classes_without_tests.json` at AI/Data/classes_without_tests.json:1274-1277 and has no entry in `tested_classes.json`; the binding chain at PyRxCore/PyDbHyperlink.cpp:227 therefore has no CAD test coverage. Context only, not a defect by itself.
  Proposed fix: Add a CAD test exercising `getHyperlinkCollection`, `setHyperlinkCollection`, `getHyperlinkCount`, and `hasHyperlink` (including the 1-argument and 3-argument forms).

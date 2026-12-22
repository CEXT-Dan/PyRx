---
module: PyBrxBim
class: BrxBimDialogs
verdict: FINDINGS
pyi: pyrx/PyBrxBim.pyi:884
binding: PyRxCore/PyBrxBimObject.cpp:2687
---
## Findings
- [WARNING] MISSING_BINDING — PyRxCore/PyBrxBimObject.cpp:2687-2690 (binding chain binds only `init<>` and `className`) vs M:\Dev\ArxSdk\BRXSDK_PYRX_V27_1_05\inc\BrxSpecific\bim\BuildingElements.h:2064 (SDK side)
  Evidence: `pyi` lists only `__init__`, `__reduce__`, and static `className` (pyrx/PyBrxBim.pyi:884-888) and the `.def` chain at PyRxCore/PyBrxBimObject.cpp:2688-2689 binds only those, but the SDK declares `static bool showCompositionsDialog(AcString& compositionName, const AcDbObjectId& id = AcDbObjectId::kNull)`; no wrapper for it exists in PyRxCore/PyBrxBimObject.h:667-679 or PyRxCore/PyBrxBimObject.cpp:2693-2719.
  Proposed fix: add a `PyBrxBimDialogs::showCompositionsDialog` wrapper (converting the `AcString&` out-parameter) and bind it as a static `.def`, with a matching `.pyi` entry.
- [WARNING] MISSING_BINDING — PyRxCore/PyBrxBimObject.cpp:2687-2690 (binding chain binds only `init<>` and `className`) vs M:\Dev\ArxSdk\BRXSDK_PYRX_V27_1_05\inc\BrxSpecific\bim\BuildingElements.h:2068 (SDK side)
  Evidence: `pyi` lists only `__init__`, `__reduce__`, and static `className` (pyrx/PyBrxBim.pyi:884-888) and the `.def` chain at PyRxCore/PyBrxBimObject.cpp:2688-2689 binds only those, but the SDK declares `static bool showProjectDialog(const AcDbDatabase* pDb, BrxBimDialogs::EProjectTab eTab = BrxBimDialogs::eTabProject)` with enum `EProjectTab { eRecentTab = -1, eTabProject = 0, eTabLibrary = 1, eTabFilter = 2 }` (M:\Dev\ArxSdk\BRXSDK_PYRX_V27_1_05\inc\BrxSpecific\bim\BuildingElements.h:2067); neither the method nor the enum is bound anywhere in the repo.
  Proposed fix: bind the `EProjectTab` enum and add a `showProjectDialog` wrapper/binding taking a `PyDb.Database` and the enum, defaulting to `eTabProject`, with matching `.pyi` entries.
- [WARNING] MISSING_BINDING — PyRxCore/PyBrxBimObject.cpp:2687-2690 (binding chain binds only `init<>` and `className`) vs M:\Dev\ArxSdk\BRXSDK_PYRX_V27_1_05\inc\BrxSpecific\bim\BuildingElements.h:2071 (SDK side)
  Evidence: `pyi` lists only `__init__`, `__reduce__`, and static `className` (pyrx/PyBrxBim.pyi:884-888) and the `.def` chain at PyRxCore/PyBrxBimObject.cpp:2688-2689 binds only those, but the SDK declares `static bool showBuildingsManagerDialog(const AcDbDatabase* pDb)`; no wrapper for it exists in PyRxCore/PyBrxBimObject.h:667-679 or PyRxCore/PyBrxBimObject.cpp:2693-2719.
  Proposed fix: add a `PyBrxBimDialogs::showBuildingsManagerDialog` wrapper and bind it as a static `.def` taking a `PyDb.Database`, with a matching `.pyi` entry.
- [WARNING] MISSING_BINDING — PyRxCore/PyBrxBimObject.cpp:2687-2690 (binding chain binds only `init<>` and `className`) vs M:\Dev\ArxSdk\BRXSDK_PYRX_V27_1_05\inc\BrxSpecific\bim\BuildingElements.h:2074 (SDK side)
  Evidence: `pyi` lists only `__init__`, `__reduce__`, and static `className` (pyrx/PyBrxBim.pyi:884-888) and the `.def` chain at PyRxCore/PyBrxBimObject.cpp:2688-2689 binds only those, but the SDK declares `static bool showMaterialsDialog(const AcDbDatabase* pDb)`; no wrapper for it exists in PyRxCore/PyBrxBimObject.h:667-679 or PyRxCore/PyBrxBimObject.cpp:2693-2719.
  Proposed fix: add a `PyBrxBimDialogs::showMaterialsDialog` wrapper and bind it as a static `.def` taking a `PyDb.Database`, with a matching `.pyi` entry.
- [WARNING] MISSING_BINDING — PyRxCore/PyBrxBimObject.cpp:2687-2690 (binding chain binds only `init<>` and `className`) vs M:\Dev\ArxSdk\BRXSDK_PYRX_V27_1_05\inc\BrxSpecific\bim\BuildingElements.h:2079 (SDK side)
  Evidence: `pyi` lists only `__init__`, `__reduce__`, and static `className` (pyrx/PyBrxBim.pyi:884-888) and the `.def` chain at PyRxCore/PyBrxBimObject.cpp:2688-2689 binds only those, but the SDK declares `static bool showProfilesDialog(BrxBimProfile& profile, const AcDbObjectId& id = AcDbObjectId::kNull)`; no wrapper for it exists in PyRxCore/PyBrxBimObject.h:667-679 or PyRxCore/PyBrxBimObject.cpp:2693-2719.
  Proposed fix: add a `PyBrxBimDialogs::showProfilesDialog` wrapper (converting the `BrxBimProfile&` out-parameter and defaulting `id` to `kNull`) and bind it as a static `.def`, with a matching `.pyi` entry.
- [INFO] TEST_GAP — AI/Data/classes_without_tests.json:654-657 (untested listing) vs PyRxCore/PyBrxBimObject.cpp:2687 (binding chain)
  Evidence: `BrxBimDialogs` appears in `AI/Data/classes_without_tests.json:654-657`; the only bound members, `init<>` and `className` (PyRxCore/PyBrxBimObject.cpp:2688-2689), match the `pyi` (pyrx/PyBrxBim.pyi:885-888) and `className` correctly returns `"BrxBimDialogs"` (PyRxCore/PyBrxBimObject.cpp:2708-2711), but no CAD test covers this class. Context only, not a defect by itself.
  Proposed fix: add a CAD test exercising `className()` and, once bound, the five `show*Dialog` statics.

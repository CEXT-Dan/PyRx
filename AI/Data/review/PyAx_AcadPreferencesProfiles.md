---
module: PyAx
class: AcadPreferencesProfiles
verdict: FINDINGS
pyi: pyrx/PyAx.pyi:5157
binding: PyRxCore/PyAcadObject.cpp:2950
---
## Findings
- [INFO] TEST_GAP — PyRxCore/PyAcadObject.cpp:2950 (binding side) vs AI/Data/classes_without_tests.json:266-269 (test inventory side)
  Evidence: `PyAx.AcadPreferencesProfiles` is listed in `AI/Data/classes_without_tests.json:266-269` and has no entry in `AI/Data/tested_classes.json`; context only, not a defect by itself. The binding itself matches across layers: the `class_<PyAcadPreferencesProfiles>("AcadPreferencesProfiles", boost::python::no_init)` chain at `PyRxCore/PyAcadObject.cpp:2950-2961` binds `activeProfile`, `setActiveProfile(activeProfile:str)`, `importProfile(profileName:str, regFile:str, IncludePathInfo:bool)`, `exportProfile(profileName:str, regFile:str)`, `deleteProfile(profileName:str)`, `resetProfile(profile:str)`, `renameProfile(origProfileName:str, newProfileName:str)`, `copyProfile(oldProfileName:str, newProfileName:str)`, `getAllProfileNames`, and static `className` with the same names, arity, argument names, and return kinds as `pyrx/PyAx.pyi:5157-5174` and the declarations at `PyRxCore/PyAcadObject.h:692-711`; the wrapper bodies at `PyRxCore/PyAcadObject.cpp:2969-3022` forward each method in order to the matching `PyIAcadPreferencesProfilesImpl` method, whose bodies at `PyRxCore/PyAcadObjectImpl.cpp:3431-3492` call the corresponding `get_ActiveProfile`/`put_ActiveProfile`, `ImportProfile`, `ExportProfile`, `DeleteProfile`, `ResetProfile`, `RenameProfile`, `CopyProfile`, and `GetAllProfileNames` on the SDK `IAcadPreferencesProfiles` at `M:\Dev\ArxSdk\ARX2020\inc-x64\acadi.h:107595-107625` (no swapped arguments, wrong receiver/member, or wrong constant/variable returned). `__reduce__` at `pyrx/PyAx.pyi:5163` is a generated stub entry, not a separate `.def`.
  Proposed fix: Add a CAD test exercising `activeProfile`/`setActiveProfile`, `importProfile`, `exportProfile`, `deleteProfile`, `resetProfile`, `renameProfile`, `copyProfile`, `getAllProfileNames`, and static `className()` via `AcadPreferences.profiles()`.

---
module: PyDb
class: Core
verdict: FINDINGS
pyi: pyrx/PyDb.pyi:5221
binding: PyRxCore/DbCore.cpp:33
---
## Findings
- [BLOCKER] WRAPPER_BODY — PyRxCore/DbCore.cpp:349 (binding side) vs PyRxCore/DbCore.h:53 (C++/SDK side)
  Evidence: `dictAdd` converts the `newid`/`newobj` parameter into `ads_newobj` using `dictname.m_id` instead of `newobj.m_id`, so `acdbDictAdd(ads_dictname, AsWStr(symname), ads_newobj)` at PyRxCore/DbCore.cpp:350 adds the dictionary itself rather than the new object. SDK signature is `acdbDictAdd(const ads_name dictname, const ACHAR* symname, const ads_name newobj)` at M:\Dev\ArxSdk\ARX2026\inc\acedads.h:335-336; `dictAdd` is bound at PyRxCore/DbCore.cpp:63 and declared as `dictAdd(const PyDbObjectId& dictname, const std::string& symname, const PyDbObjectId& newobj)` at PyRxCore/DbCore.h:53, matching `pyrx/PyDb.pyi:5367`.
  Proposed fix: Change PyRxCore/DbCore.cpp:349 to `PyThrowBadEs(acdbGetAdsName(ads_newobj, newobj.m_id));`.
- [BLOCKER] WRAPPER_BODY — PyRxCore/DbCore.cpp:898 (binding side) vs PyRxCore/DbCore.h:123 (C++/SDK side)
  Evidence: `textFind3` converts the `selSet` parameter into the local `set` at PyRxCore/DbCore.cpp:897 but then passes the still-empty `resultSet` as the final argument to `acdbTextFind` at PyRxCore/DbCore.cpp:898 instead of `set`. SDK signature is `acdbTextFind(AcDbDatabase* pDatabase, AcDbObjectIdArray& resultSet, const ACHAR* findString, const ACHAR* replaceString = nullptr, Adesk::UInt8 searchOptions = AC_SRCH_DEFAULT, const AcDbObjectIdArray& selSet = AcDbObjectIdArray())` at M:\Dev\ArxSdk\ARX2026\inc\dbmain.h:2708-2713; `textFind3` is declared with `const boost::python::list& selSet` at PyRxCore/DbCore.h:123 and bound at PyRxCore/DbCore.cpp:137.
  Proposed fix: Pass `set` (not `resultSet`) as the sixth argument at PyRxCore/DbCore.cpp:898.
- [BLOCKER] SIG_DEF_VS_CPP — PyRxCore/DbCore.cpp:51 (binding side) vs PyRxCore/DbCore.h:43 (C++/SDK side)
  Evidence: The `DS.SARGS` for `convertAcDbCurveToGelibCurve` and the stub say `geCurve: PyGe.Curve2d` at PyRxCore/DbCore.cpp:51 and `pyrx/PyDb.pyi:5322-5323`, but the wrapper takes an `AcDbCurve` (`const PyDbCurve& dbCurve`) at PyRxCore/DbCore.h:43 and PyRxCore/DbCore.cpp:258, and the SDK function is `acdbConvertAcDbCurveToGelibCurve(const AcDbCurve* dbCurve, AcGeCurve3d*& pGeCurve, const AcGeTol& tol = AcGeContext::gTol)` at M:\Dev\ArxSdk\ARX2026\inc\dbxutil.h:618-619. The parameter name and type are both wrong in the binding doc string and the stub.
  Proposed fix: Change the `DS.SARGS` entry and the stub to `dbCurve: PyDb.Curve` (keeping the optional `tol`).
- [BLOCKER] SIG_PYI_VS_DEF — pyrx/PyDb.pyi:5225 (binding side) vs PyRxCore/PyDbDatabase.cpp:62 (C++/SDK side)
  Evidence: The stub declares `activeDatabaseArray() -> list[PyDb.PyDbDatabase]` at `pyrx/PyDb.pyi:5225`, but no `PyDbDatabase` class exists in the stub and the runtime wrapper is registered as `"Database"` at PyRxCore/PyDbDatabase.cpp:62. The binding at PyRxCore/DbCore.cpp:37 returns a list of `PyDbDatabase` objects built at PyRxCore/DbCore.cpp:186-192, which Python exposes as `PyDb.Database` (as used by every other `PyDb.Database` annotation in the stub).
  Proposed fix: Change the stub return type to `list[PyDb.Database]`.
- [WARNING] MISSING_BINDING — PyRxCore/DbCore.cpp:75 (binding side) vs pyrx/PyDb.pyi:5520 (C++/SDK side)
  Evidence: The binding registers a one-argument `entGetX` overload via `DbCore::entGetX1(const PyDbObjectId& id)` at PyRxCore/DbCore.cpp:75 and PyRxCore/DbCore.h:68, which internally searches with `"*"` at PyRxCore/DbCore.cpp:461-464, but the stub exposes only `entGetX(id: PyDb.ObjectId, xdata: list, /)` at `pyrx/PyDb.pyi:5520` with no `@overload` for the one-argument form.
  Proposed fix: Add a `@overload @staticmethod def entGetX(id: PyDb.ObjectId, /) -> list[tuple[int, Any]]` stub entry.
- [WARNING] OVERLOAD — PyRxCore/DbCore.cpp:23 (binding side) vs PyRxCore/DbCore.h:121-123 (C++/SDK side)
  Evidence: The `textFindOverloads` `std::string_view` concatenation at PyRxCore/DbCore.cpp:23-25 is terminated by `;` at line 25, leaving the five-argument overload description on line 26 as a discarded standalone string literal. The `DS.SOVRL(textFindOverloads, 9686)` used at PyRxCore/DbCore.cpp:137 therefore omits the `textFind3(db, findString, replaceString, searchOptions, ids)` overload declared at PyRxCore/DbCore.h:123, although the stub covers it only via the `*args` fallback at `pyrx/PyDb.pyi:6178`.
  Proposed fix: Remove the `;` after line 25 so the third overload string is concatenated into `textFindOverloads`.
- [WARNING] SIG_PYI_VS_DEF — PyRxCore/DbCore.cpp:60 (binding side) vs PyRxCore/DbCore.cpp:55 (C++/SDK side)
  Evidence: `convertFieldsToText` uses doc-string id `2754` at PyRxCore/DbCore.cpp:60, the same id used by the unrelated `convertGelibCurveToAcDbCurve` at PyRxCore/DbCore.cpp:55, so the generated documentation for `convertFieldsToText` will collide with `convertGelibCurveToAcDbCurve`'s. The binding functions themselves are distinct (`DbCore.h:48-49` vs `DbCore.h:45-47`) and match the SDK overloads at M:\Dev\ArxSdk\ARX2026\inc\DbField.h:352-357.
  Proposed fix: Assign `convertFieldsToText` a distinct `DS.SARGS` doc id.
- [INFO] TEST_GAP — PyRxCore/DbCore.cpp:33 (binding side) vs AI/Data/classes_without_tests.json (C++/SDK side)
  Evidence: `PyDb.Core` is listed in `AI/Data/classes_without_tests.json` and has no entry in `AI/Data/tested_classes.json`; context only, not a defect by itself. All 93 unique binding names in the chain at PyRxCore/DbCore.cpp:33-175 have a corresponding stub entry in `pyrx/PyDb.pyi:5221-6261`, and the remaining wrapper bodies were checked against the ARX2026 SDK declarations.
  Proposed fix: Add a CAD test exercising at least the `dictAdd`, `textFind`, `convertAcDbCurveToGelibCurve`, and `activeDatabaseArray` paths.

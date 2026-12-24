---
module: PyDb
class: AutoWorkingDatabase
verdict: FINDINGS
pyi: pyrx/PyDb.pyi:3921
binding: PyRxCore/PyDbHostApplicationServices.cpp:325
---
## Findings
- [INFO] TEST_GAP — PyRxCore/PyDbHostApplicationServices.cpp:325 (binding side) vs AI/Data/classes_without_tests.json:1162-1165 (C++/SDK side)
  Evidence: `PyDb.AutoWorkingDatabase` is listed in `classes_without_tests.json` at AI/Data/classes_without_tests.json:1162-1165 and has no entry in `tested_classes.json`; context only, not a defect by itself. The binding itself matches across layers: `init<const PyDbDatabase&>` with `DS.ARGS({ "db: PyDb.Database" })` at PyRxCore/PyDbHostApplicationServices.cpp:326 matches `__init__(self, db: PyDb.Database, /)` at pyrx/PyDb.pyi:3922 and `explicit PyAutoWorkingDatabase(const PyDbDatabase& db)` at PyRxCore/PyDbHostApplicationServices.h:108, whose body at PyRxCore/PyDbHostApplicationServices.cpp:331-334 stores `new AutoWorkingDatabase(db.impObj())` (guard ctor `AutoWorkingDatabase(AcDbDatabase* pDb)` at PyRxCore/Utilities.h:25 calling `setWorkingDatabase(pDb)` at PyRxCore/Utilities.cpp:43-46, SDK `setWorkingDatabase` at M:\Dev\ArxSdk\ARX2027\inc\dbapserv.h:310); `wdb` at PyRxCore/PyDbHostApplicationServices.cpp:327 matches `wdb(self, /) -> Database` at pyrx/PyDb.pyi:3924 and `PyDbDatabase wdb()` at PyRxCore/PyDbHostApplicationServices.h:110, whose body at PyRxCore/PyDbHostApplicationServices.cpp:336-339 returns `PyDbDatabase(acdbHostApplicationServices()->workingDatabase(), false)` (SDK `AcDbDatabase* workingDatabase() const` at M:\Dev\ArxSdk\ARX2027\inc\dbapserv.h:309; `false` = non-owning, per `PyDbDatabase(AcDbDatabase* pDb, bool autoDelete)` at PyRxCore/PyDbDatabase.h:34). The `__reduce__` at pyrx/PyDb.pyi:3923 is generic (present across PyDb.pyi) and is not a `.def` in this chain.
  Proposed fix: Add a CAD test exercising `AutoWorkingDatabase(db)` and `wdb()`, verifying the working database switches on construction and is restored on destruction.

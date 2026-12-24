---
module: PyDb
class: ProxyObject
verdict: FINDINGS
pyi: pyrx/PyDb.pyi:24768
binding: PyRxCore/PyDbObject.cpp:1212
---
## Findings
- [BLOCKER] WRAPPER_BODY — PyRxCore/PyDbObject.cpp:1213-1214 (binding side) vs PyRxCore/PyDbObject.cpp:1225-1232 (C++/SDK side)
  Evidence: `.pyi` `__init__(self, id: PyDb.ObjectId, mode: PyDb.OpenMode = PyDb.OpenMode.kForRead, /)` at pyrx/PyDb.pyi:24769-24771 and the `init<>` overloads at PyRxCore/PyDbObject.cpp:1213-1214 bind `PyDbProxyObject(const PyDbObjectId&)` / `PyDbProxyObject(const PyDbObjectId&, AcDb::OpenMode)` at PyRxCore/PyDbObject.h:180-181, but both bodies open via `openAcDbObject<AcDbProxyEntity>(id)` / `openAcDbObject<AcDbProxyEntity>(id, mode)` at PyRxCore/PyDbObject.cpp:1226 and :1231. `AcDbProxyEntity` is an `AcDbEntity` subclass at M:\Dev\ArxSdk\ARX2028\inc\dbproxy.h:46, whereas this class wraps `AcDbProxyObject`, an `AcDbObject` subclass at M:\Dev\ArxSdk\ARX2028\inc\dbproxy.h:18 whose `proxyFlags()`/`originalClassName()`/`originalDxfName()`/`applicationDescription()` are declared at :25-28. The sibling `PyDbProxyEntity` correctly uses `AcDbProxyEntity` at PyRxCore/PyDbEntity.cpp:1178-1184, indicating a copy-paste error; `impObj()` then casts the stored pointer to `AcDbProxyObject*` at PyRxCore/PyDbObject.cpp:1275-1280. `openAcDbObject` forwards the template type to `acdbOpenObject<T>` at PyRxCore/PyDbObjectId.h:55-58, so opening a proxy-object id as an entity is the wrong type.
  Proposed fix: Change both constructors at PyRxCore/PyDbObject.cpp:1226 and :1231 to `openAcDbObject<AcDbProxyObject>(id)` / `openAcDbObject<AcDbProxyObject>(id, mode)`.
- [INFO] TEST_GAP — PyRxCore/PyDbObject.cpp:1212 (binding side) vs AI/Data/classes_without_tests.json:1601-1605 (C++/SDK side)
  Evidence: `PyDb.ProxyObject` is listed in `AI/Data/classes_without_tests.json:1601-1605` and has no entry in `AI/Data/tested_classes.json`; context only, not a defect by itself. Apart from the wrong open type above, the chain at PyRxCore/PyDbObject.cpp:1215-1221 matches `proxyFlags`/`originalClassName`/`originalDxfName`/`applicationDescription`/`className`/`desc`/`cast` at pyrx/PyDb.pyi:24773-24790 and the SDK declarations at M:\Dev\ArxSdk\ARX2028\inc\dbproxy.h:25-28, and the two `init<>` arities match the single defaulted `__init__` via the `kForRead` default in `openAcDbObject` at PyRxCore/PyDbObjectId.h:55.
  Proposed fix: Add a CAD test opening a `ProxyObject` by `ObjectId` with and without `OpenMode` and exercising `proxyFlags`, `originalClassName`, `originalDxfName`, and `applicationDescription`, plus the static `desc`/`className`/`cast`.

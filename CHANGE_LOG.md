## v3.2.1

* [#561] port to wxPython 4.4.0, based off the sable release wxWidgets 3.4
* [#560] Wrap AcDbDatalink and AcDbDatalinkManager
* Improve Ed.Editor.getinteger, some platforms returned a short, now they should all return int32
* use setup tools 77
* Lots of fixes in Ax space small issues uncovered via unit tests

## v3.1.2

pip install cad-pyrx

* add viewdir overload to  image: wx.Image = Gs.Core.getBlockImage( id, w, h, zf, [R,G, B], viewdir)
* add persist Ap.Application.showModalDialog(dlg,True), persists the dialog location and size in Roaming\PyRx\
* remove Application::setTitleThemeDark
* improve backgroundColor for wxWidgets
* fix bug in AcadDictionaries
* fix stubs for AcadDim3PointAngular.

## v3.1.18

* update to CDT2.0.2
* improve Db.Core.textFind, added enum
* [#557] add Db.Database.getFingerprintGuid
* add Database.__hash__ and __eq__
* add Database.dbPtrFromId
* add Database.runtimeId

## v3.1.17

* add Db.FieldEngine.getEvaluatorIds (acad only)
* fix Ed.Core.osnap, not has a return (PromptStatus, Ge.Point3d)
* add Db.Core.modelToPixel
* add Db.Core.pixelToModel
* improve Ge.BoundBlock3d, added new ctor, it was wrongly disabled in bricscad
* add Db.Face::intersectWith(Ge.LinearEnt3d linearEnt)
* add Ge.Point3d Db.Face.centroid()
* fix Db.Transparency ctor, alpha (int) was ignored

## v3.1.16

* add Db.Core.convertFieldsToText
* add Gs.Core.slideToWxImage

## v3.1.15

* wxPython 4.3.2
* nanoflann 2.0.1 fixes performance issue
* add Ed.SelectionSet.__getitem__
* add Db.LayerTable.hasUnreconciledLayers
* add Db.LayerTable.getUnreconciledLayers
* add Ed.Core.redraw() with no arguments, improved existing method as well
* add PyDb.ObjectId.kNull
* add Ed.Core.grRead
* update from boost_1_91_0 to boost_1_92_0, this adds __iadd__, clear, count, remove, reverse to boost::python::vector_indexing_suite affects Ge.Point2dArray, Ge.Point3dArray, Db.ObjectIdArray, Gi.PixelBGRA32Array

## v3.1.14

* update to nanoflann.hpp 1.14
* update to CDT v2.0
* [#541] wrap AcDbViewSymbol
* added Ed.Core.grDrawText
* [#551] added PyGiTextStyle
* added text size overload for calcTextExtents
* added Db.Core.tessellateString

## v3.1.13

* add Ax.Plot.plotToFile
* add Ax.Plot.plotToDevice
* fix Ax.Plot.setLayoutsToPlot
* [#548] add Db.PlaceHolder
* [#547] add Db.DictionaryWithDefault
* improve Db.Database.readDwgAndClose and Db.Database.createFromDWG to use flag kTryForReadShare

## v3.1.12

* test build

## v3.1.11

* added utility function Db.DbObject.dwgDump () same as snoop filer
* added cline to vscode for my agent
* AI parsed the boost::python::classes and fixed several issues with mismatched command names
* added Db.EvalExpr class
* added Db.BlockUserParameter class(beta)
* added internal CMemoryDwgFiler class(beta)

## v3.1.9

* enable [#423] (AcDbAssoc*) for testing
* Add Gs.Core.displayImage
* [#546] add AcDbProxyObject
* [#546] add AcDbProxyEntity
* add enum Db.EraseMask
* improve BlockImageRenderer::render performance

## v3.1.8

* Build for BricsCAD V27 beta-3
* improve InputPointMonitorResult.setAdditionalTooltipString
* add Polyline2d.numVerts and Polyline3d.numVerts

## v3.1.7

* [#542] Pickling Support for Ge classes
* improve BlockImageRenderer for getBlockImage and getBlockImages again

## v3.1.6

* Target BricsCAD Beta 2
* improve BlockImageRenderer for getBlockImage and getBlockImages

## v3.1.5

* Target wxPython 4.3.1
* Added BlockImageRenderer to handle Gs.Core.getBlockImage and the newly added Gs.Core.getBlockImages, BlockImageRenderer caches the device
* Added Ed.DragEffect class, AutoCAD and BricsCAD only. Shows the drag cursor during drag and drop operations

## v3.1.4

* PyRx based on Python 3.14 and wxPython 4.3.0
* wxPython 4.3.0 introduces dark mode
* The new version of wxPython fixes various bugs, such as sometimes causing GStarCAD to shutdown improperly when using .XRC files
* improvements with the loader, now looks in the registry for determining the path
* [#538] AcGeExternalBoundedSurface and AcGeExternalSurface
* BoundBlock2d.clipCircArc3d and BoundBlock2d.clipLineSeg3d

## v2.2.63

* Add support for BricsCAD V27(beta)

## v2.2.62

* This release mainly tightens up performance, reduces memory copies.  
* Use AsWStr over utf8_to_wstr where possible, AsWStr attempts to convert strings on the stack instead or making a copy on the heap.
* added class PyConverter for converting Python objects to C++, the converter attempts to remove unnecessary memory copies.
* improve LayerFilterManager::getFilters returns root, none or root, current
* add Ed.Editor.writeMessage, same a print
* add Application::refreshMainWindow

## v2.2.61

* PyRx is now defaulted to utf8 (utf8_mode = 1;)
* removed the_error, use Python's SDK PyErr_Print() instead
* improve callPyFunction to handle exceptions @Ap.Command() no longer requires a try catch
* add Ed.Editor.selectCrossingPolygon
* add Ed.Editor.selectCrossingWindow
* add db.layerTable shortcut
* add Ed.Editor.zoom(ex)
* add Ed.Editor.zoomExtents()
* add Ed.Editor.zoomWindow(p1, p2)
* add Ed.Editor.zoomCenter(basePoint,5)
* Internal improvements  

## v2.2.60

* add Document.isActive
* fixed Document.getUserData Document.setUserData, was using curdoc()
* add Document Ap.Document.fromAcadDocument(axdoc)
* add overload to PyApDocument.closeAndSave, with no args uses existing path
* merge refactored module loader from [#523]
* added Ge.Point3dArray.sortByDynamicDistance
* improve std::string PyDbEvalVariant::toString() const
* improve PyLispService.cpp string conversion

## v2.2.58

* [#522] fix EntityColor for zwcad 2025
* [#521] add selection set filter callback
* lots in internal cleanup in Ed.Editor

## v2.2.57

* [#519] improve callbacks for selection sets

## v2.2.56

* [#513] improve CDT ‘Constrained Delauney Triangulation’ (Beta)
* [#519] add keyword callbacks for selection sets

## v2.2.55

* [#513] improve CDT ‘Constrained Delauney Triangulation’ (Beta)
* [#517] add back build for AutoCAD 2022 (2021 is officially EOL)

## v2.2.54

* [#516] Fix bad PyRxClass desc() on derived classes, added tests
* [#513] Wrap CDT ‘Constrained Delauney Triangulation’ (Beta)
* [#514] fix loadPythonModule, PyModule_GetFilename encoding issue
* Improved internal function getAllIdsFromDatabase, should faster, especially when using a filter

## v2.2.53

* Refactor Ap.Document.acadDocument
* Added Ap.Document.closeAndDiscard
* Added Ap.Document.closeAndSave
* Added Ap.Document.isSavedToDisk
* Fixed passing /ld listener to not attempt to load non python modules. Now loads properly in Civil3d
* Fixed memory leak. Module loader failed to free python string

## v2.2.52

* [#508] add Db.Xline and Db.Ray

## v2.2.51

* [#504] ZWCAD 2027

## v2.2.50

* build with AutoCAD 2027 release SDK
* [#493] reset command flags with pyreload
* [#495] Add Ge.Matrix3d.safeInverse, throws if the call fails
* [#497] Add workaround for PlotSettingsValidator.setCanonicalMediaName in ZwCAD

## v2.2.49

* add CvTinTriangle::intersectWith
* [#488] fix don't add path to PyRx
* [#490] fix exception iterate over a copy, user can invalidate iter
* fix PyBrxBimBuilding::allObjectBuildings

## v2.2.48

* Primarily a build to relax hardware requirements from AVX to SSE2
* GstarCad users, this build targets  Build 260123, GRX SDK 2026.01..23
* added toPoint3dArray toPoint3dList to heavy polylines
* Add TinTriangle.aspect
* Add TinTriangle.isPointInside
* Add TinTriangle.plane
* Add TinTriangle.slope
* Add TinTriangle.centroid
* Add TinTriangle.circumcenter
* Add TinTriangle.normal (always up)

## v2.2.47

* [#482] AcDbGripOverrule and DbEntity::moveGripPointsm moveStretchPoints
* [#478] restore ObjejectId.isValid (AC2027+) uses (originalDatabase() != nullptr)
* improve EdCore::getCurrentView. Properly computes width
* improve PyGeCylinder::intersectWith
* improve entsel with a default prompt (English)

## v2.2.46

* [#474] I added a new command PYRXLOADENV. A helper function for troubleshooting.
* Fix AcadEntity.arrayRectangular called AcadEntity.arrayPolar
* fix bad stub for AcadPViewport. setTwistAngle
* fix bad def for AcadAttribute. textAlignmentPoint
* improve hashing for AcGePoint3d
* [#472] combine Db.BlockReference and Db.DynBlockReference, functions that are in DynBlockReference throw if the ref is opened for write
* [#469] fix bad docstring
* Added lots of unit tests

## v2.2.45

* [#468] fix Db.registerApp() always registers in the current database
* [#467] fix invalid stub
* added DictionaryIterator
* added PyGe.Delaunator generates a TIN, uses Delaunator-cpp
* added concave hull – uses Concaveman-cpp
* added PyDb.DatabaseSummaryInfo.__contains__

## v2.2.44

Added clipping utilities

* Add Db.Extents2d.clipLineSeg2d
* Add Ge.BoundBlock2d.clipLineSeg2d
* Add Db.Extents2d. clipCircArc2d
* Add Ge.BoundBlock2d. clipCircArc2d
* Add Ge.ClipBoundary2d.clipPolygon
* Add Ge.ClipBoundary2d.clipPolyline

Refactor DatabaseSummaryInfo

* Added default constructor that loads the working database
* Added constructor that accepts a database argument, these remove the need to call Db.Core.getSummaryInfo
* Added DatabaseSummaryInfo.setIntoDatabase() and DatabaseSummaryInfo.setIntoDatabase (db)
* Added custom summary iterator, see TestDatabaseSummaryInfo

Refactor iterators for SelectionSet, SymbolTable, SymbolTableRecord to make these more memory efficient,

* Added iterator for Application, for iterating over documents

__BREAK__
I renamed Db.Database.getBlockTable() to Db.Database.blockTable() to be more aligned with
Db.Database.modelSpace(), Db.Database.currentSpace()

## v2.2.43

* Update AutoCAD ObjectARX version to 2027 release candidate
* [#457] improve Db.EvalVariant ctor to detect int16_t vs int32_t
* add Color.toHTMLColor EntityColor.toHTMLColor
* [#447] Refactor tests, lots of work on this task, I fixed items as I went along, mostly bad, or missing stubs

## v2.2.42

* add 3 point arc Db.Arc(Ge.Point3d(0,0,0),Ge.Point3d(50,50,0),Ge.Point3d(100,0,0))
* add Db.Polyline length
* [#451] fix Ge.Matrix3d.scale3d sign was always positive
* add Matrix3d::scale3dMagnitude same as scale3d, but always positive
* fixed PyDb3PointAngularDimension::xLine2Point() returned xLine1Point
* Improve stubs
* [#447] Refactor tests progress, theses are also worth a look as samples

## v2.2.41

* [#446] this release fixes a bug where some geometry classes had invalid signatures with regards to AcGePlane, Ge.Plane

## v2.2.40

* added AcXRefLayerPropertyOverrideType wrapper (Acad Only)
* [#445] added enum AdskBoolean, this resolves an enum conflict  where kTrue, kFalse were opposite, please use fully qualified enums when possible
* improve PyEd.SelectionSet, was iterating twice
* improve PyRxApp::moduleName(), avoid strlen
* refactor std::wstring PyRxApp::the_error()
* improve BlockTableRecord::hasAttributeDefinitions ARX only check is DXF group code 70 has been set, the improvement is to actually check.
* improve test_block_icon and BlockTableRecord::getPreviewIcon()
* improved performance in function Db.Polyline.isPointInside when the polyline contains bulges.
* [#443] (intellicad)implement missing AxTable methods in ICARX AxTable::GetText AxTable::SetText
* updated samples and stubs

## v2.2.39

* improved performance converting AutoCAD’s strings to Python (wchar_t to char)
* improved performance in function Db.Polyline.isPointInside when the polyline contains bulges.
* [#443] (intellicad)implement missing AxTable methods in ICARX AxTable::GetText AxTable::SetText

## v2.2.3*

* test build for Intellicad

## v2.2.37

* [#422] fix crash on close for Gstar2025
* improve PyGePoint2dArrayRepr and PyGePoint3dArrayRepr
* fix v24 project,

## v2.2.36

* add PyDb3dSolid::createCone
* add PyDb3dSolid::createCylinder
* [#423] PyDbAssocDependency
* [#423] PyDbAssocValueDependency
* improve PyDbGraph, added findCycles overload
* add LayerFilter::filterExpressionTree returns a list of tuple[str,str] with the values
* fix bad stub LayerTableRecord
* depreciated ObjectId::isValid() #has a warning, will be removed at some later date
* improve stubs (.pyi)

## v2.2.35

support CMS IntelliCAD 14.0

## v2.2.34

* add objectIdArray.Sort
* add objectIdArray.reverse
* added Db.Curve.isOn, alias of Ge.Curve, more user friendly as it only returns a bool instead of a tuple
* added PyGePoint2dArrayRepr and PyGePoint3dArrayRepr
* [#432] progress on Brx Mechanical
* [#423] progress on PyDb.AssocAction classes
* [#429] add AcDbDoubleClickOverrulableEntity
* fix  PyGeCurve2d::getSamplePoints

## v2.2.33

* BRX PyGeBoundBlock2d
* Enable PL namespace for BRX
* improve AutoDocLock, prevents document switching, with this lock, users cannot switch drawing tabs.
* added BlockReference.effectiveName() as an alias for BlockReference.getBlockName, the latter might be depreciated at some point
* added Db.BlockReference.hasAttributes
* Added custom object, Db.OverrulableEntity (beta), the goal is to have an object that any user can use to overrule without having to overrule an existing type. OverrulableEntity has filers that will persist through drawing sessions. Since it is a custom object, users that do not have PyRx installed will see the last Proxy graphic. If there are no overrules for the object, the graphic is a point.  The Fields I added should cover most any type of custom graphic.

This is still beta, so it’s best not to share any drawings that have this entity yet.

```C++
//data
 AcGePoint3d m_pos = AcGePoint3d::kOrigin;   // Transformed
 AcGeVector3d m_dir = AcGeVector3d::kXAxis;  // Transformed
 AcGeVector3d m_normal = AcGeVector3d::kZAxis;// Transformed

 AcString m_guid; // a developer key?
 AcString m_name; // anything
 AcString m_descr;// anything

 Adesk::Int64 m_type = 0; // anything
 Adesk::Int64 m_mask = 0; // anything
 Adesk::Int64 m_index = 0; // anything

 std::vector<Adesk::Int32> m_flags;//
 std::vector<Adesk::Int32> m_ints; // data
 std::vector<double> m_reals;      // " "
 std::vector<AcString> m_strings;  // " "
 std::vector<AcGePoint3d> m_points;//Transformed
```

## v2.2.32

* add helper function BlockReference.attlist, returns a list [(tag, value)]
* add helper function BlockReference.attdict, returns a dictionary {tag , value}
* Internal improvements

## v2.2.31

* Added @Ap.using_scope(), provides a scope for managing object lifetimes
* Fix Database.getVisualStyleList()
* Improve GsCore::getBlockImage() ignores non visible entities when computing view extents
* BlockTableRecord::visibleObjectIds(), ignores non visible entities, useful for dynamic blocks
* Improve ResultBuffer, added support AcDbHandle

## v2.2.30

* Support for BricsVAD V26

## v2.2.29

* change from AVX2 to AVX to prevent crashes on older computers

## v2.2.28

* added Ed.Core.lineWeightDialog
* added Ed.Core.linetypeDialog
* remove convertEntityToHatch (this was a function for old R13 hatches)
* fixed PyEdSelectionSet iterator, the buffer was not cleared on subsequent iterations
* progress on exit, the goal was to remove acrxLockApplication, make PyRx unloadable, differed
* internal, changed loading sequence of wxPython and Python
* PyUnicode_AsUTF8 is depreciated, use PyUnicode_AsUTF8AndSize

## v2.2.27

* [#418] refactored wxWidgets startup and shutdown. This release should also properly shuts down Python.  
* added support for BricsCAD beta 3, Other versions of BricsCAD are disabled

## v2.2.26

* [#417] raise KeyError instead of ErrorStatusException(eKeyNotFound) for SymbolTable and Dictionary
* [#416] added  std::filesystem::path::make_preferred() for OS in Ax methods
* [#414] add change_cwd parameter to command decorator
* [#389] Package Versioning
* [#399] add version pydantic_settings>=2.10.0
* Document::Open checks for SDI mode
* Refactor Database::getBlocks, PyDbSymbolTable

## v2.2.25

* [#413] fix dispose issue with CvDbLabelStyle
* upgrade boost_1_88_0 -> boost_1_89_0
* Document::acadDocument, returns axDoc from doc
* AcadEntity::TransformBy is now non com.
* added Database::audit
* C++ modules are now compiled with AVX2

## v2.2.24

Added new command PYPIP
Added support for BricsCAD beta 2

## v2.2.23

* minor update for BRX26
* [#398] add class BrxCvDbAttribVariant

## v2.2.22

* [#401] Remove support for drag and drop loading as it breaks AutoCAD’s block palette
* added Point3dArray .isPlanar
* added Point3dArray . convexHull
* added Point3dArray . convexHullIndexes - Uses Andrew's monotone chain algorithm, ignores the Z

## v2.2.21

* Add Ge.Point2dArray. convexHull

## v2.2.20

* Add drag and drop loading support for .py and .pyc
* [#385] add missing len methods for geometry (Ge.Point2d)
* add Database::getBlockTable() utility method
* add Database.getBlocks returns a dictionary {name: id}
* add ObjectIdArray clear
* add ObjectIdArray.getIdsOfType, the idea is to be able to extract out types as needed, returns a new ObjectIdArray

## v2.2.19

* Add Db.Core.groupCodeToType
* [#375] Enforce boost::noncopyable, reactors are overruling are explicit no copy
* [#377] getKword  should return PromptStatus
* [#383] Ge.Matrix direct constructor

## v2.2.18

* [#374] build for BricsCAD v26 beta, is locked to version 26.1.1.0,
  * SR183699 acedGetPredefinedPatterns() (Ed.Core.getPredefinedPattens())
  * SR164260 AcDb3dProfile
  * SR179181 IAcSmSheet2
  * SR196681 effective block definition name
  * SR84527 field reactor

* Added convenience methods, Database.modelSpace and Database.modelSpace
* [#372] fixed Ge.Point2d invalid stubs

## v2.2.17

* added support for Point2dArray, Point3dArray in Polylines
* added multi-threaded sort utilities in Point2dArray, Point3dArray
* added Polyline::isPointInside
* fix AcDbExtents2dIntersects and AcDbExtents3dIntersects
* add Polyline::isCCW
* Polyline::simplify
* added Point2dTree, Point3dTree kd-trees that use [nanoflann](https://github.com/jlblancoc/nanoflann)

## v2.2.16

* Improve AcGeMatrix2d, added scale2d(), origin(), xAxis(), yAxis()
* Improve AcGeMatrix3d, added origin(), xAxis(), yAxis(), (), zAxis()
* [#367] add Point2dArray Point3dArray
* added Gi.Geometry::image, takes wxImage or Gi.PixelBGRA32Array from createFromWxImage
* [#366] added missing functions in Db.Region
* double getPerimeter() const;
* double              getArea() const;
* AcGeVector3d        getNormal() const;
* void                booleanOper(AcDb::BoolOperType operation, PyDbRegion& otherRegion);
* Adesk::UInt32       numChanges() const;

## v2.2.15

* [#361] IndexFilterManager
* [#363] Add Ed.Core.getCurrentView()
* [#322] Added ApApplication::listFilesInPath ApApplication::listFilesInPathRecursive
* Cleaned up and tested samples

## v2.2.14

* Updated constructors for `PyDbBlockBegin`, `PyDbBlockEnd`, and `PyDbSequenceEnd`
* improved class OsnapPointRef, added support for BricsCAD
* [#354] fix exception in BrxCvDbHAlignment
* [#216] added workaround for invalid inherited docstring
* rework docstrings to remove invalid line endings

## v2.2.13

* [#335] this release fixes issues found in the field evaluator, see the sample for notes, it should still be considered beta

## v2.2.12

* [#335] Wrap FieldEvaluator **
* [#342] remvove Db.Extents.overlaps, use intersects
* [#346] added Entity.transparency

** FieldEvaluator is beta

## v2.2.11

* fix icompare strings, used internally, did not handle other locales properly
* fix ax AddExtrudedSolid
* added helper PyGe.Matrix3d.scale3d() returns x.length() y.length() z.length() * [#338] add Db.PlotSettingsValidator.refreshLists()
* added Db.Extents.overlaps
* improve stubs

## v2.2.10

* [#224] added optional open erased argument to database objects that were missing them
* [#331] remove debugpy.wait_for_client()
* [#90] implemented brx bim export reactor, sample needs work
* added Document.getWxWindow * made C++ conform to PerformanceRule.ruleset
* improved document locking

## v2.2.9

* [#330] fixed issue that could cause an exception during shutdown in GStarCAD

## v2.2.8

* [#226] added Graph, XrefGraph, ObjectIdGraph and nodes
* added Ed.Code.curDwgXrefGraph
* added support for purge using ObjectIdGraph
* add support for user config by copying pyrx.toml to appdata/pyrx/
* Python modules are default run with optimization_level 2, this can be overridden in config
* add PYPTREPL, shows a python console window

# v2.2.7

* Replace PYLOAD, PYRELOAD open file dialog with native windows version, cad’s did not filter correctly
* [#295] fixed regression, PYLOAD error messages were silenced
* Fix SmSheetSetMgr closeAll()
* [#292] fix print function does not display % character
* [#291] Enable sheet set fixes for BrisCAD 25.2
* Renamed conflicting wblock overload that accepts an already constructed database to wblockByRef, Python wants the same return type across overloads
* Improved versioning
* [#278] add BlockTableRecord effectiveName, also attempts to handle the effective name for BricsCAD’s parametric blocks (SR 196681)

## What's Changed

* Ruff by @gswifort in <https://github.com/CEXT-Dan/PyRx/pull/279>
* Ruff by @gswifort in <https://github.com/CEXT-Dan/PyRx/pull/280>
* Rework test_runner.py by @rdesparbes in <https://github.com/CEXT-Dan/PyRx/pull/281>
* Integrate mypy in CI by @rdesparbes in <https://github.com/CEXT-Dan/PyRx/pull/284>
* Add pytest to CI by @rdesparbes in <https://github.com/CEXT-Dan/PyRx/pull/299>

## v2.2.6

pip install cad-pyrx
python -m pip install git+<https://github.com/CEXT-Dan/PyRx.git@v2.2.5>

* [#254] show wx.ToolTip in modeless dialogs
* move from boost 1_85 boost 1_88?
* use v25.2 SDK for BricsCAD
* [#276] fix AcGsView::getSnapShot, does not pickup shademode in brx
* [#273] Add support for GStarCAD 2026
* [#165] finish Ax space

## Whats Changed

* Fix invalid syntax and symbols in PyBrxBim.pyi by @rdesparbes in <https://github.com/CEXT-Dan/PyRx/pull/256>
* Introduce Ruff in CI by @rdesparbes in <https://github.com/CEXT-Dan/PyRx/pull/261>
* fix pyrx_imp.py by @gswifort in <https://github.com/CEXT-Dan/PyRx/pull/263>
* Add subprocess calls to run 'ruff check --fix pyrx' in gen_pyi.py by @gswifort in <https://github.com/CEXT-Dan/PyRx/pull/264>
* Decouple pyi generation from RX by @rdesparbes in <https://github.com/CEXT-Dan/PyRx/pull/267>
* fix __init.py__, missing Ax, Cv, Bim, Brx by @gswifort in <https://github.com/CEXT-Dan/PyRx/pull/268>
* Fix tests not passing in test_pyi_gen.py by @rdesparbes in <https://github.com/CEXT-Dan/PyRx/pull/269>
* Fix some type hint errors reported by mypy in .pyi files by @rdesparbes in <https://github.com/CEXT-Dan/PyRx/pull/270>
* class extending BlockReference by @gswifort in <https://github.com/CEXT-Dan/PyRx/pull/272>
* Restore disabled test in test_pyi_gen.py by @rdesparbes in <https://github.com/CEXT-Dan/PyRx/pull/274>
* Remove TypeFixer by @rdesparbes in <https://github.com/CEXT-Dan/PyRx/pull/277>

## v2.2.5

* [#253] fixes the issue shuffling sys.path during loading, and is restored afterwards
* [#252] add pyc file support
* [#165] AcadMLeaderStyle, AcadMaterial, AcadDimension (and derived)

## v2.2.4

* [#246] missed AcadDocument.Save()
* [#243] add SortentsTable and AcadSortentsTable
* [#228] fix typos in Editor reactor
* [#225] improve loading sequence
* [#225] improve loading sequence
* [#165] added AcadTable, AcadDimension, AcadDimAligned

#include "stdafx.h"
#include "PyDbEnts.h"
#include "PyDbObjectId.h"
#include "PyGeLinearEnt2d.h"
#include "PyGeLinearEnt3d.h"
#include "PyGeCurve2d.h"
#include "PyGeCurve3d.h"
#include "PyDbMText.h"
#include "PyDbEval.h"
#include "PyRxOverrulableEntity.h"
#include <boost/geometry.hpp>
#include <boost/geometry/geometries/linestring.hpp>
#include <boost/geometry/geometries/point_xy.hpp>

using namespace boost::python;

#if defined(_BRXTARGET)
#include "AcConstraints3d.h"
#endif

//-----------------------------------------------------------------------------------
//PyDbBlockReference
void makePyDbBlockReferenceWrapper()
{
    constexpr const std::string_view ctords = "Overloads:\n"
        "- None: Any\n"
        "- position: PyGe.Point3d, blockTableRec: PyDb.ObjectId\n"
        "- id: PyDb.ObjectId\n"
        "- id: PyDb.ObjectId, mode: PyDb.OpenMode\n"
        "- id: PyDb.ObjectId, mode: PyDb.OpenMode, erased: bool\n";

    PyDocString DS("BlockReference");
    class_<PyDbBlockReference, bases<PyDbEntity>>("BlockReference")
        .def(init<>())
        .def(init<const PyDbObjectId&>())
        .def(init<const PyDbObjectId&, AcDb::OpenMode>())
        .def(init<const PyDbObjectId&, AcDb::OpenMode, bool>())
        .def(init<const AcGePoint3d&, const PyDbObjectId&>(DS.CTOR(ctords, 2501)))
        .def("blockTableRecord", &PyDbBlockReference::blockTableRecord, DS.ARGS(2514))
        .def("setBlockTableRecord", &PyDbBlockReference::setBlockTableRecord, DS.ARGS({ "blockId : PyDb.ObjectId" }, 2528))
        .def("position", &PyDbBlockReference::position, DS.ARGS(2525))
        .def("setPosition", &PyDbBlockReference::setPosition, DS.ARGS({ "position : PyGe.Point3d" }, 2531))
        .def("scaleFactors", &PyDbBlockReference::scaleFactors, DS.ARGS(2527))
        .def("nonAnnotationScaleFactors", &PyDbBlockReference::nonAnnotationScaleFactors, DS.ARGS(2521))
        .def("setScaleFactors", &PyDbBlockReference::setScaleFactors, DS.ARGS({ "scale : PyGe.Scale3d" }, 2533))
        .def("rotation", &PyDbBlockReference::rotation, DS.ARGS(2526))
        .def("setRotation", &PyDbBlockReference::setRotation, DS.ARGS({ "angle : float" }, 2532))
        .def("normal", &PyDbBlockReference::normal, DS.ARGS(2522))
        .def("setNormal", &PyDbBlockReference::setNormal, DS.ARGS({ "normalVector : PyGe.Vector3d" }, 2530))
        .def("blockTransform", &PyDbBlockReference::blockTransform, DS.ARGS(2515))
        .def("nonAnnotationBlockTransform", &PyDbBlockReference::nonAnnotationBlockTransform, DS.ARGS(2520))
        .def("setBlockTransform", &PyDbBlockReference::setBlockTransform, DS.ARGS({ "transform : PyGe.Matrix3d" }, 2529))
        .def("appendAttribute", &PyDbBlockReference::appendAttribute, DS.ARGS({ "attribute : PyDb.AttributeReference" }, 2512))
        .def("attributeIds", &PyDbBlockReference::attributeIds, DS.ARGS())
        .def("treatAsAcDbBlockRefForExplode", &PyDbBlockReference::treatAsAcDbBlockRefForExplode, DS.ARGS(2535))
        .def("geomExtentsBestFit", &PyDbBlockReference::geomExtentsBestFit1)
        .def("geomExtentsBestFit", &PyDbBlockReference::geomExtentsBestFit2, DS.ARGS({ "transform : PyGe.Matrix3d=PyGe.Matrix3d.kIdentity" }, 2517))
        .def("explodeToOwnerSpace", &PyDbBlockReference::explodeToOwnerSpace, DS.ARGS(2516))
        .def("getBlockName", &PyDbBlockReference::getBlockName, DS.ARGS())
        .def("effectiveName", &PyDbBlockReference::getBlockName, DS.ARGS())
        .def("attdict", &PyDbBlockReference::attdict, DS.ARGS())
        .def("attlist", &PyDbBlockReference::attlist, DS.ARGS())
        .def("hasAttributes", &PyDbBlockReference::hasAttributes, DS.ARGS())
        //Dynamic
        .def("isDynamicBlock", &PyDbBlockReference::isDynamicBlock, DS.ARGS(4216))
        .def("resetBlock", &PyDbBlockReference::resetBlock, DS.ARGS(4217))
        .def("convertToStaticBlock", &PyDbBlockReference::convertToStaticBlock1)
        .def("convertToStaticBlock", &PyDbBlockReference::convertToStaticBlock2, DS.ARGS({ "blockName : str = ..." }, 4213))
        .def("dynamicBlockTableRecord", &PyDbBlockReference::dynamicBlockTableRecord, DS.ARGS(4214))
        .def("anonymousBlockTableRecord", &PyDbBlockReference::anonymousBlockTableRecord, DS.ARGS(4211))
        .def("getBlockProperties", &PyDbBlockReference::getBlockProperties, DS.ARGS(4215))

        .def("className", &PyDbBlockReference::className, DS.SARGS()).staticmethod("className")
        .def("desc", &PyDbBlockReference::desc, DS.SARGS(15560)).staticmethod("desc")
        .def("cloneFrom", &PyDbBlockReference::cloneFrom, DS.SARGS({ "otherObject: PyRx.RxObject" })).staticmethod("cloneFrom")
        .def("cast", &PyDbBlockReference::cast, DS.SARGS({ "otherObject: PyRx.RxObject" })).staticmethod("cast")
        ;
}

PyDbBlockReference::PyDbBlockReference()
    : PyDbBlockReference(new AcDbBlockReference(), true)
{
}

PyDbBlockReference::PyDbBlockReference(const AcGePoint3d& position, const PyDbObjectId& blockTableRec)
    : PyDbBlockReference(new AcDbBlockReference(position, blockTableRec.m_id), true)
{
}

PyDbBlockReference::PyDbBlockReference(AcDbBlockReference* ptr, bool autoDelete)
    : PyDbEntity(ptr, autoDelete)
{
}

PyDbBlockReference::PyDbBlockReference(const PyDbObjectId& id)
    : PyDbBlockReference(id, AcDb::OpenMode::kForRead)
{
}

PyDbBlockReference::PyDbBlockReference(const PyDbObjectId& id, AcDb::OpenMode mode)
    : PyDbEntity(openAcDbObject<AcDbBlockReference>(id, mode), false)
{
}

PyDbBlockReference::PyDbBlockReference(const PyDbObjectId& id, AcDb::OpenMode mode, bool erased)
    : PyDbEntity(openAcDbObject<AcDbBlockReference>(id, mode, erased), false)
{
}

PyDbObjectId PyDbBlockReference::blockTableRecord() const
{
    return PyDbObjectId(impObj()->blockTableRecord());
}

void PyDbBlockReference::setBlockTableRecord(const PyDbObjectId& val) const
{
    return PyThrowBadEs(impObj()->setBlockTableRecord(val.m_id));
}

AcGePoint3d PyDbBlockReference::position() const
{
    return impObj()->position();
}

void PyDbBlockReference::setPosition(const AcGePoint3d& val) const
{
    PyThrowBadEs(impObj()->setPosition(val));
}

AcGeScale3d PyDbBlockReference::scaleFactors() const
{
    return impObj()->scaleFactors();
}

AcGeScale3d PyDbBlockReference::nonAnnotationScaleFactors() const
{
    return impObj()->nonAnnotationScaleFactors();
}

void PyDbBlockReference::setScaleFactors(const AcGeScale3d& scale) const
{
    return PyThrowBadEs(impObj()->setScaleFactors(scale));
}

double PyDbBlockReference::rotation() const
{
    return impObj()->rotation();
}

void PyDbBlockReference::setRotation(double newVal) const
{
    return PyThrowBadEs(impObj()->setRotation(newVal));
}

AcGeVector3d PyDbBlockReference::normal() const
{
    return impObj()->normal();
}

void PyDbBlockReference::setNormal(const AcGeVector3d& newVal) const
{
    return PyThrowBadEs(impObj()->setNormal(newVal));
}

AcGeMatrix3d PyDbBlockReference::blockTransform() const
{
    return impObj()->blockTransform();
}

AcGeMatrix3d PyDbBlockReference::nonAnnotationBlockTransform() const
{
    return impObj()->nonAnnotationBlockTransform();
}

void PyDbBlockReference::setBlockTransform(const AcGeMatrix3d& val) const
{
    return PyThrowBadEs(impObj()->setBlockTransform(val));
}

PyDbObjectId PyDbBlockReference::appendAttribute(PyDbAttribute& att) const
{
    PyDbObjectId id;
    PyThrowBadEs(impObj()->appendAttribute(id.m_id, att.impObj()));
    return id;
}

boost::python::list PyDbBlockReference::attributeIds() const
{
    PyAutoLockGIL lock;
    boost::python::list ids;
    for (AcDbObjectIteratorUPtr iter(impObj()->attributeIterator()); !iter->done(); iter->step())
        ids.append(PyDbObjectId(iter->objectId()));
    return ids;
}

boost::python::dict PyDbBlockReference::attdict() const
{
    PyAutoLockGIL lock;
    boost::python::dict pydict;
    for (AcDbObjectIteratorUPtr iter(impObj()->attributeIterator()); !iter->done(); iter->step())
    {
        AcDbAttributePointer attref(iter->objectId());
        if (attref.openStatus() == eOk)
            pydict[wstr_to_utf8(attref->tagConst())] = wstr_to_utf8(attref->textStringConst());
    }
    return pydict;
}

boost::python::list PyDbBlockReference::attlist() const
{
    PyAutoLockGIL lock;
    boost::python::list pylist;
    for (AcDbObjectIteratorUPtr iter(impObj()->attributeIterator()); !iter->done(); iter->step())
    {
        AcDbAttributePointer attref(iter->objectId());
        if (attref.openStatus() == eOk)
            pylist.append(boost::python::make_tuple(wstr_to_utf8(attref->tagConst()), wstr_to_utf8(attref->textStringConst())));
    }
    return pylist;
}

Adesk::Boolean PyDbBlockReference::treatAsAcDbBlockRefForExplode() const
{
    return impObj()->treatAsAcDbBlockRefForExplode();
}

AcDbExtents PyDbBlockReference::geomExtentsBestFit1() const
{
    return geomExtentsBestFit2(AcGeMatrix3d::kIdentity);
}

AcDbExtents PyDbBlockReference::geomExtentsBestFit2(const AcGeMatrix3d& parentXform) const
{
    AcDbExtents ex;
    PyThrowBadEs(impObj()->geomExtentsBestFit(ex, parentXform));
    return ex;
}

void PyDbBlockReference::explodeToOwnerSpace() const
{
    return PyThrowBadEs(impObj()->explodeToOwnerSpace());
}

std::string PyDbBlockReference::getBlockName() const
{
    AcString name;
    AcDbDynBlockReference dynBlk(impObj()->objectId());
    if (dynBlk.isDynamicBlock())
    {
        AcDbBlockTableRecordPointer bBlock(dynBlk.dynamicBlockTableRecord());
        PyThrowBadEs(bBlock.openStatus());
        PyThrowBadEs(bBlock->getName(name));
    }
    else
    {
        AcDbBlockTableRecordPointer bBlock(impObj()->blockTableRecord());
        PyThrowBadEs(bBlock.openStatus());
#if defined (_BRXTARGET) //related to (SR196681) parametric block
        if (bBlock->isAnonymous())
        {
            if (AcString efname = acdbEffectiveBlockRefName(impObj()->objectId()); !efname.isEmpty())
                return wstr_to_utf8(efname);
        }
#endif
        PyThrowBadEs(bBlock->getName(name));
    }
    return wstr_to_utf8(name);
}

bool PyDbBlockReference::hasAttributes() const
{
    AcDbObjectIteratorUPtr iter(impObj()->attributeIterator());
    return !iter->done();
}

bool PyDbBlockReference::isDynamicBlock() const
{
    if (impObj()->isWriteEnabled())
        PyThrowBadEs(eWasOpenForWrite);
    AcDbDynBlockReference dyn(impObj()->objectId());
    return dyn.isDynamicBlock();
}

void PyDbBlockReference::resetBlock() const
{
    if (impObj()->isWriteEnabled())
        PyThrowBadEs(eWasOpenForWrite);
    AcDbDynBlockReference dyn(impObj()->objectId());
    if (!dyn.isDynamicBlock())
        PyThrowBadEs(eNotThatKindOfClass);
    PyThrowBadEs(dyn.resetBlock());
}

void PyDbBlockReference::convertToStaticBlock1() const
{
    if (impObj()->isWriteEnabled())
        PyThrowBadEs(eWasOpenForWrite);
    AcDbDynBlockReference dyn(impObj()->objectId());
    if (!dyn.isDynamicBlock())
        PyThrowBadEs(eNotThatKindOfClass);
    PyThrowBadEs(dyn.convertToStaticBlock());
}

void PyDbBlockReference::convertToStaticBlock2(const std::string& newBlockName) const
{
    if (impObj()->isWriteEnabled())
        PyThrowBadEs(eWasOpenForWrite);
    AcDbDynBlockReference dyn(impObj()->objectId());
    if (!dyn.isDynamicBlock())
        PyThrowBadEs(eNotThatKindOfClass);
    PyThrowBadEs(dyn.convertToStaticBlock(utf8_to_wstr(newBlockName).c_str()));
}

PyDbObjectId PyDbBlockReference::dynamicBlockTableRecord() const
{
    if (impObj()->isWriteEnabled())
        PyThrowBadEs(eWasOpenForWrite);
    AcDbDynBlockReference dyn(impObj()->objectId());
    if (!dyn.isDynamicBlock())
        PyThrowBadEs(eNotThatKindOfClass);
    return PyDbObjectId{ dyn.dynamicBlockTableRecord() };
}

PyDbObjectId PyDbBlockReference::anonymousBlockTableRecord() const
{
    if (impObj()->isWriteEnabled())
        PyThrowBadEs(eWasOpenForWrite);
    AcDbDynBlockReference dyn(impObj()->objectId());
    if (!dyn.isDynamicBlock())
        PyThrowBadEs(eNotThatKindOfClass);
    return PyDbObjectId{ dyn.anonymousBlockTableRecord() };
}

boost::python::list PyDbBlockReference::getBlockProperties() const
{
    if (impObj()->isWriteEnabled())
        PyThrowBadEs(eWasOpenForWrite);
    AcDbDynBlockReference dyn(impObj()->objectId());
    if (!dyn.isDynamicBlock())
        PyThrowBadEs(eNotThatKindOfClass);
    PyAutoLockGIL lock;
    boost::python::list pyList;
    AcDbDynBlockReferencePropertyArray properties;
    dyn.getBlockProperties(properties);
    for (const auto& item : properties)
        pyList.append(PyDbDynBlockReferenceProperty(item));
    return pyList;
}

std::string PyDbBlockReference::className()
{
    return "AcDbBlockReference";
}

PyRxClass PyDbBlockReference::desc()
{
    return PyRxClass(AcDbBlockReference::desc(), false);
}

PyDbBlockReference PyDbBlockReference::cloneFrom(const PyRxObject& src)
{
    return PyDbObjectCloneFrom<PyDbBlockReference, AcDbBlockReference>(src);
}

PyDbBlockReference PyDbBlockReference::cast(const PyRxObject& src)
{
    return PyDbObjectCast<PyDbBlockReference>(src);
}

AcDbBlockReference* PyDbBlockReference::impObj(const std::source_location& src /*= std::source_location::current()*/) const
{
    if (m_pyImp == nullptr) [[unlikely]] {
        throw PyNullObject(src);
    }
    return static_cast<AcDbBlockReference*>(m_pyImp.get());
}

//-----------------------------------------------------------------------------------
//PyDbDynBlockReference
void makePyDbDynBlockReferenceWrapper() //TODO: Make test
{
    PyDocString DS("DynBlockReference");
    class_<PyDbDynBlockReference>("DynBlockReference", no_init)
        .def(init<const PyDbObjectId&>(DS.ARGS({ "blockId :  PyDb.ObjectId" }, 4192)))
        .def("isDynamicBlock", &PyDbDynBlockReference::isDynamicBlock1, DS.ARGS(4216))
        .def("blockId", &PyDbDynBlockReference::blockId, DS.ARGS(4212))
        .def("resetBlock", &PyDbDynBlockReference::resetBlock, DS.ARGS(4217))
        .def("convertToStaticBlock", &PyDbDynBlockReference::convertToStaticBlock1)
        .def("convertToStaticBlock", &PyDbDynBlockReference::convertToStaticBlock2, DS.ARGS({ "blockName : str = ..." }, 4213))
        .def("dynamicBlockTableRecord", &PyDbDynBlockReference::dynamicBlockTableRecord, DS.ARGS(4214))
        .def("anonymousBlockTableRecord", &PyDbDynBlockReference::anonymousBlockTableRecord, DS.ARGS(4211))
        .def("getBlockProperties", &PyDbDynBlockReference::getBlockProperties, DS.ARGS(4215))
        .def("getIsDynamicBlock", &PyDbDynBlockReference::isDynamicBlock2, DS.SARGS({ "otherObject:  PyDb.ObjectId" })).staticmethod("getIsDynamicBlock")
        .def("className", &PyDbDynBlockReference::className, DS.SARGS()).staticmethod("className")
        ;
}

PyDbDynBlockReference::PyDbDynBlockReference(const PyDbObjectId& id)
    : m_imp(new AcDbDynBlockReference(id.m_id))
{
}

bool PyDbDynBlockReference::isDynamicBlock1() const
{
    return impObj()->isDynamicBlock();
}

PyDbObjectId PyDbDynBlockReference::blockId() const
{
    return PyDbObjectId(impObj()->blockId());
}

void PyDbDynBlockReference::resetBlock() const
{
    return PyThrowBadEs(impObj()->resetBlock());
}

void PyDbDynBlockReference::convertToStaticBlock1() const
{
    return PyThrowBadEs(impObj()->convertToStaticBlock());
}

void PyDbDynBlockReference::convertToStaticBlock2(const std::string& newBlockName) const
{
    return PyThrowBadEs(impObj()->convertToStaticBlock(utf8_to_wstr(newBlockName).c_str()));
}

PyDbObjectId PyDbDynBlockReference::dynamicBlockTableRecord() const
{
    return PyDbObjectId(impObj()->dynamicBlockTableRecord());
}

PyDbObjectId PyDbDynBlockReference::anonymousBlockTableRecord() const
{
    return PyDbObjectId(impObj()->anonymousBlockTableRecord());
}

boost::python::list PyDbDynBlockReference::getBlockProperties() const
{
    PyAutoLockGIL lock;
    boost::python::list pyList;
    AcDbDynBlockReferencePropertyArray properties;
    impObj()->getBlockProperties(properties);
    for (const auto& item : properties)
        pyList.append(PyDbDynBlockReferenceProperty(item));
    return pyList;
}

bool PyDbDynBlockReference::isDynamicBlock2(const PyDbObjectId& blockTableRecordId)
{
    return AcDbDynBlockReference::isDynamicBlock(blockTableRecordId.m_id);
}

std::string PyDbDynBlockReference::className()
{
    return "AcDbDynBlockReference";
}

AcDbDynBlockReference* PyDbDynBlockReference::impObj(const std::source_location& src /*= std::source_location::current()*/) const
{
    if (m_imp == nullptr) [[unlikely]] {
        throw PyNullObject(src);
    }
    return static_cast<AcDbDynBlockReference*>(m_imp.get());
}

//-----------------------------------------------------------------------------------
//DbMInsertBlock
void makePyDbMInsertBlockeWrapper()
{
    constexpr const std::string_view ctords = "Overloads:\n"
        "- None: Any\n"
        "- position: PyGe.Point3d, blockTableRec: PyDb.ObjectId, columns: int, rows: int, colSpacing: float, rowSpacing: float\n"
        "- id: PyDb.ObjectId\n"
        "- id: PyDb.ObjectId, mode: PyDb.OpenMode\n"
        "- id: PyDb.ObjectId, mode: PyDb.OpenMode, erased: bool\n";

    PyDocString DS("MInsertBlock");
    class_<PyDbMInsertBlock, bases<PyDbBlockReference>>("MInsertBlock")
        .def(init<>())
        .def(init<AcGePoint3d&, const PyDbObjectId&, Adesk::UInt16, Adesk::UInt16, double, double>())
        .def(init<const PyDbObjectId&>())
        .def(init<const PyDbObjectId&, AcDb::OpenMode>())
        .def(init<const PyDbObjectId&, AcDb::OpenMode, bool>(DS.CTOR(ctords, 6409)))
        .def("columns", &PyDbMInsertBlock::columns, DS.ARGS(6411))
        .def("setColumns", &PyDbMInsertBlock::setColumns, DS.ARGS({ "columnCount : int" }, 6415))
        .def("rows", &PyDbMInsertBlock::rows, DS.ARGS(6413))
        .def("setRows", &PyDbMInsertBlock::setRows, DS.ARGS({ "rowCount : int" }, 6417))
        .def("columnSpacing", &PyDbMInsertBlock::columnSpacing, DS.ARGS(6412))
        .def("setColumnSpacing", &PyDbMInsertBlock::setColumnSpacing, DS.ARGS({ "spacing : float" }, 6416))
        .def("rowSpacing", &PyDbMInsertBlock::rowSpacing, DS.ARGS(6414))
        .def("setRowSpacing", &PyDbMInsertBlock::setRowSpacing, DS.ARGS({ "spacing : float" }, 6418))
        .def("className", &PyDbMInsertBlock::className, DS.SARGS()).staticmethod("className")
        .def("desc", &PyDbMInsertBlock::desc, DS.SARGS(15560)).staticmethod("desc")
        .def("cloneFrom", &PyDbMInsertBlock::cloneFrom, DS.SARGS({ "otherObject: PyRx.RxObject" })).staticmethod("cloneFrom")
        .def("cast", &PyDbMInsertBlock::cast, DS.SARGS({ "otherObject: PyRx.RxObject" })).staticmethod("cast")
        ;
}

PyDbMInsertBlock::PyDbMInsertBlock()
    : PyDbMInsertBlock(new AcDbMInsertBlock(), true)
{
}

PyDbMInsertBlock::PyDbMInsertBlock(const AcGePoint3d& position, const PyDbObjectId& blockTableRec, Adesk::UInt16 columns, Adesk::UInt16 rows, double colSpacing, double rowSpacing)
    : PyDbMInsertBlock(new AcDbMInsertBlock(position, blockTableRec.m_id, columns, rows, colSpacing, rowSpacing), true)
{
}

PyDbMInsertBlock::PyDbMInsertBlock(const PyDbObjectId& id)
    : PyDbMInsertBlock(id, AcDb::OpenMode::kForRead)
{
}

PyDbMInsertBlock::PyDbMInsertBlock(const PyDbObjectId& id, AcDb::OpenMode mode)
    : PyDbBlockReference(openAcDbObject<AcDbMInsertBlock>(id, mode), false)
{
}

PyDbMInsertBlock::PyDbMInsertBlock(const PyDbObjectId& id, AcDb::OpenMode mode, bool erased)
    : PyDbBlockReference(openAcDbObject<AcDbMInsertBlock>(id, mode, erased), false)
{
}

PyDbMInsertBlock::PyDbMInsertBlock(AcDbMInsertBlock* ptr, bool autoDelete)
    : PyDbBlockReference(ptr, autoDelete)
{
}

Adesk::UInt16 PyDbMInsertBlock::columns() const
{
    return impObj()->columns();
}

void PyDbMInsertBlock::setColumns(Adesk::UInt16 val) const
{
    return PyThrowBadEs(impObj()->setColumns(val));
}

Adesk::UInt16 PyDbMInsertBlock::rows() const
{
    return impObj()->rows();
}

void PyDbMInsertBlock::setRows(Adesk::UInt16 val) const
{
    return PyThrowBadEs(impObj()->setRows(val));
}

double PyDbMInsertBlock::columnSpacing() const
{
    return impObj()->columnSpacing();
}

void PyDbMInsertBlock::setColumnSpacing(double val) const
{
    return PyThrowBadEs(impObj()->setColumnSpacing(val));
}

double PyDbMInsertBlock::rowSpacing() const
{
    return impObj()->rowSpacing();
}

void PyDbMInsertBlock::setRowSpacing(double val) const
{
    return PyThrowBadEs(impObj()->setRowSpacing(val));
}

std::string PyDbMInsertBlock::className()
{
    return "AcDbMInsertBlock";
}

PyRxClass PyDbMInsertBlock::desc()
{
    return PyRxClass(AcDbMInsertBlock::desc(), false);
}

PyDbMInsertBlock PyDbMInsertBlock::cloneFrom(const PyRxObject& src)
{
    return PyDbObjectCloneFrom<PyDbMInsertBlock, AcDbMInsertBlock>(src);
}

PyDbMInsertBlock PyDbMInsertBlock::cast(const PyRxObject& src)
{
    return PyDbObjectCast<PyDbMInsertBlock>(src);
}

AcDbMInsertBlock* PyDbMInsertBlock::impObj(const std::source_location& src /*= std::source_location::current()*/) const
{
    if (m_pyImp == nullptr) [[unlikely]] {
        throw PyNullObject(src);
    }
    return static_cast<AcDbMInsertBlock*>(m_pyImp.get());
}

//-------------------------------------------------------------------------------------------------------------
//PyDbVertex
void makePyDbVertexWrapper()
{
    constexpr const std::string_view ctords = "Overloads:\n"
        "- None: Any\n"
        "- id: PyDb.ObjectId\n"
        "- id: PyDb.ObjectId, mode: PyDb.OpenMode\n"
        "- id: PyDb.ObjectId, mode: PyDb.OpenMode, erased: bool\n";

    PyDocString DS("Vertex");
    class_<PyDbVertex, bases<PyDbEntity>>("Vertex")
        .def(init<>())
        .def(init<const PyDbObjectId&>())
        .def(init<const PyDbObjectId&, AcDb::OpenMode>())
        .def(init<const PyDbObjectId&, AcDb::OpenMode, bool>(DS.CTOR(ctords, 9921)))
        .def("className", &PyDbVertex::className, DS.SARGS()).staticmethod("className")
        .def("desc", &PyDbVertex::desc, DS.SARGS(15560)).staticmethod("desc")
        .def("cloneFrom", &PyDbVertex::cloneFrom, DS.SARGS({ "otherObject: PyRx.RxObject" })).staticmethod("cloneFrom")
        .def("cast", &PyDbVertex::cast, DS.SARGS({ "otherObject: PyRx.RxObject" })).staticmethod("cast")
        ;
}

PyDbVertex::PyDbVertex()
    : PyDbEntity(new AcDbVertex(), true)
{
}

PyDbVertex::PyDbVertex(AcDbVertex* ptr, bool autoDelete)
    : PyDbEntity(ptr, autoDelete)
{
}

PyDbVertex::PyDbVertex(const PyDbObjectId& id, AcDb::OpenMode mode)
    : PyDbEntity(openAcDbObject<AcDbVertex>(id, mode), false)
{
}

PyDbVertex::PyDbVertex(const PyDbObjectId& id)
    : PyDbVertex(id, AcDb::OpenMode::kForRead)
{
}

PyDbVertex::PyDbVertex(const PyDbObjectId& id, AcDb::OpenMode mode, bool erased)
    : PyDbEntity(openAcDbObject<AcDbVertex>(id, mode, erased), false)
{
}

std::string PyDbVertex::className()
{
    return "AcDbVertex";
}

PyRxClass PyDbVertex::desc()
{
    return PyRxClass(AcDbVertex::desc(), false);
}

PyDbVertex PyDbVertex::cloneFrom(const PyRxObject& src)
{
    return PyDbObjectCloneFrom<PyDbVertex, AcDbVertex>(src);
}

PyDbVertex PyDbVertex::cast(const PyRxObject& src)
{
    return PyDbObjectCast<PyDbVertex>(src);
}

AcDbVertex* PyDbVertex::impObj(const std::source_location& src /*= std::source_location::current()*/) const
{
    if (m_pyImp == nullptr) [[unlikely]] {
        throw PyNullObject(src);
    }
    return static_cast<AcDbVertex*>(m_pyImp.get());
}

//-------------------------------------------------------------------------------------------------------------
//PyDb2dVertex
void makePyDb2dVertexWrapper()
{
    constexpr const std::string_view ctords = "Overloads:\n"
        "- None: Any\n"
        "- pos : PyGe.Point3d, bulge: float, startWidth: float, endWidth: float, tangent:float, vertexId: int\n"
        "- id: PyDb.ObjectId\n"
        "- id: PyDb.ObjectId, mode: PyDb.OpenMode\n"
        "- id: PyDb.ObjectId, mode: PyDb.OpenMode, erased: bool\n";

    PyDocString DS("Vertex2d");
    class_<PyDb2dVertex, bases<PyDbVertex>>("Vertex2d")
        .def(init<>())
        .def(init<const AcGePoint3d&>())
#if !defined(_BRXTARGET270)
        .def(init<const AcGePoint3d&, double, double, double, double, Adesk::Int32>())
#endif
        .def(init<const PyDbObjectId&>())
        .def(init<const PyDbObjectId&, AcDb::OpenMode>())
        .def(init<const PyDbObjectId&, AcDb::OpenMode, bool>(DS.CTOR(ctords, 1196)))
        .def("vertexType", &PyDb2dVertex::vertexType, DS.ARGS(1212))
        .def("position", &PyDb2dVertex::position, DS.ARGS(1202))
        .def("setPosition", &PyDb2dVertex::setPosition, DS.ARGS({ "point : PyGe.Point3d" }, 1205))
        .def("startWidth", &PyDb2dVertex::startWidth, DS.ARGS(1209))
        .def("setStartWidth", &PyDb2dVertex::setStartWidth, DS.ARGS({ "width : float" }, 1206))
        .def("endWidth", &PyDb2dVertex::endWidth, DS.ARGS(1199))
        .def("setEndWidth", &PyDb2dVertex::setEndWidth, DS.ARGS({ "width : float" }, 1204))
        .def("bulge", &PyDb2dVertex::bulge, DS.ARGS(1198))
        .def("setBulge", &PyDb2dVertex::setBulge, DS.ARGS({ "bulge : float" }, 1203))
        .def("isTangentUsed", &PyDb2dVertex::isTangentUsed, DS.ARGS(1201))
        .def("useTangent", &PyDb2dVertex::useTangent, DS.ARGS(1211))
        .def("ignoreTangent", &PyDb2dVertex::ignoreTangent, DS.ARGS(1200))
        .def("setTangentUsed", &PyDb2dVertex::setTangentUsed, DS.ARGS({ "use : bool" }, 1208))
        .def("tangent", &PyDb2dVertex::tangent, DS.ARGS(1210))
        .def("setTangent", &PyDb2dVertex::setTangent, DS.ARGS({ "angle : float" }, 1207))
        .def("setVertexIdentifier", &PyDb2dVertex::setVertexIdentifier, DS.ARGS({ "identifier : int" }))
        .def("vertexIdentifier", &PyDb2dVertex::vertexIdentifier, DS.ARGS())
        .def("className", &PyDb2dVertex::className, DS.SARGS()).staticmethod("className")
        .def("desc", &PyDb2dVertex::desc, DS.SARGS(15560)).staticmethod("desc")
        .def("cloneFrom", &PyDb2dVertex::cloneFrom, DS.SARGS({ "otherObject: PyRx.RxObject" })).staticmethod("cloneFrom")
        .def("cast", &PyDb2dVertex::cast, DS.SARGS({ "otherObject: PyRx.RxObject" })).staticmethod("cast")
        ;
}

PyDb2dVertex::PyDb2dVertex()
    : PyDb2dVertex(new AcDb2dVertex(), true)
{
}

PyDb2dVertex::PyDb2dVertex(const AcGePoint3d& pos)
    : PyDb2dVertex(new AcDb2dVertex(pos), true)
{
}

#if !defined(_BRXTARGET270)
PyDb2dVertex::PyDb2dVertex(const AcGePoint3d& pos, double bulge, double startWidth, double endWidth, double tangent, Adesk::Int32 vertexIdentifier)
    : PyDb2dVertex(new AcDb2dVertex(pos, bulge, startWidth, endWidth, tangent, vertexIdentifier), true)
{
}
#endif

PyDb2dVertex::PyDb2dVertex(AcDb2dVertex* ptr, bool autoDelete)
    : PyDbVertex(ptr, autoDelete)
{
}

PyDb2dVertex::PyDb2dVertex(const PyDbObjectId& id, AcDb::OpenMode mode)
    : PyDbVertex(openAcDbObject<AcDb2dVertex>(id, mode), false)
{
}

PyDb2dVertex::PyDb2dVertex(const PyDbObjectId& id)
    : PyDb2dVertex(id, AcDb::OpenMode::kForRead)
{
}

PyDb2dVertex::PyDb2dVertex(const PyDbObjectId& id, AcDb::OpenMode mode, bool erased)
    : PyDbVertex(openAcDbObject<AcDb2dVertex>(id, mode, erased), false)
{
}

AcDb::Vertex2dType PyDb2dVertex::vertexType() const
{
    return impObj()->vertexType();
}

AcGePoint3d PyDb2dVertex::position() const
{
    return impObj()->position();
}

void PyDb2dVertex::setPosition(const AcGePoint3d& val) const
{
    return PyThrowBadEs(impObj()->setPosition(val));
}

double PyDb2dVertex::startWidth() const
{
    return impObj()->startWidth();
}

void PyDb2dVertex::setStartWidth(double newVal) const
{
    return PyThrowBadEs(impObj()->setStartWidth(newVal));
}

double PyDb2dVertex::endWidth() const
{
    return impObj()->endWidth();
}

void PyDb2dVertex::setEndWidth(double newVal) const
{
    return PyThrowBadEs(impObj()->setEndWidth(newVal));
}

double PyDb2dVertex::bulge() const
{
    return impObj()->bulge();
}

void PyDb2dVertex::setBulge(double newVal) const
{
    return PyThrowBadEs(impObj()->setBulge(newVal));
}

Adesk::Boolean PyDb2dVertex::isTangentUsed() const
{
    return impObj()->isTangentUsed();
}

void PyDb2dVertex::useTangent() const
{
    return PyThrowBadEs(impObj()->useTangent());
}

void PyDb2dVertex::ignoreTangent() const
{
    return PyThrowBadEs(impObj()->ignoreTangent());
}

void PyDb2dVertex::setTangentUsed(Adesk::Boolean val) const
{
#if defined(_BRXTARGET270)
    throw PyNotimplementedByHost();
#else
    return PyThrowBadEs(impObj()->setTangentUsed(val));
#endif
}

double PyDb2dVertex::tangent() const
{
    return impObj()->tangent();
}

void PyDb2dVertex::setTangent(double newVal) const
{
    return PyThrowBadEs(impObj()->setTangent(newVal));
}

void PyDb2dVertex::setVertexIdentifier(Adesk::Int32 suggestedValue) const
{
#if defined(_BRXTARGET270)
    throw PyNotimplementedByHost();
#else
    return PyThrowBadEs(impObj()->setVertexIdentifier(suggestedValue));
#endif
}

int PyDb2dVertex::vertexIdentifier() const
{
#if defined(_BRXTARGET270)
    throw PyNotimplementedByHost();
#else
    return impObj()->vertexIdentifier();
#endif
}

std::string PyDb2dVertex::className()
{
    return "AcDb2dVertex";
}

PyRxClass PyDb2dVertex::desc()
{
    return PyRxClass(AcDb2dVertex::desc(), false);
}

PyDb2dVertex PyDb2dVertex::cloneFrom(const PyRxObject& src)
{
    return PyDbObjectCloneFrom<PyDb2dVertex, AcDb2dVertex>(src);
}

PyDb2dVertex PyDb2dVertex::cast(const PyRxObject& src)
{
    return PyDbObjectCast<PyDb2dVertex>(src);
}

AcDb2dVertex* PyDb2dVertex::impObj(const std::source_location& src /*= std::source_location::current()*/) const
{
    if (m_pyImp == nullptr) [[unlikely]] {
        throw PyNullObject(src);
    }
    return static_cast<AcDb2dVertex*>(m_pyImp.get());
}

//-------------------------------------------------------------------------------------------------------------
//AcDb3dPolylineVertex
void makePyDb3dPolylineVertexWrapper()
{
    constexpr const std::string_view ctords = "Overloads:\n"
        "- None: Any\n"
        "- pos: PyGe.Point3d\n"
        "- id: PyDb.ObjectId\n"
        "- id: PyDb.ObjectId, mode: PyDb.OpenMode\n"
        "- id: PyDb.ObjectId, mode: PyDb.OpenMode, erased: bool\n";

    PyDocString DS("Polyline3dVertex");
    class_<PyDb3dPolylineVertex, bases<PyDbVertex>>("Polyline3dVertex")
        .def(init<>())
        .def(init<const AcGePoint3d&>())
        .def(init<const PyDbObjectId&>())
        .def(init<const PyDbObjectId&, AcDb::OpenMode>())
        .def(init<const PyDbObjectId&, AcDb::OpenMode, bool>(DS.CTOR(ctords, 1231)))
        .def("vertexType", &PyDb3dPolylineVertex::vertexType, DS.ARGS(1235))
        .def("position", &PyDb3dPolylineVertex::position, DS.ARGS(1233))
        .def("setPosition", &PyDb3dPolylineVertex::setPosition, DS.ARGS({ "point: PyGe.Point3d" }, 1234))
        .def("className", &PyDb3dPolylineVertex::className, DS.SARGS()).staticmethod("className")
        .def("desc", &PyDb3dPolylineVertex::desc, DS.SARGS(15560)).staticmethod("desc")
        .def("cloneFrom", &PyDb3dPolylineVertex::cloneFrom, DS.SARGS({ "otherObject: PyRx.RxObject" })).staticmethod("cloneFrom")
        .def("cast", &PyDb3dPolylineVertex::cast, DS.SARGS({ "otherObject: PyRx.RxObject" })).staticmethod("cast")
        ;
}

PyDb3dPolylineVertex::PyDb3dPolylineVertex()
    : PyDb3dPolylineVertex(new AcDb3dPolylineVertex(), true)
{
}

PyDb3dPolylineVertex::PyDb3dPolylineVertex(const AcGePoint3d& pos)
    : PyDb3dPolylineVertex(new AcDb3dPolylineVertex(pos), true)
{
}

PyDb3dPolylineVertex::PyDb3dPolylineVertex(AcDb3dPolylineVertex* ptr, bool autoDelete)
    : PyDbVertex(ptr, autoDelete)
{
}

PyDb3dPolylineVertex::PyDb3dPolylineVertex(const PyDbObjectId& id, AcDb::OpenMode mode)
    : PyDbVertex(openAcDbObject<AcDb3dPolylineVertex>(id, mode), false)
{
}

PyDb3dPolylineVertex::PyDb3dPolylineVertex(const PyDbObjectId& id)
    : PyDb3dPolylineVertex(id, AcDb::OpenMode::kForRead)
{
}

PyDb3dPolylineVertex::PyDb3dPolylineVertex(const PyDbObjectId& id, AcDb::OpenMode mode, bool erased)
    : PyDbVertex(openAcDbObject<AcDb3dPolylineVertex>(id, mode, erased), false)
{
}

AcDb::Vertex3dType PyDb3dPolylineVertex::vertexType() const
{
    return impObj()->vertexType();
}

AcGePoint3d PyDb3dPolylineVertex::position() const
{
    return impObj()->position();
}

void PyDb3dPolylineVertex::setPosition(const AcGePoint3d& val) const
{
    return PyThrowBadEs(impObj()->setPosition(val));
}

std::string PyDb3dPolylineVertex::className()
{
    return "AcDb3dPolylineVertex";
}

PyRxClass PyDb3dPolylineVertex::desc()
{
    return PyRxClass(AcDb3dPolylineVertex::desc(), false);
}

PyDb3dPolylineVertex PyDb3dPolylineVertex::cloneFrom(const PyRxObject& src)
{
    return PyDbObjectCloneFrom<PyDb3dPolylineVertex, AcDb3dPolylineVertex>(src);
}

PyDb3dPolylineVertex PyDb3dPolylineVertex::cast(const PyRxObject& src)
{
    return PyDbObjectCast<PyDb3dPolylineVertex>(src);
}

AcDb3dPolylineVertex* PyDb3dPolylineVertex::impObj(const std::source_location& src /*= std::source_location::current()*/) const
{
    if (m_pyImp == nullptr) [[unlikely]] {
        throw PyNullObject(src);
    }
    return static_cast<AcDb3dPolylineVertex*>(m_pyImp.get());
}

//-------------------------------------------------------------------------------------------------------------
//AcDbPolygonMeshVertex
void makePyDbPolygonMeshVertexWrapper()
{
    constexpr const std::string_view ctords = "Overloads:\n"
        "- None: Any\n"
        "- pos: PyGe.Point3d\n"
        "- id: PyDb.ObjectId\n"
        "- id: PyDb.ObjectId, mode: PyDb.OpenMode\n"
        "- id: PyDb.ObjectId, mode: PyDb.OpenMode, erased: bool\n";

    PyDocString DS("PolygonMeshVertex");
    class_<PyDbPolygonMeshVertex, bases<PyDbVertex>>("PolygonMeshVertex")
        .def(init<>())
        .def(init<const AcGePoint3d&>())
        .def(init<const PyDbObjectId&>())
        .def(init<const PyDbObjectId&, AcDb::OpenMode>())
        .def(init<const PyDbObjectId&, AcDb::OpenMode, bool>(DS.CTOR(ctords, 7791)))
        .def("vertexType", &PyDbPolygonMeshVertex::vertexType, DS.ARGS(7795))
        .def("position", &PyDbPolygonMeshVertex::position, DS.ARGS(7793))
        .def("setPosition", &PyDbPolygonMeshVertex::setPosition, DS.ARGS({ "point : PyGe.Point3d" }, 7794))
        .def("className", &PyDbPolygonMeshVertex::className, DS.SARGS()).staticmethod("className")
        .def("desc", &PyDbPolygonMeshVertex::desc, DS.SARGS(15560)).staticmethod("desc")
        .def("cloneFrom", &PyDbPolygonMeshVertex::cloneFrom, DS.SARGS({ "otherObject: PyRx.RxObject" })).staticmethod("cloneFrom")
        .def("cast", &PyDbPolygonMeshVertex::cast, DS.SARGS({ "otherObject: PyRx.RxObject" })).staticmethod("cast")
        ;
}

PyDbPolygonMeshVertex::PyDbPolygonMeshVertex()
    : PyDbPolygonMeshVertex(new AcDbPolygonMeshVertex(), true)
{
}

PyDbPolygonMeshVertex::PyDbPolygonMeshVertex(const AcGePoint3d& pos)
    : PyDbPolygonMeshVertex(new AcDbPolygonMeshVertex(pos), true)
{
}

PyDbPolygonMeshVertex::PyDbPolygonMeshVertex(AcDbPolygonMeshVertex* ptr, bool autoDelete)
    : PyDbVertex(ptr, autoDelete)
{
}

PyDbPolygonMeshVertex::PyDbPolygonMeshVertex(const PyDbObjectId& id, AcDb::OpenMode mode)
    : PyDbVertex(openAcDbObject<AcDbPolygonMeshVertex>(id, mode), false)
{
}

PyDbPolygonMeshVertex::PyDbPolygonMeshVertex(const PyDbObjectId& id)
    : PyDbPolygonMeshVertex(id, AcDb::OpenMode::kForRead)
{
}

PyDbPolygonMeshVertex::PyDbPolygonMeshVertex(const PyDbObjectId& id, AcDb::OpenMode mode, bool erased)
    : PyDbVertex(openAcDbObject<AcDbPolygonMeshVertex>(id, mode, erased), false)
{
}

AcDb::Vertex3dType PyDbPolygonMeshVertex::vertexType() const
{
    return impObj()->vertexType();
}

AcGePoint3d PyDbPolygonMeshVertex::position() const
{
    return impObj()->position();
}

void PyDbPolygonMeshVertex::setPosition(const AcGePoint3d& val) const
{
    return PyThrowBadEs(impObj()->setPosition(val));
}

std::string PyDbPolygonMeshVertex::className()
{
    return "AcDbPolygonMeshVertex";
}

PyRxClass PyDbPolygonMeshVertex::desc()
{
    return PyRxClass(AcDbPolygonMeshVertex::desc(), false);
}

PyDbPolygonMeshVertex PyDbPolygonMeshVertex::cloneFrom(const PyRxObject& src)
{
    return PyDbObjectCloneFrom<PyDbPolygonMeshVertex, AcDbPolygonMeshVertex>(src);
}

PyDbPolygonMeshVertex PyDbPolygonMeshVertex::cast(const PyRxObject& src)
{
    return PyDbObjectCast<PyDbPolygonMeshVertex>(src);
}

AcDbPolygonMeshVertex* PyDbPolygonMeshVertex::impObj(const std::source_location& src /*= std::source_location::current()*/) const
{
    if (m_pyImp == nullptr) [[unlikely]] {
        throw PyNullObject(src);
    }
    return static_cast<AcDbPolygonMeshVertex*>(m_pyImp.get());
}

//-------------------------------------------------------------------------------------------------------------
//AcDbPolygonMeshVertex
void makePyDbPolyFaceMeshVertexWrapper()
{
    constexpr const std::string_view ctords = "Overloads:\n"
        "- None: Any\n"
        "- pos: PyGe.Point3d\n"
        "- id: PyDb.ObjectId\n"
        "- id: PyDb.ObjectId, mode: PyDb.OpenMode\n"
        "- id: PyDb.ObjectId, mode: PyDb.OpenMode, erased: bool\n";

    PyDocString DS("PolyFaceMeshVertex");
    class_<PyDbPolyFaceMeshVertex, bases<PyDbVertex>>("PolyFaceMeshVertex")
        .def(init<>())
        .def(init<const AcGePoint3d&>())
        .def(init<const PyDbObjectId&>())
        .def(init<const PyDbObjectId&, AcDb::OpenMode>())
        .def(init<const PyDbObjectId&, AcDb::OpenMode, bool>(DS.CTOR(ctords, 7775)))
        .def("position", &PyDbPolyFaceMeshVertex::position, DS.ARGS(7777))
        .def("setPosition", &PyDbPolyFaceMeshVertex::setPosition, DS.ARGS({ "point: PyGe.Point3d" }, 7778))
        .def("className", &PyDbPolyFaceMeshVertex::className, DS.SARGS()).staticmethod("className")
        .def("desc", &PyDbPolyFaceMeshVertex::desc, DS.SARGS(15560)).staticmethod("desc")
        .def("cloneFrom", &PyDbPolyFaceMeshVertex::cloneFrom, DS.SARGS({ "otherObject: PyRx.RxObject" })).staticmethod("cloneFrom")
        .def("cast", &PyDbPolyFaceMeshVertex::cast, DS.SARGS({ "otherObject: PyRx.RxObject" })).staticmethod("cast")
        ;
}

PyDbPolyFaceMeshVertex::PyDbPolyFaceMeshVertex()
    : PyDbPolyFaceMeshVertex(new AcDbPolyFaceMeshVertex(), true)
{
}

PyDbPolyFaceMeshVertex::PyDbPolyFaceMeshVertex(const AcGePoint3d& pos)
    : PyDbPolyFaceMeshVertex(new AcDbPolyFaceMeshVertex(pos), true)
{
}

PyDbPolyFaceMeshVertex::PyDbPolyFaceMeshVertex(AcDbPolyFaceMeshVertex* ptr, bool autoDelete)
    : PyDbVertex(ptr, autoDelete)
{
}

PyDbPolyFaceMeshVertex::PyDbPolyFaceMeshVertex(const PyDbObjectId& id, AcDb::OpenMode mode)
    : PyDbVertex(openAcDbObject<AcDbPolyFaceMeshVertex>(id, mode), false)
{
}

PyDbPolyFaceMeshVertex::PyDbPolyFaceMeshVertex(const PyDbObjectId& id)
    : PyDbPolyFaceMeshVertex(id, AcDb::OpenMode::kForRead)
{
}

PyDbPolyFaceMeshVertex::PyDbPolyFaceMeshVertex(const PyDbObjectId& id, AcDb::OpenMode mode, bool erased)
    : PyDbVertex(openAcDbObject<AcDbPolyFaceMeshVertex>(id, mode, erased), false)
{
}

AcGePoint3d PyDbPolyFaceMeshVertex::position() const
{
    return impObj()->position();
}

void PyDbPolyFaceMeshVertex::setPosition(const AcGePoint3d& val) const
{
    return PyThrowBadEs(impObj()->setPosition(val));
}

std::string PyDbPolyFaceMeshVertex::className()
{
    return "AcDbPolyFaceMeshVertex";
}

PyRxClass PyDbPolyFaceMeshVertex::desc()
{
    return PyRxClass(AcDbPolyFaceMeshVertex::desc(), false);
}

PyDbPolyFaceMeshVertex PyDbPolyFaceMeshVertex::cloneFrom(const PyRxObject& src)
{
    return PyDbObjectCloneFrom<PyDbPolyFaceMeshVertex, AcDbPolyFaceMeshVertex>(src);
}

PyDbPolyFaceMeshVertex PyDbPolyFaceMeshVertex::cast(const PyRxObject& src)
{
    return PyDbObjectCast<PyDbPolyFaceMeshVertex>(src);
}

AcDbPolyFaceMeshVertex* PyDbPolyFaceMeshVertex::impObj(const std::source_location& src /*= std::source_location::current()*/) const
{
    if (m_pyImp == nullptr) [[unlikely]] {
        throw PyNullObject(src);
    }
    return static_cast<AcDbPolyFaceMeshVertex*>(m_pyImp.get());
}

//-------------------------------------------------------------------------------------------------------------
//AcDbFaceRecord
void makePyDbFaceRecordWrapper()
{
    constexpr const std::string_view ctords = "Overloads:\n"
        "- None: Any\n"
        "- vtx0: int, vtx1: int, vtx2: int, vtx3: int\n"
        "- id: PyDb.ObjectId\n"
        "- id: PyDb.ObjectId, mode: PyDb.OpenMode\n"
        "- id: PyDb.ObjectId, mode: PyDb.OpenMode, erased: bool\n";

    PyDocString DS("FaceRecord");
    class_<PyDbFaceRecord, bases<PyDbVertex>>("FaceRecord")
        .def(init<>())
        .def(init<Adesk::Int16, Adesk::Int16, Adesk::Int16, Adesk::Int16>())
        .def(init<const PyDbObjectId&>())
        .def(init<const PyDbObjectId&, AcDb::OpenMode>())
        .def(init<const PyDbObjectId&, AcDb::OpenMode, bool>(DS.CTOR(ctords, 4556)))
        .def("getVertexAt", &PyDbFaceRecord::getVertexAt, DS.ARGS({ "index : int" }, 4558))
        .def("setVertexAt", &PyDbFaceRecord::setVertexAt, DS.ARGS({ "vertexId : int",  "index : int" }, 4562))
        .def("isEdgeVisibleAt", &PyDbFaceRecord::isEdgeVisibleAt, DS.ARGS({ "edgeIndex : int" }, 4559))
        .def("makeEdgeVisibleAt", &PyDbFaceRecord::makeEdgeVisibleAt, DS.ARGS({ "edgeIndex : int" }, 4561))
        .def("makeEdgeInvisibleAt", &PyDbFaceRecord::makeEdgeInvisibleAt, DS.ARGS({ "edgeIndex : int" }, 4560))
        .def("className", &PyDbFaceRecord::className, DS.SARGS()).staticmethod("className")
        .def("desc", &PyDbFaceRecord::desc, DS.SARGS(15560)).staticmethod("desc")
        .def("cloneFrom", &PyDbFaceRecord::cloneFrom, DS.SARGS({ "otherObject: PyRx.RxObject" })).staticmethod("cloneFrom")
        .def("cast", &PyDbFaceRecord::cast, DS.SARGS({ "otherObject: PyRx.RxObject" })).staticmethod("cast")
        ;
}

PyDbFaceRecord::PyDbFaceRecord()
    :PyDbFaceRecord(new AcDbFaceRecord(), true)
{
}

PyDbFaceRecord::PyDbFaceRecord(Adesk::Int16 vtx0, Adesk::Int16 vtx1, Adesk::Int16 vtx2, Adesk::Int16 vtx3)
    : PyDbFaceRecord(new AcDbFaceRecord(vtx0, vtx1, vtx2, vtx3), true)
{
}

PyDbFaceRecord::PyDbFaceRecord(AcDbFaceRecord* ptr, bool autoDelete)
    : PyDbVertex(ptr, autoDelete)
{
}

PyDbFaceRecord::PyDbFaceRecord(const PyDbObjectId& id, AcDb::OpenMode mode)
    : PyDbVertex(openAcDbObject<AcDbFaceRecord>(id, mode), false)
{
}

PyDbFaceRecord::PyDbFaceRecord(const PyDbObjectId& id)
    : PyDbFaceRecord(id, AcDb::OpenMode::kForRead)
{
}

PyDbFaceRecord::PyDbFaceRecord(const PyDbObjectId& id, AcDb::OpenMode mode, bool erased)
    : PyDbVertex(openAcDbObject<AcDbFaceRecord>(id, mode, erased), false)
{
}

Adesk::Int16 PyDbFaceRecord::getVertexAt(Adesk::UInt16 faceIdx) const
{
    Adesk::Int16 vtxIdx = 0;
    PyThrowBadEs(impObj()->getVertexAt(faceIdx, vtxIdx));
    return vtxIdx;
}

void PyDbFaceRecord::setVertexAt(Adesk::UInt16 faceIdx, Adesk::Int16 vtxIdx) const
{
    return PyThrowBadEs(impObj()->setVertexAt(faceIdx, vtxIdx));
}

Adesk::Boolean PyDbFaceRecord::isEdgeVisibleAt(Adesk::UInt16 faceIndex) const
{
    Adesk::Boolean flag = false;
    PyThrowBadEs(impObj()->isEdgeVisibleAt(faceIndex, flag));
    return flag;
}

void PyDbFaceRecord::makeEdgeVisibleAt(Adesk::UInt16 faceIndex) const
{
    return PyThrowBadEs(impObj()->makeEdgeVisibleAt(faceIndex));
}

void PyDbFaceRecord::makeEdgeInvisibleAt(Adesk::UInt16 faceIndex) const
{
    return PyThrowBadEs(impObj()->makeEdgeInvisibleAt(faceIndex));
}

std::string PyDbFaceRecord::className()
{
    return "AcDbFaceRecord";
}

PyRxClass PyDbFaceRecord::desc()
{
    return PyRxClass(AcDbFaceRecord::desc(), false);
}

PyDbFaceRecord PyDbFaceRecord::cloneFrom(const PyRxObject& src)
{
    return PyDbObjectCloneFrom<PyDbFaceRecord, AcDbFaceRecord>(src);
}

PyDbFaceRecord PyDbFaceRecord::cast(const PyRxObject& src)
{
    return PyDbObjectCast<PyDbFaceRecord>(src);
}

AcDbFaceRecord* PyDbFaceRecord::impObj(const std::source_location& src /*= std::source_location::current()*/) const
{
    if (m_pyImp == nullptr) [[unlikely]] {
        throw PyNullObject(src);
    }
    return static_cast<AcDbFaceRecord*>(m_pyImp.get());
}

//-----------------------------------------------------------------------------------
//PyDbPoint
void makePyDbPointWrapper()
{
    constexpr const std::string_view ctords = "Overloads:\n"
        "- None: Any\n"
        "- pos : PyGe.Point3d\n"
        "- id: PyDb.ObjectId\n"
        "- id: PyDb.ObjectId, mode: PyDb.OpenMode\n"
        "- id: PyDb.ObjectId, mode: PyDb.OpenMode, erased: bool\n";

    PyDocString DS("Point");
    class_<PyDbPoint, bases<PyDbEntity>>("Point")
        .def(init<>())
        .def(init<AcGePoint3d&>())
        .def(init<const PyDbObjectId&>())
        .def(init<const PyDbObjectId&, AcDb::OpenMode>())
        .def(init<const PyDbObjectId&, AcDb::OpenMode, bool>(DS.CTOR(ctords, 7493)))
        .def("position", &PyDbPoint::position, DS.ARGS(7766))
        .def("setPosition", &PyDbPoint::setPosition, DS.ARGS({ "point : PyGe.Point3d" }, 7769))
        .def("thickness", &PyDbPoint::thickness, DS.ARGS(7772))
        .def("setThickness", &PyDbPoint::setThickness, DS.ARGS({ "thickness : float" }, 7770))
        .def("normal", &PyDbPoint::normal, DS.ARGS(7765))
        .def("setNormal", &PyDbPoint::setNormal, DS.ARGS({ "vector : PyGe.Vector3d" }, 7768))
        .def("ecsRotation", &PyDbPoint::ecsRotation, DS.ARGS(7762))
        .def("setEcsRotation", &PyDbPoint::setEcsRotation, DS.ARGS({ "angle : float" }, 7767))
        .def("className", &PyDbPoint::className, DS.SARGS()).staticmethod("className")
        .def("desc", &PyDbPoint::desc, DS.SARGS(15560)).staticmethod("desc")
        .def("cloneFrom", &PyDbPoint::cloneFrom, DS.SARGS({ "otherObject: PyRx.RxObject" })).staticmethod("cloneFrom")
        .def("cast", &PyDbPoint::cast, DS.SARGS({ "otherObject: PyRx.RxObject" })).staticmethod("cast")
        ;
}

PyDbPoint::PyDbPoint()
    : PyDbPoint(new AcDbPoint(), true)
{
}

PyDbPoint::PyDbPoint(const AcGePoint3d& point)
    : PyDbPoint(new AcDbPoint(point), true)
{
}

PyDbPoint::PyDbPoint(const PyDbObjectId& id, AcDb::OpenMode mode)
    : PyDbPoint(openAcDbObject<AcDbPoint>(id, mode), false)
{
}

PyDbPoint::PyDbPoint(const PyDbObjectId& id)
    : PyDbPoint(id, AcDb::OpenMode::kForRead)
{
}

PyDbPoint::PyDbPoint(AcDbPoint* ptr, bool autoDelete)
    : PyDbEntity(ptr, autoDelete)
{
}

PyDbPoint::PyDbPoint(const PyDbObjectId& id, AcDb::OpenMode mode, bool erased)
    : PyDbPoint::PyDbPoint(openAcDbObject<AcDbPoint>(id, mode, erased), false)
{
}

AcGePoint3d PyDbPoint::position() const
{
    return impObj()->position();
}

void PyDbPoint::setPosition(const AcGePoint3d& val) const
{
    return PyThrowBadEs(impObj()->setPosition(val));
}

double PyDbPoint::thickness() const
{
    return impObj()->thickness();
}

void PyDbPoint::setThickness(double val) const
{
    return PyThrowBadEs(impObj()->setThickness(val));
}

AcGeVector3d PyDbPoint::normal() const
{
    return impObj()->normal();
}

void PyDbPoint::setNormal(const AcGeVector3d& val) const
{
    return PyThrowBadEs(impObj()->setNormal(val));
}

double PyDbPoint::ecsRotation() const
{
    return impObj()->ecsRotation();
}

void PyDbPoint::setEcsRotation(double val) const
{
    return PyThrowBadEs(impObj()->setEcsRotation(val));
}

std::string PyDbPoint::className()
{
    return "AcDbPoint";
}

PyRxClass PyDbPoint::desc()
{
    return PyRxClass(AcDbPoint::desc(), false);
}

PyDbPoint PyDbPoint::cloneFrom(const PyRxObject& src)
{
    return PyDbObjectCloneFrom<PyDbPoint, AcDbPoint>(src);
}

PyDbPoint PyDbPoint::cast(const PyRxObject& src)
{
    return PyDbObjectCast<PyDbPoint>(src);
}

AcDbPoint* PyDbPoint::impObj(const std::source_location& src /*= std::source_location::current()*/) const
{
    if (m_pyImp == nullptr) [[unlikely]] {
        throw PyNullObject(src);
    }
    return static_cast<AcDbPoint*>(m_pyImp.get());
}

//-----------------------------------------------------------------------------------
//PyDb2dPolyline
void makePyDb2dPolylineWrapper()
{
    constexpr const std::string_view ctords = "Overloads:\n"
        "- None: Any\n"
        "- ptype: PyDb.Poly2dType, points: list[PyGe.Point3d], closed: bool\n"
        "- ptype: PyDb.Poly2dType, points: PyGe.Point3dArray, closed: bool\n"
        "- id: PyDb.ObjectId\n"
        "- id: PyDb.ObjectId, mode: PyDb.OpenMode\n"
        "- id: PyDb.ObjectId, mode: PyDb.OpenMode, erased: bool\n";

    constexpr const std::string_view splineFitverOverload = "Overloads:\n"
        "- None: Any\n"
        "- splineType: PyDb.Poly2dType, splineSegs: int\n";

    constexpr const std::string_view appendVertexOverload = "Overloads:\n"
        "- vertex: PyDb.Vertex2d\n"
        "- outVertexId: PyDb.ObjectId,vertex: PyDb.Vertex2d\n";

    constexpr const std::string_view insertVertexAtOverload = "Overloads:\n"
        "- indexVt: PyDb.Vertex2d, newVertex: PyDb.Vertex2d\n"
        "- outVertexId: PyDb.ObjectId, indexVtId: PyDb.ObjectId, newVertex: PyDb.Vertex2d\n";

    PyDocString DS("Polyline2d");
    class_<PyDb2dPolyline, bases<PyDbCurve>>("Polyline2d")
        .def(init<>())
        .def(init<const PyDbObjectId&>())
        .def(init<const PyDbObjectId&, AcDb::OpenMode>())
        .def(init<const PyDbObjectId&, AcDb::OpenMode, bool>())
        .def(init<AcDb::Poly2dType, PyGePoint3dArray&, Adesk::Boolean>())
        .def(init<AcDb::Poly2dType, const boost::python::list&, Adesk::Boolean>(DS.CTOR(ctords, 1160)))
        .def("polyType", &PyDb2dPolyline::polyType, DS.ARGS(1178))
        .def("setPolyType", &PyDb2dPolyline::setPolyType, DS.ARGS({ "polyType: PyDb.Poly2dType" }, 1187))
        .def("convertToPolyType", &PyDb2dPolyline::convertToPolyType, DS.ARGS({ "polyType: PyDb.Poly2dType" }, 1164))
        .def("makeClosed", &PyDb2dPolyline::makeClosed, DS.ARGS(1172))
        .def("makeOpen", &PyDb2dPolyline::makeOpen, DS.ARGS(1174))
        .def("setClosed", &PyDb2dPolyline::setClosed, DS.ARGS({ "closed : bool" }, 1179))
        .def("constantWidth", &PyDb2dPolyline::constantWidth, DS.ARGS(1163))
        .def("setConstantWidth", &PyDb2dPolyline::setConstantWidth, DS.ARGS({ "width : float" }, 1180))
        .def("length", &PyDb2dPolyline::length, DS.ARGS(1171))
        .def("defaultStartWidth", &PyDb2dPolyline::defaultStartWidth, DS.ARGS(1167))
        .def("setDefaultStartWidth", &PyDb2dPolyline::setDefaultStartWidth, DS.ARGS({ "width : float" }, 1182))
        .def("defaultEndWidth", &PyDb2dPolyline::defaultEndWidth, DS.ARGS(1166))
        .def("setDefaultEndWidth", &PyDb2dPolyline::setDefaultEndWidth, DS.ARGS({ "width : float" }, 1181))
        .def("thickness", &PyDb2dPolyline::thickness, DS.ARGS(1192))
        .def("setThickness", &PyDb2dPolyline::setThickness, DS.ARGS({ "thickness : float" }, 1188))
        .def("normal", &PyDb2dPolyline::normal, DS.ARGS(1175))
        .def("setNormal", &PyDb2dPolyline::setNormal, DS.ARGS({ "vector : PyGe.Vector3d" }, 1186))
        .def("elevation", &PyDb2dPolyline::elevation, DS.ARGS(1168))
        .def("setElevation", &PyDb2dPolyline::setElevation, DS.ARGS({ "elev : float" }, 1183))
        .def("isLinetypeGenerationOn", &PyDb2dPolyline::isLinetypeGenerationOn, DS.ARGS(1170))
        .def("setLinetypeGenerationOn", &PyDb2dPolyline::setLinetypeGenerationOn, DS.ARGS(1185))
        .def("setLinetypeGenerationOff", &PyDb2dPolyline::setLinetypeGenerationOff, DS.ARGS(1184))
        .def("straighten", &PyDb2dPolyline::straighten, DS.ARGS(1190))
        .def("splineFit", &PyDb2dPolyline::splineFit1)
        .def("splineFit", &PyDb2dPolyline::splineFit2, DS.OVRL(splineFitverOverload, 1189))
        .def("appendVertex", &PyDb2dPolyline::appendVertex1)
        .def("appendVertex", &PyDb2dPolyline::appendVertex2, DS.OVRL(appendVertexOverload, 1162))
        .def("insertVertexAt", &PyDb2dPolyline::insertVertexAt1)
        .def("insertVertexAt", &PyDb2dPolyline::insertVertexAt2, DS.OVRL(insertVertexAtOverload, 1169))
        .def("openVertex", &PyDb2dPolyline::openVertex, DS.ARGS({ "id : PyDb.ObjectId","mode: PyDb.OpenMode" }, 1177))
        .def("openSequenceEnd", &PyDb2dPolyline::openSequenceEnd, DS.ARGS({ "mode: PyDb.OpenMode" }, 1176))
        .def("vertexIds", &PyDb2dPolyline::vertexIds, DS.ARGS())
        .def("vertexPosition", &PyDb2dPolyline::vertexPosition, DS.ARGS({ "vt : PyDb.Vertex2d" }, 1194))
        .def("makeClosedIfStartAndEndVertexCoincide", &PyDb2dPolyline::makeClosedIfStartAndEndVertexCoincide, DS.ARGS({ "tolerance : float" }, 1173))
        .def("toPoint3dList", &PyDb2dPolyline::toPoint3dList, DS.ARGS())
        .def("toPoint3dArray", &PyDb2dPolyline::toPoint3dArray, DS.ARGS())
        .def("numVerts", &PyDb2dPolyline::numVerts, DS.ARGS())
        .def("className", &PyDb2dPolyline::className, DS.SARGS()).staticmethod("className")
        .def("desc", &PyDb2dPolyline::desc, DS.SARGS(15560)).staticmethod("desc")
        .def("cloneFrom", &PyDb2dPolyline::cloneFrom, DS.SARGS({ "otherObject: PyRx.RxObject" })).staticmethod("cloneFrom")
        .def("cast", &PyDb2dPolyline::cast, DS.SARGS({ "otherObject: PyRx.RxObject" })).staticmethod("cast")
        ;
}

PyDb2dPolyline::PyDb2dPolyline()
    : PyDbCurve(new AcDb2dPolyline(), true)
{
}

PyDb2dPolyline::PyDb2dPolyline(const PyDbObjectId& id)
    : PyDb2dPolyline(id, AcDb::OpenMode::kForRead)
{
}

PyDb2dPolyline::PyDb2dPolyline(const PyDbObjectId& id, AcDb::OpenMode mode)
    : PyDbCurve(openAcDbObject<AcDb2dPolyline>(id, mode), false)
{
}

PyDb2dPolyline::PyDb2dPolyline(const PyDbObjectId& id, AcDb::OpenMode mode, bool erased)
    : PyDbCurve(openAcDbObject<AcDb2dPolyline>(id, mode, erased), false)
{
}

PyDb2dPolyline::PyDb2dPolyline(AcDb::Poly2dType type, const boost::python::list& vertices, Adesk::Boolean closed)
    : PyDbCurve(nullptr, false)
{
    PyAutoLockGIL lock;
    using Iter = boost::python::stl_input_iterator<AcGePoint3d>;
    AcGePoint3dArray verticesArray;
    int length = boost::python::len(vertices);
    verticesArray.setPhysicalLength(length);
    for (Iter it(vertices), end; it != end; ++it) {
        verticesArray.append(*it);
    }
    AcDb2dPolyline* pPoly = new AcDb2dPolyline(type, verticesArray, 0.0, closed);
    m_pyImp.reset(pPoly, PyRxObjectDeleter(true, true));
}

PyDb2dPolyline::PyDb2dPolyline(AcDb::Poly2dType type, const PyGePoint3dArray& vertices, Adesk::Boolean closed)
    : PyDbCurve(nullptr, false)
{
    AcGePoint3dArray verticesArray;
    for (const auto& item : vertices)
        verticesArray.append(item);
    AcDb2dPolyline* pPoly = new AcDb2dPolyline(type, verticesArray, 0.0, closed);
    m_pyImp.reset(pPoly, PyRxObjectDeleter(true, true));
}

PyDb2dPolyline::PyDb2dPolyline(AcDb2dPolyline* ptr, bool autoDelete)
    : PyDbCurve(ptr, autoDelete)
{
}

AcDb::Poly2dType PyDb2dPolyline::polyType() const
{
    return impObj()->polyType();
}

void PyDb2dPolyline::setPolyType(AcDb::Poly2dType val) const
{
    return PyThrowBadEs(impObj()->setPolyType(val));
}

void PyDb2dPolyline::convertToPolyType(AcDb::Poly2dType val) const
{
    return PyThrowBadEs(impObj()->convertToPolyType(val));
}

void PyDb2dPolyline::makeClosed() const
{
    return PyThrowBadEs(impObj()->makeClosed());
}

void PyDb2dPolyline::makeOpen() const
{
    return PyThrowBadEs(impObj()->makeOpen());
}

void PyDb2dPolyline::setClosed(Adesk::Boolean val) const
{
    return PyThrowBadEs(impObj()->setClosed(val));
}

double PyDb2dPolyline::constantWidth() const
{
    double val;
    PyThrowBadEs(impObj()->constantWidth(val));
    return val;
}

void PyDb2dPolyline::setConstantWidth(double val) const
{
    return PyThrowBadEs(impObj()->setConstantWidth(val));
}

double PyDb2dPolyline::length() const
{
    double val;
    PyThrowBadEs(impObj()->length(val));
    return val;
}

double PyDb2dPolyline::defaultStartWidth() const
{
    return impObj()->defaultStartWidth();
}

void PyDb2dPolyline::setDefaultStartWidth(double val) const
{
    return PyThrowBadEs(impObj()->setDefaultStartWidth(val));
}

double PyDb2dPolyline::defaultEndWidth() const
{
    return impObj()->defaultEndWidth();
}

void PyDb2dPolyline::setDefaultEndWidth(double val) const
{
    return PyThrowBadEs(impObj()->setDefaultEndWidth(val));
}

double PyDb2dPolyline::thickness() const
{
    return impObj()->thickness();
}

void PyDb2dPolyline::setThickness(double val) const
{
    return PyThrowBadEs(impObj()->setThickness(val));
}

AcGeVector3d PyDb2dPolyline::normal() const
{
    return impObj()->normal();
}

void PyDb2dPolyline::setNormal(const AcGeVector3d& val) const
{
    return PyThrowBadEs(impObj()->setNormal(val));
}

double PyDb2dPolyline::elevation() const
{
    return impObj()->elevation();
}

void PyDb2dPolyline::setElevation(double val) const
{
    return PyThrowBadEs(impObj()->setElevation(val));
}

Adesk::Boolean PyDb2dPolyline::isLinetypeGenerationOn() const
{
    return impObj()->isLinetypeGenerationOn();
}

void PyDb2dPolyline::setLinetypeGenerationOn() const
{
    return PyThrowBadEs(impObj()->setLinetypeGenerationOn());
}

void PyDb2dPolyline::setLinetypeGenerationOff() const
{
    return PyThrowBadEs(impObj()->setLinetypeGenerationOff());
}

void PyDb2dPolyline::straighten() const
{
    return PyThrowBadEs(impObj()->straighten());
}

void PyDb2dPolyline::splineFit1() const
{
    return PyThrowBadEs(impObj()->splineFit());
}

void PyDb2dPolyline::splineFit2(AcDb::Poly2dType splineType, Adesk::Int16 splineSegs) const
{
    return PyThrowBadEs(impObj()->splineFit(splineType, splineSegs));
}

void PyDb2dPolyline::appendVertex1(const PyDb2dVertex& vt) const
{
    return PyThrowBadEs(impObj()->appendVertex(vt.impObj()));
}

void PyDb2dPolyline::appendVertex2(PyDbObjectId& id, const PyDb2dVertex& vt) const
{
    return PyThrowBadEs(impObj()->appendVertex(id.m_id, vt.impObj()));
}

void PyDb2dPolyline::insertVertexAt1(const PyDb2dVertex& pIndexVert, PyDb2dVertex& pNewVertex) const
{
    return PyThrowBadEs(impObj()->insertVertexAt(pIndexVert.impObj(), pNewVertex.impObj()));
}

void PyDb2dPolyline::insertVertexAt2(PyDbObjectId& newVertId, const PyDbObjectId& indexVertId, PyDb2dVertex& pNewVertex) const
{
    return PyThrowBadEs(impObj()->insertVertexAt(newVertId.m_id, indexVertId.m_id, pNewVertex.impObj()));
}

PyDb2dVertex PyDb2dPolyline::openVertex(const PyDbObjectId& vertId, AcDb::OpenMode mode) const
{
    return PyDb2dVertex(vertId, mode);
}

PyDbSequenceEnd PyDb2dPolyline::openSequenceEnd(AcDb::OpenMode mode) const
{
    AcDbSequenceEnd* pEnd = nullptr;
    PyThrowBadEs(impObj()->openSequenceEnd(pEnd, mode));
    return PyDbSequenceEnd(pEnd, true);
}

boost::python::list PyDb2dPolyline::vertexIds() const
{
    PyAutoLockGIL lock;
    boost::python::list ids;
    for (std::unique_ptr<AcDbObjectIterator> iter(impObj()->vertexIterator()); !iter->done(); iter->step())
        ids.append(PyDbObjectId(iter->objectId()));
    return ids;
}

AcGePoint3d PyDb2dPolyline::vertexPosition(const AcDb2dVertex& vert) const
{
    return impObj()->vertexPosition(vert);
}

void PyDb2dPolyline::makeClosedIfStartAndEndVertexCoincide(double distTol) const
{
#if defined(_GRXTARGET270) || defined(_BRXTARGET270)
    throw PyNotimplementedByHost();
#else
    return PyThrowBadEs(impObj()->makeClosedIfStartAndEndVertexCoincide(distTol));
#endif
}

boost::python::list PyDb2dPolyline::toPoint3dList() const
{
    PyAutoLockGIL lock;
    boost::python::list ids;
    for (std::unique_ptr<AcDbObjectIterator> iter(impObj()->vertexIterator()); !iter->done(); iter->step())
    {
        AcDbObjectPointer<AcDb2dVertex>pVtx(iter->objectId());
        PyThrowBadEs(pVtx.openStatus());
        ids.append(pVtx->position());
    }
    return ids;
}

PyGePoint3dArray PyDb2dPolyline::toPoint3dArray() const
{
    PyGePoint3dArray ids;
    for (std::unique_ptr<AcDbObjectIterator> iter(impObj()->vertexIterator()); !iter->done(); iter->step())
    {
        AcDbObjectPointer<AcDb2dVertex>pVtx(iter->objectId());
        PyThrowBadEs(pVtx.openStatus());
        ids.emplace_back(pVtx->position());
    }
    return ids;
}

unsigned int PyDb2dPolyline::numVerts() const
{
    unsigned int n = 0;
    for (std::unique_ptr<AcDbObjectIterator> iter(impObj()->vertexIterator()); !iter->done(); iter->step())
    {
        n++;
    }
    return n;
}

std::string PyDb2dPolyline::className()
{
    return "AcDb2dPolyline";
}

PyRxClass PyDb2dPolyline::desc()
{
    return PyRxClass(AcDb2dPolyline::desc(), false);
}

PyDb2dPolyline PyDb2dPolyline::cloneFrom(const PyRxObject& src)
{
    return PyDbObjectCloneFrom<PyDb2dPolyline, AcDb2dPolyline>(src);
}

PyDb2dPolyline PyDb2dPolyline::cast(const PyRxObject& src)
{
    return PyDbObjectCast<PyDb2dPolyline>(src);
}

AcDb2dPolyline* PyDb2dPolyline::impObj(const std::source_location& src /*= std::source_location::current()*/) const
{
    if (m_pyImp == nullptr) [[unlikely]] {
        throw PyNullObject(src);
    }
    return static_cast<AcDb2dPolyline*>(m_pyImp.get());
}

//-----------------------------------------------------------------------------------
//PyDb3dPolyline
void makePyDb3dPolylineWrapper()
{
    constexpr const std::string_view ctords = "Overloads:\n"
        "- None: Any\n"
        "- ptype: PyDb.Poly3dType, points: list[PyGe.Point3d], closed: bool\n"
        "- ptype: PyDb.Poly3dType, points: PyGe.Point3dArray, closed: bool\n"
        "- id: PyDb.ObjectId\n"
        "- id: PyDb.ObjectId, mode: PyDb.OpenMode\n"
        "- id: PyDb.ObjectId, mode: PyDb.OpenMode, erased: bool\n";

    constexpr const std::string_view splineFitverOverload = "Overloads:\n"
        "- None: Any\n"
        "- splineType: PyDb.Poly3dType, splineSegs: int\n";

    constexpr const std::string_view appendVertexOverload = "Overloads:\n"
        "- vertex: PyDb.Polyline3dVertex\n"
        "- outVertexId: PyDb.ObjectId,vertex: PyDb.Polyline3dVertex\n";

    constexpr const std::string_view insertVertexAtOverload = "Overloads:\n"
        "- indexVt: PyDb.Polyline3dVertex, newVertex: PyDb.Polyline3dVertex\n"
        "- outVertexId: PyDb.ObjectId, indexVtId: PyDb.ObjectId, newVertex: PyDb.Polyline3dVertex\n";

    PyDocString DS("Polyline3d");
    class_<PyDb3dPolyline, bases<PyDbCurve>>("Polyline3d")
        .def(init<>())
        .def(init<const PyDbObjectId&>())
        .def(init<const PyDbObjectId&, AcDb::OpenMode>())
        .def(init<const PyDbObjectId&, AcDb::OpenMode, bool>())
        .def(init<AcDb::Poly3dType, PyGePoint3dArray&, Adesk::Boolean>())
        .def(init<AcDb::Poly3dType, const boost::python::list&, Adesk::Boolean>(DS.CTOR(ctords, 1230)))
        .def("length", &PyDb3dPolyline::length, DS.ARGS(1241))
        .def("setClosed", &PyDb3dPolyline::setClosed, DS.ARGS({ "isClosed : bool" }, 1247))
        .def("makeClosed", &PyDb3dPolyline::makeClosed, DS.ARGS(1242))
        .def("makeOpen", &PyDb3dPolyline::makeOpen, DS.ARGS(1243))
        .def("polyType", &PyDb3dPolyline::polyType, DS.ARGS(1246))
        .def("setPolyType", &PyDb3dPolyline::setPolyType, DS.ARGS({ "polyType : PyDb.Poly3dType" }, 1248))
        .def("convertToPolyType", &PyDb3dPolyline::convertToPolyType, DS.ARGS({ "polyType : PyDb.Poly3dType" }, 1239))
        .def("straighten", &PyDb3dPolyline::straighten, DS.ARGS(1250))
        .def("splineFit", &PyDb3dPolyline::splineFit1)
        .def("splineFit", &PyDb3dPolyline::splineFit2, DS.OVRL(splineFitverOverload, 1249))
        .def("appendVertex", &PyDb3dPolyline::appendVertex1)
        .def("appendVertex", &PyDb3dPolyline::appendVertex2, DS.OVRL(appendVertexOverload, 1238))
        .def("insertVertexAt", &PyDb3dPolyline::insertVertexAt1)
        .def("insertVertexAt", &PyDb3dPolyline::insertVertexAt2, DS.OVRL(insertVertexAtOverload, 1240))
        .def("openVertex", &PyDb3dPolyline::openVertex, DS.ARGS({ "id : PyDb.ObjectId", "mode: PyDb.OpenMode" }, 1245))
        .def("openSequenceEnd", &PyDb3dPolyline::openSequenceEnd, DS.ARGS({ "mode: PyDb.OpenMode" }, 1244))
        .def("vertexIds", &PyDb3dPolyline::vertexIds, DS.ARGS())
        .def("getAcGeCurve", &PyDb3dPolyline::getAcGeCurve1)
        .def("getAcGeCurve", &PyDb3dPolyline::getAcGeCurve2, DS.ARGS({ "tol: PyGe.Tol = ..." }, 2775))
        .def("toPoint3dList", &PyDb3dPolyline::toPoint3dList, DS.ARGS())
        .def("toPoint3dArray", &PyDb3dPolyline::toPoint3dArray, DS.ARGS())
        .def("numVerts", &PyDb3dPolyline::numVerts, DS.ARGS())
        .def("className", &PyDb3dPolyline::className, DS.SARGS()).staticmethod("className")
        .def("desc", &PyDb3dPolyline::desc, DS.SARGS(15560)).staticmethod("desc")
        .def("cloneFrom", &PyDb3dPolyline::cloneFrom, DS.SARGS({ "otherObject: PyRx.RxObject" })).staticmethod("cloneFrom")
        .def("cast", &PyDb3dPolyline::cast, DS.SARGS({ "otherObject: PyRx.RxObject" })).staticmethod("cast")
        ;
}

PyDb3dPolyline::PyDb3dPolyline()
    : PyDbCurve(new AcDb3dPolyline(), true)
{
}

PyDb3dPolyline::PyDb3dPolyline(AcDb3dPolyline* ptr, bool autoDelete)
    : PyDbCurve(ptr, autoDelete)
{
}

PyDb3dPolyline::PyDb3dPolyline(const PyDbObjectId& id, AcDb::OpenMode mode)
    : PyDbCurve(openAcDbObject<AcDb3dPolyline>(id, mode), false)
{
}

PyDb3dPolyline::PyDb3dPolyline(AcDb::Poly3dType pt, const boost::python::list& vertices, Adesk::Boolean closed)
    : PyDbCurve(nullptr, false)
{
    PyAutoLockGIL lock;
    using Iter = boost::python::stl_input_iterator<AcGePoint3d>;
    AcGePoint3dArray verticesArray;
    int length = boost::python::len(vertices);
    verticesArray.setPhysicalLength(length);
    for (Iter it(vertices), end; it != end; ++it) {
        verticesArray.append(*it);
    }
    AcDb3dPolyline* pPoly = new AcDb3dPolyline(pt, verticesArray, closed);
    m_pyImp.reset(pPoly, PyRxObjectDeleter(true, true));
}

PyDb3dPolyline::PyDb3dPolyline(AcDb::Poly3dType pt, const PyGePoint3dArray& vertices, Adesk::Boolean closed)
    : PyDbCurve(nullptr, false)
{
    AcGePoint3dArray verticesArray;
    for (const auto& item : vertices)
        verticesArray.append(item);
    AcDb3dPolyline* pPoly = new AcDb3dPolyline(pt, verticesArray, closed);
    m_pyImp.reset(pPoly, PyRxObjectDeleter(true, true));
}

PyDb3dPolyline::PyDb3dPolyline(const PyDbObjectId& id)
    : PyDb3dPolyline(id, AcDb::OpenMode::kForNotify)
{
}

PyDb3dPolyline::PyDb3dPolyline(const PyDbObjectId& id, AcDb::OpenMode mode, bool openErased)
    : PyDbCurve(openAcDbObject<AcDb3dPolyline>(id, mode, openErased), false)
{
}

double PyDb3dPolyline::length() const
{
    double val;
    PyThrowBadEs(impObj()->length(val));
    return val;
}

void PyDb3dPolyline::setClosed(Adesk::Boolean val) const
{
    return PyThrowBadEs(impObj()->setClosed(val));
}

void PyDb3dPolyline::makeClosed() const
{
    return PyThrowBadEs(impObj()->makeClosed());
}

void PyDb3dPolyline::makeOpen() const
{
    return PyThrowBadEs(impObj()->makeOpen());
}

AcDb::Poly3dType PyDb3dPolyline::polyType() const
{
    return impObj()->polyType();
}

void PyDb3dPolyline::setPolyType(AcDb::Poly3dType val) const
{
    return PyThrowBadEs(impObj()->setPolyType(val));
}

void PyDb3dPolyline::convertToPolyType(AcDb::Poly3dType val) const
{
    return PyThrowBadEs(impObj()->convertToPolyType(val));
}

void PyDb3dPolyline::straighten() const
{
    return PyThrowBadEs(impObj()->straighten());
}

void PyDb3dPolyline::splineFit1() const
{
    return PyThrowBadEs(impObj()->splineFit());
}

void PyDb3dPolyline::splineFit2(AcDb::Poly3dType splineType, Adesk::Int16 splineSegs) const
{
    return PyThrowBadEs(impObj()->splineFit(splineType, splineSegs));
}

void PyDb3dPolyline::appendVertex1(const PyDb3dPolylineVertex& vt) const
{
    return PyThrowBadEs(impObj()->appendVertex(vt.impObj()));
}

void PyDb3dPolyline::appendVertex2(PyDbObjectId& id, const PyDb3dPolylineVertex& vt) const
{
    return PyThrowBadEs(impObj()->appendVertex(id.m_id, vt.impObj()));
}

void PyDb3dPolyline::insertVertexAt1(const PyDb3dPolylineVertex& pIndexVert, PyDb3dPolylineVertex& pNewVertex) const
{
    return PyThrowBadEs(impObj()->insertVertexAt(pIndexVert.impObj(), pNewVertex.impObj()));
}

void PyDb3dPolyline::insertVertexAt2(PyDbObjectId& newVertId, const PyDbObjectId& indexVertId, PyDb3dPolylineVertex& pNewVertex) const
{
    return PyThrowBadEs(impObj()->insertVertexAt(newVertId.m_id, indexVertId.m_id, pNewVertex.impObj()));
}

PyDb3dPolylineVertex PyDb3dPolyline::openVertex(const PyDbObjectId& vertId, AcDb::OpenMode mode) const
{
    return PyDb3dPolylineVertex(vertId, mode);
}

PyDbSequenceEnd PyDb3dPolyline::openSequenceEnd(AcDb::OpenMode mode) const
{
    AcDbSequenceEnd* pEnd = nullptr;
    PyThrowBadEs(impObj()->openSequenceEnd(pEnd, mode));
    return PyDbSequenceEnd(pEnd, true);
}

PyGeCompositeCurve3d PyDb3dPolyline::getAcGeCurve1() const
{
    AcGeCurve3d* pGeCurve = nullptr;
    PyThrowBadEs(impObj()->getAcGeCurve(pGeCurve));
    return PyGeCompositeCurve3d(pGeCurve);
}

PyGeCompositeCurve3d PyDb3dPolyline::getAcGeCurve2(const AcGeTol& tol) const
{
    AcGeCurve3d* pGeCurve = nullptr;
    PyThrowBadEs(impObj()->getAcGeCurve(pGeCurve, tol));
    return PyGeCompositeCurve3d(pGeCurve);
}

boost::python::list PyDb3dPolyline::vertexIds() const
{
    PyAutoLockGIL lock;
    boost::python::list ids;
    for (std::unique_ptr<AcDbObjectIterator> iter(impObj()->vertexIterator()); !iter->done(); iter->step())
        ids.append(PyDbObjectId(iter->objectId()));
    return ids;
}

boost::python::list PyDb3dPolyline::toPoint3dList() const
{
    PyAutoLockGIL lock;
    boost::python::list ids;
    for (std::unique_ptr<AcDbObjectIterator> iter(impObj()->vertexIterator()); !iter->done(); iter->step())
    {
        AcDbObjectPointer<AcDb3dPolylineVertex> pVtx(iter->objectId());
        PyThrowBadEs(pVtx.openStatus());
        ids.append(pVtx->position());
    }
    return ids;
}

PyGePoint3dArray PyDb3dPolyline::toPoint3dArray() const
{
    PyGePoint3dArray ids;
    for (std::unique_ptr<AcDbObjectIterator> iter(impObj()->vertexIterator()); !iter->done(); iter->step())
    {
        AcDbObjectPointer<AcDb3dPolylineVertex> pVtx(iter->objectId());
        PyThrowBadEs(pVtx.openStatus());
        ids.emplace_back(pVtx->position());
    }
    return ids;
}

unsigned int PyDb3dPolyline::numVerts() const
{
    unsigned int n = 0;
    for (std::unique_ptr<AcDbObjectIterator> iter(impObj()->vertexIterator()); !iter->done(); iter->step())
    {
        n++;
    }
    return n;
}

std::string PyDb3dPolyline::className()
{
    return "AcDb3dPolyline";
}

PyRxClass PyDb3dPolyline::desc()
{
    return PyRxClass(AcDb3dPolyline::desc(), false);
}

PyDb3dPolyline PyDb3dPolyline::cloneFrom(const PyRxObject& src)
{
    return PyDbObjectCloneFrom<PyDb3dPolyline, AcDb3dPolyline>(src);
}

PyDb3dPolyline PyDb3dPolyline::cast(const PyRxObject& src)
{
    return PyDbObjectCast<PyDb3dPolyline>(src);
}

AcDb3dPolyline* PyDb3dPolyline::impObj(const std::source_location& src /*= std::source_location::current()*/) const
{
    if (m_pyImp == nullptr) [[unlikely]] {
        throw PyNullObject(src);
    }
    return static_cast<AcDb3dPolyline*>(m_pyImp.get());
}

//-----------------------------------------------------------------------------------
//PyDbArc
void makePyDbArcWrapper()
{
    constexpr const std::string_view ctords = "Overloads:\n"
        "- None: Any\n"
        "- p1: PyGe.Point3d, p2: PyGe.Point3d, p3: PyGe.Point3d\n"
        "- center: PyGe.Point3d, radius: float, startAngle: float, endAngle: float\n"
        "- center: PyGe.Point3d, normal: PyGe.Vector3d, radius: float, startAngle: float, endAngle: float\n"
        "- id: PyDb.ObjectId\n"
        "- id: PyDb.ObjectId, mode: PyDb.OpenMode\n"
        "- id: PyDb.ObjectId, mode: PyDb.OpenMode, erased: bool\n";

    PyDocString DS("Arc");
    class_<PyDbArc, bases<PyDbCurve>>("Arc")
        .def(init<>())
        .def(init<const PyDbObjectId&>())
        .def(init<const PyDbObjectId&, AcDb::OpenMode>())
        .def(init<const PyDbObjectId&, AcDb::OpenMode, bool>())
        .def(init<const AcGePoint3d&, const AcGePoint3d&, const AcGePoint3d&>())
        .def(init<const AcGePoint3d&, double, double, double>())
        .def(init<const AcGePoint3d&, const AcGeVector3d&, double, double, double>(DS.CTOR(ctords, 1491)))
        .def("center", &PyDbArc::center, DS.ARGS(1519))
        .def("setCenter", &PyDbArc::setCenter, DS.ARGS({ "newCenter:PyGe.Point3d" }, 1524))
        .def("radius", &PyDbArc::radius, DS.ARGS(1523))
        .def("setRadius", &PyDbArc::setRadius, DS.ARGS({ "newRadius:float" }, 1527))
        .def("startAngle", &PyDbArc::startAngle, DS.ARGS(1530))
        .def("setStartAngle", &PyDbArc::setStartAngle, DS.ARGS({ "newStartAngle:float" }, 1528))
        .def("endAngle", &PyDbArc::endAngle, DS.ARGS(1520))
        .def("setEndAngle", &PyDbArc::setEndAngle, DS.ARGS({ "newEndAngle:float" }, 1525))
        .def("totalAngle", &PyDbArc::totalAngle, DS.ARGS(1533))
        .def("length", &PyDbArc::length, DS.ARGS(1521))
        .def("thickness", &PyDbArc::thickness, DS.ARGS(1532))
        .def("setThickness", &PyDbArc::setThickness, DS.ARGS({ "newThickness:float" }, 1529))
        .def("normal", &PyDbArc::normal, DS.ARGS(1522))
        .def("setNormal", &PyDbArc::setNormal, DS.ARGS({ "newNormal:PyGe.Vector3d" }, 1526))
        .def("getAcGeCurve", &PyDbArc::getAcGeCurve1)
        .def("getAcGeCurve", &PyDbArc::getAcGeCurve2, DS.ARGS({ "tol: PyGe.Tol = 'default'" }, 2775))
        .def("className", &PyDbArc::className, DS.SARGS()).staticmethod("className")
        .def("desc", &PyDbArc::desc, DS.SARGS(15560)).staticmethod("desc")
        .def("cloneFrom", &PyDbArc::cloneFrom, DS.SARGS({ "otherObject: PyRx.RxObject" })).staticmethod("cloneFrom")
        .def("cast", &PyDbArc::cast, DS.SARGS({ "otherObject: PyRx.RxObject" })).staticmethod("cast")
        ;
}

PyDbArc::PyDbArc()
    : PyDbCurve(new AcDbArc(), true)
{
}

PyDbArc::PyDbArc(AcDbArc* ptr, bool autoDelete)
    : PyDbCurve(ptr, autoDelete)
{
}

PyDbArc::PyDbArc(const PyDbObjectId& id, AcDb::OpenMode mode)
    : PyDbCurve(openAcDbObject<AcDbArc>(id, mode), false)
{
}

PyDbArc::PyDbArc(const AcGePoint3d& p1, const AcGePoint3d& p2, const AcGePoint3d& p3)
    : PyDbCurve(new AcDbArc(), true)
{
    AcGeCircArc3d tmp(p1, p2, p3);
    PyThrowBadEs(impObj()->setNormal(tmp.normal()));
    PyThrowBadEs(impObj()->setCenter(tmp.center()));
    PyThrowBadEs(impObj()->setRadius(tmp.radius()));
    PyThrowBadEs(impObj()->setStartAngle(tmp.startAng()));
    PyThrowBadEs(impObj()->setEndAngle(tmp.endAng()));
}

PyDbArc::PyDbArc(const AcGePoint3d& center, double radius, double startAngle, double endAngle)
    : PyDbCurve(new AcDbArc(center, radius, startAngle, endAngle), true)
{
}

PyDbArc::PyDbArc(const AcGePoint3d& center, const AcGeVector3d& normal, double radius, double startAngle, double endAngle)
    : PyDbCurve(new AcDbArc(center, normal, radius, startAngle, endAngle), true)
{
}

PyDbArc::PyDbArc(const PyDbObjectId& id)
    : PyDbArc(id, AcDb::OpenMode::kForRead)
{
}

PyDbArc::PyDbArc(const PyDbObjectId& id, AcDb::OpenMode mode, bool erased)
    : PyDbCurve(openAcDbObject<AcDbArc>(id, mode, erased), false)
{
}

AcGePoint3d PyDbArc::center() const
{
    return impObj()->center();
}

void PyDbArc::setCenter(const AcGePoint3d& val) const
{
    return PyThrowBadEs(impObj()->setCenter(val));
}

double PyDbArc::radius() const
{
    return impObj()->radius();
}

void PyDbArc::setRadius(double val) const
{
    return PyThrowBadEs(impObj()->setRadius(val));
}

double PyDbArc::startAngle() const
{
    return impObj()->startAngle();
}

void PyDbArc::setStartAngle(double val) const
{
    return PyThrowBadEs(impObj()->setStartAngle(val));
}

double PyDbArc::endAngle() const
{
    return impObj()->endAngle();
}

void PyDbArc::setEndAngle(double val) const
{
    return PyThrowBadEs(impObj()->setEndAngle(val));
}

double PyDbArc::totalAngle() const
{
    return impObj()->totalAngle();
}

double PyDbArc::length() const
{
    return impObj()->length();
}

double PyDbArc::thickness() const
{
    return impObj()->thickness();
}

void PyDbArc::setThickness(double val) const
{
    return PyThrowBadEs(impObj()->setThickness(val));
}

AcGeVector3d PyDbArc::normal() const
{
    return impObj()->normal();
}

void PyDbArc::setNormal(const AcGeVector3d& val) const
{
    return PyThrowBadEs(impObj()->setNormal(val));
}

PyGeCircArc3d PyDbArc::getAcGeCurve1() const
{
    AcGeCurve3d* pGeCurve = nullptr;
    PyThrowBadEs(impObj()->getAcGeCurve(pGeCurve));
    return PyGeCircArc3d(pGeCurve);
}

PyGeCircArc3d PyDbArc::getAcGeCurve2(const AcGeTol& tol) const
{
    AcGeCurve3d* pGeCurve = nullptr;
    PyThrowBadEs(impObj()->getAcGeCurve(pGeCurve, tol));
    return PyGeCircArc3d(pGeCurve);
}

std::string PyDbArc::className()
{
    return "AcDbArc";
}

PyRxClass PyDbArc::desc()
{
    return PyRxClass(AcDbArc::desc(), false);
}

PyDbArc PyDbArc::cloneFrom(const PyRxObject& src)
{
    return PyDbObjectCloneFrom<PyDbArc, AcDbArc>(src);
}

PyDbArc PyDbArc::cast(const PyRxObject& src)
{
    return PyDbObjectCast<PyDbArc>(src);
}

AcDbArc* PyDbArc::impObj(const std::source_location& src /*= std::source_location::current()*/) const
{
    if (m_pyImp == nullptr) [[unlikely]] {
        throw PyNullObject(src);
    }
    return static_cast<AcDbArc*>(m_pyImp.get());
}

//-----------------------------------------------------------------------------------
//PyDbCircle
void makePyDbCircleWrapper()
{
    constexpr const std::string_view ctords = "Overloads:\n"
        "- None: Any\n"
        "- center: PyGe.Point3d, normal: PyGe.Vector3d, radius: float\n"
        "- id: PyDb.ObjectId\n"
        "- id: PyDb.ObjectId, mode: PyDb.OpenMode\n"
        "- id: PyDb.ObjectId, mode: PyDb.OpenMode, erased: bool\n";

    PyDocString DS("Circle");
    class_<PyDbCircle, bases<PyDbCurve>>("Circle")
        .def(init<>())
        .def(init<const PyDbObjectId&>())
        .def(init<const PyDbObjectId&, AcDb::OpenMode>())
        .def(init<const PyDbObjectId&, AcDb::OpenMode, bool>())
        .def(init<const AcGePoint3d&, const AcGeVector3d&, double>(DS.CTOR(ctords, 2683)))
        .def("center", &PyDbCircle::center, DS.ARGS(2685))
        .def("setCenter", &PyDbCircle::setCenter, DS.ARGS({ "newCenter:PyGe.Point3d" }, 2690))
        .def("radius", &PyDbCircle::radius, DS.ARGS(2689))
        .def("setRadius", &PyDbCircle::setRadius, DS.ARGS({ "newRadius:float" }, 2694))
        .def("thickness", &PyDbCircle::thickness, DS.ARGS(2697))
        .def("setThickness", &PyDbCircle::setThickness, DS.ARGS({ "newThickness:float" }, 2695))
        .def("normal", &PyDbCircle::normal, DS.ARGS(2688))
        .def("setNormal", &PyDbCircle::setNormal, DS.ARGS({ "newNormal:PyGe.Vector3d" }, 2693))
        .def("circumference", &PyDbCircle::circumference, DS.ARGS(2686))
        .def("setCircumference", &PyDbCircle::setCircumference, DS.ARGS({ "newCircumference:float" }, 2691))
        .def("diameter", &PyDbCircle::diameter, DS.ARGS(2687))
        .def("setDiameter", &PyDbCircle::setDiameter, DS.ARGS({ "newDiameter:float" }, 2692))
        .def("getAcGeCurve", &PyDbCircle::getAcGeCurve1)
        .def("getAcGeCurve", &PyDbCircle::getAcGeCurve2, DS.ARGS({ "tol: PyGe.Tol = ..." }, 2775))
        .def("className", &PyDbCircle::className, DS.SARGS()).staticmethod("className")
        .def("desc", &PyDbCircle::desc, DS.SARGS(15560)).staticmethod("desc")
        .def("cloneFrom", &PyDbCircle::cloneFrom, DS.SARGS({ "otherObject: PyRx.RxObject" })).staticmethod("cloneFrom")
        .def("cast", &PyDbCircle::cast, DS.SARGS({ "otherObject: PyRx.RxObject" })).staticmethod("cast")
        ;
}

PyDbCircle::PyDbCircle()
    : PyDbCurve(new AcDbCircle(), true)
{
}

PyDbCircle::PyDbCircle(AcDbCircle* ptr, bool autoDelete)
    : PyDbCurve(ptr, autoDelete)
{
}

PyDbCircle::PyDbCircle(const PyDbObjectId& id, AcDb::OpenMode mode)
    : PyDbCurve(openAcDbObject<AcDbCircle>(id, mode), false)
{
}

PyDbCircle::PyDbCircle(const AcGePoint3d& cntr, const AcGeVector3d& nrm, double radius)
    : PyDbCurve(new AcDbCircle(cntr, nrm, radius), true)
{
}

PyDbCircle::PyDbCircle(const PyDbObjectId& id)
    : PyDbCircle(id, AcDb::OpenMode::kForRead)
{
}

PyDbCircle::PyDbCircle(const PyDbObjectId& id, AcDb::OpenMode mode, bool erased)
    : PyDbCurve(openAcDbObject<AcDbCircle>(id, mode, erased), false)
{
}

AcGePoint3d PyDbCircle::center() const
{
    return impObj()->center();
}

void PyDbCircle::setCenter(const AcGePoint3d& val) const
{
    return PyThrowBadEs(impObj()->setCenter(val));
}

double PyDbCircle::radius() const
{
    return impObj()->radius();
}

void PyDbCircle::setRadius(double val) const
{
    return PyThrowBadEs(impObj()->setRadius(val));
}

double PyDbCircle::thickness() const
{
    return impObj()->thickness();
}

void PyDbCircle::setThickness(double val) const
{
    return PyThrowBadEs(impObj()->setThickness(val));
}

AcGeVector3d PyDbCircle::normal() const
{
    return impObj()->normal();
}

void PyDbCircle::setNormal(const AcGeVector3d& val) const
{
    return PyThrowBadEs(impObj()->setNormal(val));
}

double PyDbCircle::circumference() const
{
#if defined(_BRXTARGET270)
    constexpr const double PI = 3.14159265358979323846;
    double circumference = 2 * PI * impObj()->radius();
    return circumference;
#else
    return impObj()->circumference();
#endif
}

void PyDbCircle::setCircumference(double val) const
{
#if defined(_BRXTARGET270)
    constexpr const double PI = 3.14159265358979323846;
    double radius = val / (2 * PI);
    return PyThrowBadEs(impObj()->setRadius(radius));
#else
    return PyThrowBadEs(impObj()->setCircumference(val));
#endif
}

double PyDbCircle::diameter() const
{
#if defined(_BRXTARGET270)
    return impObj()->radius() * 2;
#else
    return impObj()->diameter();
#endif
}

void PyDbCircle::setDiameter(double val) const
{
#if defined(_BRXTARGET270)
    return PyThrowBadEs(impObj()->setRadius(val / 2.0));
#else
    return PyThrowBadEs(impObj()->setDiameter(val));
#endif
}

PyGeCircArc3d PyDbCircle::getAcGeCurve1() const
{
    AcGeCurve3d* pGeCurve = nullptr;
    PyThrowBadEs(impObj()->getAcGeCurve(pGeCurve));
    return PyGeCircArc3d(pGeCurve);
}

PyGeCircArc3d PyDbCircle::getAcGeCurve2(const AcGeTol& tol) const
{
    AcGeCurve3d* pGeCurve = nullptr;
    PyThrowBadEs(impObj()->getAcGeCurve(pGeCurve, tol));
    return PyGeCircArc3d(pGeCurve);
}

std::string PyDbCircle::className()
{
    return "AcDbCircle";
}

PyRxClass PyDbCircle::desc()
{
    return PyRxClass(AcDbCircle::desc(), false);
}

PyDbCircle PyDbCircle::cloneFrom(const PyRxObject& src)
{
    return PyDbObjectCloneFrom<PyDbCircle, AcDbCircle>(src);
}

PyDbCircle PyDbCircle::cast(const PyRxObject& src)
{
    return PyDbObjectCast<PyDbCircle>(src);
}

AcDbCircle* PyDbCircle::impObj(const std::source_location& src /*= std::source_location::current()*/) const
{
    if (m_pyImp == nullptr) [[unlikely]] {
        throw PyNullObject(src);
    }
    return static_cast<AcDbCircle*>(m_pyImp.get());
}

//-----------------------------------------------------------------------------------
//PyDbLine
void makePyDbLineWrapper()
{
    constexpr const std::string_view ctords = "Overloads:\n"
        "- None: Any\n"
        "- start: PyGe.Point3d, end: PyGe.Point3d\n"
        "- id: PyDb.ObjectId\n"
        "- id: PyDb.ObjectId, mode: PyDb.OpenMode\n"
        "- id: PyDb.ObjectId, mode: PyDb.OpenMode, erased: bool\n";

    PyDocString DS("Line");
    class_<PyDbLine, bases<PyDbCurve>>("Line")
        .def(init<>())
        .def(init<const PyDbObjectId&>())
        .def(init<const PyDbObjectId&, AcDb::OpenMode>())
        .def(init<const PyDbObjectId&, AcDb::OpenMode, bool>())
        .def(init<const AcGePoint3d&, const AcGePoint3d&>(DS.CTOR(ctords, 6027)))
        .def("startPoint", &PyDbLine::startPoint, DS.ARGS(6081))
        .def("setStartPoint", &PyDbLine::setStartPoint, DS.ARGS({ "newStart:PyGe.Point3d" }, 6079))
        .def("endPoint", &PyDbLine::endPoint, DS.ARGS(6074))
        .def("setEndPoint", &PyDbLine::setEndPoint, DS.ARGS({ "newEnd:PyGe.Point3d" }, 6077))
        .def("thickness", &PyDbLine::thickness, DS.ARGS(6083))
        .def("setThickness", &PyDbLine::setThickness, DS.ARGS({ "newThickness:float" }, 6080))
        .def("normal", &PyDbLine::normal, DS.ARGS(6076))
        .def("setNormal", &PyDbLine::setNormal, DS.ARGS({ "newNormal:PyGe.Vector3d" }, 6078))
        .def("getOffsetCurvesGivenPlaneNormal", &PyDbLine::getOffsetCurvesGivenPlaneNormal, DS.ARGS({ "planeNormal:PyGe.Vector3d","offset:float" }, 6075))
        .def("getAcGeCurve", &PyDbLine::getAcGeCurve1)
        .def("getAcGeCurve", &PyDbLine::getAcGeCurve2, DS.ARGS({ "tol: PyGe.Tol = ..." }, 2775))
        .def("midPoint", &PyDbLine::midPoint, DS.ARGS())
        .def("direction", &PyDbLine::direction, DS.ARGS())
        .def("length", &PyDbLine::length, DS.ARGS())
        .def("className", &PyDbLine::className, DS.SARGS()).staticmethod("className")
        .def("desc", &PyDbLine::desc, DS.SARGS(15560)).staticmethod("desc")
        .def("cloneFrom", &PyDbLine::cloneFrom, DS.SARGS({ "otherObject: PyRx.RxObject" })).staticmethod("cloneFrom")
        .def("cast", &PyDbLine::cast, DS.SARGS({ "otherObject: PyRx.RxObject" })).staticmethod("cast")
        ;
}

PyDbLine::PyDbLine()
    : PyDbLine(new AcDbLine(), true)
{
}

PyDbLine::PyDbLine(const PyDbObjectId& id)
    : PyDbLine(openAcDbObject<AcDbLine>(id, AcDb::OpenMode::kForRead), false)
{
}

PyDbLine::PyDbLine(const PyDbObjectId& id, AcDb::OpenMode mode)
    : PyDbLine(openAcDbObject<AcDbLine>(id, mode), false)
{
}

PyDbLine::PyDbLine(const AcGePoint3d& start, const AcGePoint3d& end)
    : PyDbLine(new AcDbLine(start, end), true)
{
}

PyDbLine::PyDbLine(const PyDbObjectId& id, AcDb::OpenMode mode, bool erased)
    : PyDbLine(openAcDbObject<AcDbLine>(id, mode, erased), false)
{
}

PyDbLine::PyDbLine(AcDbLine* ptr, bool autoDelete)
    : PyDbCurve(ptr, autoDelete)
{
}

AcGePoint3d PyDbLine::startPoint() const
{
    return impObj()->startPoint();
}

void PyDbLine::setStartPoint(const AcGePoint3d& val) const
{
    return PyThrowBadEs(impObj()->setStartPoint(val));
}

AcGePoint3d PyDbLine::endPoint() const
{
    return impObj()->endPoint();
}

AcGePoint3d PyDbLine::midPoint() const
{
    AcGeLineSeg3d seg(impObj()->startPoint(), impObj()->endPoint());
    return seg.midPoint();
}

void PyDbLine::setEndPoint(const AcGePoint3d& val) const
{
    return PyThrowBadEs(impObj()->setEndPoint(val));
}

double PyDbLine::thickness() const
{
    return impObj()->thickness();
}

void PyDbLine::setThickness(double val) const
{
    return PyThrowBadEs(impObj()->setThickness(val));
}

AcGeVector3d PyDbLine::normal() const
{
    return impObj()->normal();
}

void PyDbLine::setNormal(const AcGeVector3d& val) const
{
    return PyThrowBadEs(impObj()->setNormal(val));
}

PyGeLineSeg3d PyDbLine::getAcGeCurve1() const
{
    AcGeCurve3d* pGeCurve = nullptr;
    PyThrowBadEs(impObj()->getAcGeCurve(pGeCurve));
    return PyGeLineSeg3d(pGeCurve);
}

PyGeLineSeg3d PyDbLine::getAcGeCurve2(const AcGeTol& tol) const
{
    AcGeCurve3d* pGeCurve = nullptr;
    PyThrowBadEs(impObj()->getAcGeCurve(pGeCurve, tol));
    return PyGeLineSeg3d(pGeCurve);
}

AcGeVector3d PyDbLine::direction() const
{
    return impObj()->endPoint() - impObj()->startPoint();
}

double PyDbLine::length() const
{
    AcGeLineSeg3d seg(impObj()->startPoint(), impObj()->endPoint());
    return seg.length();
}

std::string PyDbLine::className()
{
    return "AcDbLine";
}

PyRxClass PyDbLine::desc()
{
    return PyRxClass(AcDbLine::desc(), false);
}

PyDbLine PyDbLine::cloneFrom(const PyRxObject& src)
{
    return PyDbObjectCloneFrom<PyDbLine, AcDbLine>(src);
}

PyDbLine PyDbLine::cast(const PyRxObject& src)
{
    return PyDbObjectCast<PyDbLine>(src);
}

AcDbLine* PyDbLine::impObj(const std::source_location& src /*= std::source_location::current()*/) const
{
    if (m_pyImp == nullptr) [[unlikely]] {
        throw PyNullObject(src);
    }
    return static_cast<AcDbLine*>(m_pyImp.get());
}

//-----------------------------------------------------------------------------------
//PyDbXline
void makePyDbXlineWrapper()
{
    constexpr const std::string_view ctords = "Overloads:\n"
        "- None: Any\n"
        "- base: PyGe.Point3d, second: PyGe.Point3d\n"
        "- id: PyDb.ObjectId\n"
        "- id: PyDb.ObjectId, mode: PyDb.OpenMode\n"
        "- id: PyDb.ObjectId, mode: PyDb.OpenMode, erased: bool\n";

    PyDocString DS("Line");
    class_<PyDbXline, bases<PyDbCurve>>("Xline")
        .def(init<>())
        .def(init<const PyDbObjectId&>())
        .def(init<const PyDbObjectId&, AcDb::OpenMode>())
        .def(init<const PyDbObjectId&, AcDb::OpenMode, bool>())
        .def(init<const AcGePoint3d&, const AcGePoint3d&>(DS.CTOR(ctords)))
        .def("basePoint", &PyDbXline::basePoint, DS.ARGS(10332))
        .def("setBasePoint", &PyDbXline::setBasePoint, DS.ARGS({ "newStart:PyGe.Point3d" }, 10335))
        .def("unitDir", &PyDbXline::unitDir, DS.ARGS(10339))
        .def("setUnitDir", &PyDbXline::setUnitDir, DS.ARGS({ "vec:PyGe.Vector3d" }, 10337))
        .def("secondPoint", &PyDbXline::secondPoint, DS.ARGS(10334))
        .def("setSecondPoint", &PyDbXline::setSecondPoint, DS.ARGS({ "vec:PyGe.Point3d" }, 10336))
        .def("className", &PyDbXline::className, DS.SARGS()).staticmethod("className")
        .def("desc", &PyDbXline::desc, DS.SARGS(15560)).staticmethod("desc")
        .def("cloneFrom", &PyDbXline::cloneFrom, DS.SARGS({ "otherObject: PyRx.RxObject" })).staticmethod("cloneFrom")
        .def("cast", &PyDbXline::cast, DS.SARGS({ "otherObject: PyRx.RxObject" })).staticmethod("cast")
        ;
}

PyDbXline::PyDbXline()
    : PyDbXline(new AcDbXline(), true)
{
}

PyDbXline::PyDbXline(const PyDbObjectId& id)
    : PyDbXline(openAcDbObject<AcDbXline>(id), false)
{
}

PyDbXline::PyDbXline(const PyDbObjectId& id, AcDb::OpenMode mode)
    : PyDbXline(openAcDbObject<AcDbXline>(id, mode), false)
{
}

PyDbXline::PyDbXline(const PyDbObjectId& id, AcDb::OpenMode mode, bool erased)
    : PyDbXline(openAcDbObject<AcDbXline>(id, mode, erased), false)
{
}

PyDbXline::PyDbXline(const AcGePoint3d& base, const AcGePoint3d& second)
    : PyDbXline(new AcDbXline(), true)
{
    impObj()->setBasePoint(base);
    PyThrowBadEs(impObj()->setSecondPoint(second));
}

PyDbXline::PyDbXline(AcDbXline* ptr, bool autoDelete)
    : PyDbCurve(ptr, autoDelete)
{
}

AcGePoint3d PyDbXline::basePoint() const
{
    return impObj()->basePoint();
}

void PyDbXline::setBasePoint(const AcGePoint3d& pt) const
{
    impObj()->setBasePoint(pt);
}

AcGeVector3d PyDbXline::unitDir() const
{
    return impObj()->unitDir();
}

void PyDbXline::setUnitDir(const AcGeVector3d& vec) const
{
    impObj()->setUnitDir(vec);
}

AcGePoint3d PyDbXline::secondPoint() const
{
    return impObj()->secondPoint();
}

void PyDbXline::setSecondPoint(const AcGePoint3d& pt) const
{
    PyThrowBadEs(impObj()->setSecondPoint(pt));
}

std::string PyDbXline::className()
{
    return "AcDbXline";
}

PyRxClass PyDbXline::desc()
{
    return PyRxClass(AcDbXline::desc(), false);
}

PyDbXline PyDbXline::cloneFrom(const PyRxObject& src)
{
    return PyDbObjectCloneFrom<PyDbXline, AcDbXline>(src);
}

PyDbXline PyDbXline::cast(const PyRxObject& src)
{
    return PyDbObjectCast<PyDbXline>(src);
}

AcDbXline* PyDbXline::impObj(const std::source_location& src /*= std::source_location::current()*/) const
{
    if (m_pyImp == nullptr) [[unlikely]] {
        throw PyNullObject(src);
    }
    return static_cast<AcDbXline*>(m_pyImp.get());
}

//-----------------------------------------------------------------------------------
//PyDbRay
void makePyDbRayWrapper()
{
    constexpr const std::string_view ctords = "Overloads:\n"
        "- None: Any\n"
        "- base: PyGe.Point3d, second: PyGe.Point3d\n"
        "- id: PyDb.ObjectId\n"
        "- id: PyDb.ObjectId, mode: PyDb.OpenMode\n"
        "- id: PyDb.ObjectId, mode: PyDb.OpenMode, erased: bool\n";

    PyDocString DS("Line");
    class_<PyDbRay, bases<PyDbCurve>>("Ray")
        .def(init<>())
        .def(init<const PyDbObjectId&>())
        .def(init<const PyDbObjectId&, AcDb::OpenMode>())
        .def(init<const PyDbObjectId&, AcDb::OpenMode, bool>())
        .def(init<const AcGePoint3d&, const AcGePoint3d&>(DS.CTOR(ctords)))
        .def("basePoint", &PyDbRay::basePoint, DS.ARGS(8123))
        .def("setBasePoint", &PyDbRay::setBasePoint, DS.ARGS({ "newStart:PyGe.Point3d" }, 8126))
        .def("unitDir", &PyDbRay::unitDir, DS.ARGS(8130))
        .def("setUnitDir", &PyDbRay::setUnitDir, DS.ARGS({ "vec:PyGe.Vector3d" }, 8128))
        .def("secondPoint", &PyDbRay::secondPoint, DS.ARGS(8126))
        .def("setSecondPoint", &PyDbRay::setSecondPoint, DS.ARGS({ "vec:PyGe.Point3d" }, 8127))
        .def("className", &PyDbRay::className, DS.SARGS()).staticmethod("className")
        .def("desc", &PyDbRay::desc, DS.SARGS(15560)).staticmethod("desc")
        .def("cloneFrom", &PyDbRay::cloneFrom, DS.SARGS({ "otherObject: PyRx.RxObject" })).staticmethod("cloneFrom")
        .def("cast", &PyDbRay::cast, DS.SARGS({ "otherObject: PyRx.RxObject" })).staticmethod("cast")
        ;
}

PyDbRay::PyDbRay()
    : PyDbRay(new AcDbRay(), true)
{
}

PyDbRay::PyDbRay(const PyDbObjectId& id)
    : PyDbRay(openAcDbObject<AcDbRay>(id), false)
{
}

PyDbRay::PyDbRay(const PyDbObjectId& id, AcDb::OpenMode mode)
    : PyDbRay(openAcDbObject<AcDbRay>(id, mode), false)
{
}

PyDbRay::PyDbRay(const PyDbObjectId& id, AcDb::OpenMode mode, bool erased)
    : PyDbRay(openAcDbObject<AcDbRay>(id, mode, erased), false)
{
}

PyDbRay::PyDbRay(const AcGePoint3d& base, const AcGePoint3d& second)
    : PyDbRay(new AcDbRay(), true)
{
    impObj()->setBasePoint(base);
    PyThrowBadEs(impObj()->setSecondPoint(second));
}

PyDbRay::PyDbRay(AcDbRay* ptr, bool autoDelete)
    : PyDbCurve(ptr, autoDelete)
{
}

AcGePoint3d PyDbRay::basePoint() const
{
    return impObj()->basePoint();
}

void PyDbRay::setBasePoint(const AcGePoint3d& pt) const
{
    impObj()->setBasePoint(pt);
}

AcGeVector3d PyDbRay::unitDir() const
{
    return impObj()->unitDir();
}

void PyDbRay::setUnitDir(const AcGeVector3d& vec) const
{
    impObj()->setUnitDir(vec);
}

AcGePoint3d PyDbRay::secondPoint() const
{
    return impObj()->secondPoint();
}

void PyDbRay::setSecondPoint(const AcGePoint3d& pt) const
{
    PyThrowBadEs(impObj()->setSecondPoint(pt));
}

std::string PyDbRay::className()
{
    return "AcDbRay";
}

PyRxClass PyDbRay::desc()
{
    return PyRxClass(AcDbRay::desc(), false);
}

PyDbRay PyDbRay::cloneFrom(const PyRxObject& src)
{
    return PyDbObjectCloneFrom<PyDbRay, AcDbRay>(src);
}

PyDbRay PyDbRay::cast(const PyRxObject& src)
{
    return PyDbObjectCast<PyDbRay>(src);
}

AcDbRay* PyDbRay::impObj(const std::source_location& src /*= std::source_location::current()*/) const
{
    if (m_pyImp == nullptr) [[unlikely]] {
        throw PyNullObject(src);
    }
    return static_cast<AcDbRay*>(m_pyImp.get());
}

//-----------------------------------------------------------------------------------
//PyDbPolyline
static auto shallowClone(const AcDbPolyline& pline) -> AcDbAcDbPolylineUPtr
{
    return AcDbAcDbPolylineUPtr{ static_cast<AcDbPolyline*>(pline.clone()) };
}

static auto getCompositCurve(const AcDbPolyline& pline) -> std::unique_ptr<AcGeCompositeCurve3d>
{
    AcGeCurve3d* pcurve = nullptr;
    PyThrowBadEs(pline.getAcGeCurve(pcurve));
    return std::unique_ptr<AcGeCompositeCurve3d>(static_cast<AcGeCompositeCurve3d*>(pcurve));
}

static void tessellateArc(const AcGeCircArc3d& arc, AcGePoint3dArray& outPts, double tol = 0.0001)
{
    const double R = arc.radius();
    double start = arc.startAng();
    double end = arc.endAng();
    if (end < start)
        end += 6.283185307179586; // 2 * PI

    double sweep = end - start;
    if (sweep < 1e-9)
        return;

    if (R <= tol)
    {
        outPts.append(arc.startPoint());
        return;
    }

    // Maximum angular step from sagitta: tol = R(1 - cos(theta/2))
    double thetaMax = 2.0 * acos(std::max(-1.0, std::min(1.0, 1.0 - tol / R)));
    if (thetaMax <= 1e-9)
        thetaMax = sweep;

    const int nSegs = std::max(static_cast<int>(ceil(sweep / thetaMax)), 1);
    const double dAng = sweep / nSegs;

    for (int i = 0; i < nSegs; ++i)
    {
        double a = start + (dAng * i);
        outPts.append(arc.evalPoint(a));
    }
}

static auto getPolyPoints(const AcGeCompositeCurve3d& cc) -> AcGePoint3dArray
{
    AcGePoint3dArray polypoints;
    AcGeVoidPointerArray curveList;
    cc.getCurveList(curveList);
    for (const auto* pvoid : curveList)
    {
        if (pvoid != nullptr)
        {
            const auto* pItem = static_cast<const AcGeEntity3d*>(pvoid);
            if (pItem->type() == AcGe::kLineSeg3d)
            {
                const auto* tmp = static_cast<const AcGeLineSeg3d*>(pItem);
                polypoints.append(tmp->startPoint());
            }
            else if (pItem->type() == AcGe::kCircArc3d)
            {
                const auto* tmp = static_cast<const AcGeCircArc3d*>(pItem);
                tessellateArc(*tmp, polypoints);
            }
        }
    }
    AcGePoint3d lastPt;
    if (cc.hasEndPoint(lastPt))
        polypoints.append(lastPt);
    return std::move(polypoints);
}

static bool isPointInPolygon(const AcGePoint3dArray& polygon, const AcGePoint3d& testPoint)
{
    const int n = polygon.length();
    if (n < 3)
        return false;

    bool inside = false;
    const double x = testPoint.x;
    const double y = testPoint.y;

    for (int i = 0, j = n - 1; i < n; j = i++)
    {
        const double xi = polygon[i].x, yi = polygon[i].y;
        const double xj = polygon[j].x, yj = polygon[j].y;
        if (((yi > y) != (yj > y)) && (x < (xj - xi) * (y - yi) / (yj - yi) + xi))
        {
            inside = !inside;
        }
    }
    return inside;
}

static bool isPolygonCCW(const AcGePoint3dArray& polygon, const AcGeVector3d& normal)
{
    const size_t n = polygon.length();
    if (n < 3)
        return false;

    AcGeMatrix3d worldToPlane = AcGeMatrix3d::worldToPlane(normal);

    // Project all points to 2D
    std::vector<AcGePoint3d> projPts(n);
    for (size_t i = 0; i < n; ++i)
    {
        projPts[i] = polygon[i];
        projPts[i].transformBy(worldToPlane);
    }

    // Shoelace formula for signed area
    double area = 0.0;
    for (size_t i = 0; i < n; ++i)
    {
        const auto& p0 = projPts[i];
        const auto& p1 = projPts[(i + 1) % n];
        area += (p1.x - p0.x) * (p1.y + p0.y);
    }
    // If area is negative, polygon is CCW in the plane of 'normal'
    return area < 0.0;
}

void makePyDbPolylineWrapper()
{
    constexpr const std::string_view ctords = "Overloads:\n"
        "- None: Any\n"
        "- num_verts: int\n"
        "- pnts: list[PyGe.Point3d]\n"
        "- pnts: PyGe.Point2dArray\n"
        "- pnts: PyGe.Point3dArray\n"
        "- id: PyDb.ObjectId\n"
        "- id: PyDb.ObjectId, mode: PyDb.OpenMode\n"
        "- id: PyDb.ObjectId, mode: PyDb.OpenMode, erased: bool\n";

    PyDocString DS("Polyline");
    class_<PyDbPolyline, bases<PyDbCurve>>("Polyline")
        .def(init<>())
        .def(init<unsigned int>())
        .def(init<const PyGePoint2dArray&>())
        .def(init<const PyGePoint3dArray&>())
        .def(init<const boost::python::list&>())
        .def(init<const PyDbObjectId&>())
        .def(init<const PyDbObjectId&, AcDb::OpenMode>())
        .def(init<const PyDbObjectId&, AcDb::OpenMode, bool>(DS.CTOR(ctords, 7823)))
        .def("getPoint3dAt", &PyDbPolyline::getPoint3dAt, DS.ARGS({ "index:int" }, 7839))
        .def("getPoint2dAt", &PyDbPolyline::getPoint2dAt, DS.ARGS({ "index:int" }, 7839))
        .def("segType", &PyDbPolyline::segType, DS.ARGS({ "index:int" }, 7854))
        .def("onSegAt", &PyDbPolyline::onSegAt, DS.ARGS({ "index:int","point2d:PyGe.Point2d","parameter:float" }, 7850))
        .def("getLineSeg2dAt", &PyDbPolyline::getLineSeg2dAt, DS.ARGS({ "index:int" }, 7838))
        .def("getLineSeg3dAt", &PyDbPolyline::getLineSeg3dAt, DS.ARGS({ "index:int" }, 7838))
        .def("getArcSeg2dAt", &PyDbPolyline::getArcSeg2dAt, DS.ARGS({ "index:int" }, 7834))
        .def("getArcSeg3dAt", &PyDbPolyline::getArcSeg3dAt, DS.ARGS({ "index:int" }, 7834))
        .def("setClosed", &PyDbPolyline::setClosed, DS.ARGS({ "isClosed:bool" }, 7856))
        .def("setPlinegen", &PyDbPolyline::setPlinegen, DS.ARGS({ "usePlinegen:bool" }, 7860))
        .def("setElevation", &PyDbPolyline::setElevation, DS.ARGS({ "elevation:float" }, 7858))
        .def("setThickness", &PyDbPolyline::setThickness, DS.ARGS({ "newThickness:float" }, 7862))
        .def("setConstantWidth", &PyDbPolyline::setConstantWidth, DS.ARGS({ "width:float" }, 7857))
        .def("setNormal", &PyDbPolyline::setNormal, DS.ARGS({ "newNormal:PyGe.Vector3d" }, 7859))
        .def("isOnlyLines", &PyDbPolyline::isOnlyLines, DS.ARGS(7844))
        .def("hasPlinegen", &PyDbPolyline::hasPlinegen, DS.ARGS(7842))
        .def("elevation", &PyDbPolyline::elevation, DS.ARGS(7833))
        .def("thickness", &PyDbPolyline::thickness, DS.ARGS(7865))
        .def("getConstantWidth", &PyDbPolyline::getConstantWidth, DS.ARGS(7836))
        .def("normal", &PyDbPolyline::normal, DS.ARGS(7848))
        .def("addVertexAt", &PyDbPolyline::addVertexAt1)
        .def("addVertexAt", &PyDbPolyline::addVertexAt2, DS.ARGS({ "index:int","point2d:PyGe.Point2d","bulge:float=0.0","startWidth:float=-1.0","endWidth:float=-1.0" }, 7825))
        .def("removeVertexAt", &PyDbPolyline::removeVertexAt, DS.ARGS({ "index:int" }, 7851))
        .def("numVerts", &PyDbPolyline::numVerts, DS.ARGS(7849))
        .def("getBulgeAt", &PyDbPolyline::getBulgeAt, DS.ARGS({ "index:int" }, 7835))
        .def("getStartWidthAt", &PyDbPolyline::getStartWidthAt, DS.ARGS({ "index:int" }, 7840))
        .def("getEndWidthAt", &PyDbPolyline::getEndWidthAt, DS.ARGS({ "index:int" }, 7840))
        .def("setPointAt", &PyDbPolyline::setPointAt, DS.ARGS({ "index:int" ,"point2d:PyGe.Point2d" }, 7861))
        .def("setBulgeAt", &PyDbPolyline::setBulgeAt, DS.ARGS({ "index:int" ,"bulge:float" }, 7855))
        .def("setWidthsAt", &PyDbPolyline::setWidthsAt, DS.ARGS({ "index:int" ,"startWidth:float","endWidth:float" }, 7863))
        .def("minimizeMemory", &PyDbPolyline::minimizeMemory, DS.ARGS(7847))
        .def("maximizeMemory", &PyDbPolyline::maximizeMemory, DS.ARGS(7846))
        .def("reset", &PyDbPolyline::reset, DS.ARGS({ "reuse:bool" ,"numVertices:int" }, 7852))
        .def("hasBulges", &PyDbPolyline::hasBulges, DS.ARGS(7841))
        .def("hasVertexIdentifiers", &PyDbPolyline::hasVertexIdentifiers, DS.ARGS())
        .def("hasWidth", &PyDbPolyline::hasWidth, DS.ARGS(7843))
        .def("makeClosedIfStartAndEndVertexCoincide", &PyDbPolyline::makeClosedIfStartAndEndVertexCoincide, DS.ARGS({ "distanceTolerance:float" }, 7845))
        .def("getEcs", &PyDbPolyline::getEcs, DS.ARGS(7837))
        .def("getAcGeCurve", &PyDbPolyline::getAcGeCurve1)
        .def("getAcGeCurve", &PyDbPolyline::getAcGeCurve2, DS.ARGS({ "tol: PyGe.Tol = ..." }, 2775))
        .def("getAcGeCurve2d", &PyDbPolyline::getAcGeCurve2d, DS.ARGS())
        .def("toPoint2dList", &PyDbPolyline::toPoint2dList, DS.ARGS())
        .def("toPoint3dList", &PyDbPolyline::toPoint3dList, DS.ARGS())
        .def("toPoint3dArray", &PyDbPolyline::toPoint3dArray, DS.ARGS())
        .def("toList", &PyDbPolyline::toList, DS.ARGS())
        .def("isPointInside", &PyDbPolyline::isPointInside, DS.ARGS({ "pointWcs: PyGe.Point3d" }))
        .def("isCCW", &PyDbPolyline::isCCW, DS.ARGS())
        .def("simplify", &PyDbPolyline::simplify, DS.ARGS({ "distance: float" }))
        .def("length", &PyDbPolyline::length, DS.ARGS())
        .def("className", &PyDbPolyline::className, DS.SARGS()).staticmethod("className")
        .def("desc", &PyDbPolyline::desc, DS.SARGS(15560)).staticmethod("desc")
        .def("cloneFrom", &PyDbPolyline::cloneFrom, DS.SARGS({ "otherObject: PyRx.RxObject" })).staticmethod("cloneFrom")
        .def("cast", &PyDbPolyline::cast, DS.SARGS({ "otherObject: PyRx.RxObject" })).staticmethod("cast")
        ;

    enum_<AcDbPolyline::SegType>("SegType")
        .value("kLine", AcDbPolyline::SegType::kLine)
        .value("kArc", AcDbPolyline::SegType::kArc)
        .value("kCoincident", AcDbPolyline::SegType::kCoincident)
        .value("kPoint", AcDbPolyline::SegType::kPoint)
        .value("kEmpty", AcDbPolyline::SegType::kEmpty)
        ;
}

PyDbPolyline::PyDbPolyline()
    : PyDbPolyline(new AcDbPolyline(), true)
{
}

PyDbPolyline::PyDbPolyline(unsigned int num_verts)
    : PyDbPolyline(new AcDbPolyline(num_verts), true)
{
}

PyDbPolyline::PyDbPolyline(const PyDbObjectId& id)
    : PyDbPolyline(openAcDbObject<AcDbPolyline>(id, AcDb::OpenMode::kForRead), false)
{
}

PyDbPolyline::PyDbPolyline(const PyDbObjectId& id, AcDb::OpenMode mode)
    : PyDbPolyline(openAcDbObject<AcDbPolyline>(id, mode), false)
{
}

PyDbPolyline::PyDbPolyline(const PyDbObjectId& id, AcDb::OpenMode mode, bool erased)
    : PyDbPolyline(openAcDbObject<AcDbPolyline>(id, mode, erased), false)
{
}

PyDbPolyline::PyDbPolyline(const boost::python::list& pnts)
    : PyDbPolyline(new AcDbPolyline(boost::python::len(pnts)), true)
{
    const size_t len = boost::python::len(pnts);
    if (len == 0)
        return;

    auto pPoly = impObj();
    const auto first_item = pnts[0];

    const extract<AcGePoint2d> extractor2d(first_item);
    if (extractor2d.check())
    {
        for (size_t i = 0; i < len; ++i)
        {
            pPoly->addVertexAt(static_cast<int>(i), extract<AcGePoint2d>(pnts[i])());
        }
        return;
    }

    const extract<AcGePoint3d> extractor3d(first_item);
    if (extractor3d.check())
    {
        for (size_t i = 0; i < len; ++i)
        {
            const AcGePoint3d p3d = extract<AcGePoint3d>(pnts[i])();
            pPoly->addVertexAt(static_cast<int>(i), AcGePoint2d(p3d.x, p3d.y));
        }
        return;
    }

    const extract<boost::python::tuple> extractorTpl(first_item);
    if (extractorTpl.check())
    {
        for (size_t i = 0; i < len; ++i)
        {
            const boost::python::tuple tpl = extract<boost::python::tuple>(pnts[i])();
            if (boost::python::len(tpl) > 1)
            {
                pPoly->addVertexAt(static_cast<int>(i), PyListToAcGePoint2d(tpl));
            }
        }
        return;
    }

    const extract<boost::python::list> extractorList(first_item);
    if (extractorList.check())
    {
        for (size_t i = 0; i < len; ++i)
        {
            const boost::python::list lst = extract<boost::python::list>(pnts[i])();
            if (boost::python::len(lst) > 1)
            {
                pPoly->addVertexAt(static_cast<int>(i), PyListToAcGePoint2d(lst));
            }
        }
        return;
    }
}

PyDbPolyline::PyDbPolyline(const PyGePoint3dArray& pnts)
    : PyDbPolyline(new AcDbPolyline(pnts.size()), true)
{
    for (int i = 0; i < pnts.size(); i++)
        impObj()->addVertexAt(i, AcGePoint2d(pnts[i].x, pnts[i].y));
}

PyDbPolyline::PyDbPolyline(const PyGePoint2dArray& pnts)
    : PyDbPolyline(new AcDbPolyline(pnts.size()), true)
{
    for (int i = 0; i < pnts.size(); i++)
        impObj()->addVertexAt(i, pnts[i]);
}

PyDbPolyline::PyDbPolyline(AcDbPolyline* ptr, bool autoDelete)
    : PyDbCurve(ptr, autoDelete)
{
}

AcGePoint3d PyDbPolyline::getPoint3dAt(unsigned int idx) const
{
    AcGePoint3d pnt;
    if (auto es = impObj()->getPointAt(idx, pnt); es != eOk)
        throw PyErrorStatusException(es);
    return pnt;
}

AcGePoint2d PyDbPolyline::getPoint2dAt(unsigned int idx) const
{
    AcGePoint2d pnt;
    if (auto es = impObj()->getPointAt(idx, pnt); es != eOk)
        throw PyErrorStatusException(es);
    return pnt;
}

AcDbPolyline::SegType PyDbPolyline::segType(unsigned int index) const
{
    return impObj()->segType(index);
}

Adesk::Boolean PyDbPolyline::onSegAt(unsigned int index, const AcGePoint2d& pt2d, double param) const
{
    double _param = param;
    return impObj()->onSegAt(index, pt2d, _param);
}

PyGeLineSeg2d PyDbPolyline::getLineSeg2dAt(unsigned int index) const
{
    AcGeLineSeg2d seg;
    if (auto es = impObj()->getLineSegAt(index, seg); es != eOk)
        throw PyErrorStatusException(es);
    return PyGeLineSeg2d(seg.copy());
}

PyGeLineSeg3d PyDbPolyline::getLineSeg3dAt(unsigned int index) const
{
    AcGeLineSeg3d seg;
    if (auto es = impObj()->getLineSegAt(index, seg); es != eOk)
        throw PyErrorStatusException(es);
    return PyGeLineSeg3d(seg.copy());
}

PyGeCircArc2d PyDbPolyline::getArcSeg2dAt(unsigned int index) const
{
    AcGeCircArc2d seg;
    if (auto es = impObj()->getArcSegAt(index, seg); es != eOk)
        throw PyErrorStatusException(es);
    return PyGeCircArc2d(seg.copy());
}

PyGeCircArc3d PyDbPolyline::getArcSeg3dAt(unsigned int index) const
{
    AcGeCircArc3d seg;
    if (auto es = impObj()->getArcSegAt(index, seg); es != eOk)
        throw PyErrorStatusException(es);
    return PyGeCircArc3d(seg.copy());
}

void PyDbPolyline::setClosed(Adesk::Boolean val) const
{
    impObj()->setClosed(val);
}

void PyDbPolyline::setPlinegen(Adesk::Boolean val) const
{
    impObj()->setPlinegen(val);
}

void PyDbPolyline::setElevation(double val) const
{
    impObj()->setElevation(val);
}

void PyDbPolyline::setThickness(double val) const
{
    return PyThrowBadEs(impObj()->setThickness(val));
}

void PyDbPolyline::setConstantWidth(double val) const
{
    return PyThrowBadEs(impObj()->setConstantWidth(val));
}

void PyDbPolyline::setNormal(const AcGeVector3d& val) const
{
    return PyThrowBadEs(impObj()->setNormal(val));
}

Adesk::Boolean PyDbPolyline::isOnlyLines() const
{
    return impObj()->isOnlyLines();
}

Adesk::Boolean PyDbPolyline::hasPlinegen() const
{
    return impObj()->hasPlinegen();
}

double PyDbPolyline::elevation() const
{
    return impObj()->elevation();
}

double PyDbPolyline::thickness() const
{
    return impObj()->thickness();
}

double PyDbPolyline::getConstantWidth() const
{
    double w = 0.0;
    if (auto es = impObj()->getConstantWidth(w); es != eOk)
        throw PyErrorStatusException(es);
    return w;
}

AcGeVector3d PyDbPolyline::normal() const
{
    return impObj()->normal();
}

void PyDbPolyline::addVertexAt1(unsigned int index, const AcGePoint2d& pnt) const
{
    return PyThrowBadEs(impObj()->addVertexAt(index, pnt));
}

void PyDbPolyline::addVertexAt2(unsigned int index, const AcGePoint2d& pnt, double bulge, double startWidth, double endWidth) const
{
    return PyThrowBadEs(impObj()->addVertexAt(index, pnt, bulge, startWidth, endWidth));
}

void PyDbPolyline::removeVertexAt(unsigned int index) const
{
    return PyThrowBadEs(impObj()->removeVertexAt(index));
}

unsigned int PyDbPolyline::numVerts() const
{
    return impObj()->numVerts();
}

double PyDbPolyline::getBulgeAt(unsigned int index) const
{
    double w = 0.0;
    PyThrowBadEs(impObj()->getBulgeAt(index, w));
    return w;
}

double PyDbPolyline::getStartWidthAt(unsigned int index) const
{
    double s = 0.0;
    double e = 0.0;
    PyThrowBadEs(impObj()->getWidthsAt(index, s, e));
    return s;
}

double PyDbPolyline::getEndWidthAt(unsigned int index) const
{
    double s = 0.0;
    double e = 0.0;
    PyThrowBadEs(impObj()->getWidthsAt(index, s, e));
    return e;
}

void PyDbPolyline::setPointAt(unsigned int index, const AcGePoint2d& pt) const
{
    return PyThrowBadEs(impObj()->setPointAt(index, pt));
}

void PyDbPolyline::setBulgeAt(unsigned int index, double bulge) const
{
    return PyThrowBadEs(impObj()->setBulgeAt(index, bulge));
}

void PyDbPolyline::setWidthsAt(unsigned int index, double startWidth, double endWidth) const
{
    return PyThrowBadEs(impObj()->setWidthsAt(index, startWidth, endWidth));
}

void PyDbPolyline::minimizeMemory() const
{
    return PyThrowBadEs(impObj()->minimizeMemory());
}

void PyDbPolyline::maximizeMemory() const
{
    return PyThrowBadEs(impObj()->maximizeMemory());
}

void PyDbPolyline::reset(Adesk::Boolean reuse, unsigned int numVerts) const
{
    impObj()->reset(reuse, numVerts);
}

Adesk::Boolean PyDbPolyline::hasBulges() const
{
    return impObj()->hasBulges();
}

Adesk::Boolean PyDbPolyline::hasVertexIdentifiers() const
{
    return impObj()->hasVertexIdentifiers();
}

Adesk::Boolean PyDbPolyline::hasWidth() const
{
    return impObj()->hasWidth();
}

void PyDbPolyline::makeClosedIfStartAndEndVertexCoincide(double distTol) const
{
#if defined(_GRXTARGET270) || defined(_BRXTARGET270)
    throw PyNotimplementedByHost();
#else
    return PyThrowBadEs(impObj()->makeClosedIfStartAndEndVertexCoincide(distTol));
#endif
}

PyGeCompositeCurve3d PyDbPolyline::getAcGeCurve1() const
{
    AcGeCurve3d* pGeCurve = nullptr;
    PyThrowBadEs(impObj()->getAcGeCurve(pGeCurve));
    return PyGeCompositeCurve3d(pGeCurve);
}

PyGeCompositeCurve3d PyDbPolyline::getAcGeCurve2(const AcGeTol& tol) const
{
    AcGeCurve3d* pGeCurve = nullptr;
    PyThrowBadEs(impObj()->getAcGeCurve(pGeCurve, tol));
    return PyGeCompositeCurve3d(pGeCurve);
}

PyGeCompositeCurve2d PyDbPolyline::getAcGeCurve2d() const
{
    AcGeIntArray own;
    AcGeVoidPointerArray arr;
    for (size_t idx = 0; idx < impObj()->numVerts(); idx++)
    {
        if (impObj()->segType(idx) == AcDbPolyline::kLine)
        {
            AcGeLineSeg2d* seg = new AcGeLineSeg2d();
            PyThrowBadEs(impObj()->getLineSegAt(idx, *seg));
            own.append(1);
            arr.append(seg);
        }
        else if (impObj()->segType(idx) == AcDbPolyline::kArc)
        {
            AcGeCircArc2d* seg = new AcGeCircArc2d();
            PyThrowBadEs(impObj()->getArcSegAt(idx, *seg));
            own.append(1);
            arr.append(seg);
        }
    }
    return PyGeCompositeCurve2d{ new AcGeCompositeCurve2d(arr, own) };
}

boost::python::list PyDbPolyline::toPoint2dList() const
{
    PyAutoLockGIL lock;
    boost::python::list pyList;
    const size_t count = impObj()->numVerts();
    for (int idx = 0; idx < count; idx++)
    {
        AcGePoint2d pnt;
        PyThrowBadEs(impObj()->getPointAt(idx, pnt));
        pyList.append(pnt);
    }
    return pyList;
}

boost::python::list PyDbPolyline::toPoint3dList() const
{
    PyAutoLockGIL lock;
    boost::python::list pyList;
    const size_t count = impObj()->numVerts();
    for (int idx = 0; idx < count; idx++)
    {
        AcGePoint3d pnt;
        PyThrowBadEs(impObj()->getPointAt(idx, pnt));
        pyList.append(pnt);
    }
    return pyList;
}

boost::python::list PyDbPolyline::toList() const
{
    PyAutoLockGIL lock;
    boost::python::list pyList;
    const size_t count = impObj()->numVerts();
    for (int idx = 0; idx < count; idx++)
    {
        AcGePoint2d pnt;
        PyThrowBadEs(impObj()->getPointAt(idx, pnt));
        pyList.append(boost::python::make_tuple(pnt.x, pnt.y));
    }
    return pyList;
}

PyGePoint3dArray PyDbPolyline::toPoint3dArray() const
{
    PyGePoint3dArray pyList;
    const size_t count = impObj()->numVerts();
    for (int idx = 0; idx < count; idx++)
    {
        AcGePoint3d pnt;
        PyThrowBadEs(impObj()->getPointAt(idx, pnt));
        pyList.push_back(pnt);
    }
    return pyList;
}

bool PyDbPolyline::isPointInside(const AcGePoint3d& pnt) const
{
    auto cc = getCompositCurve(*impObj());
    if (cc == nullptr)
        PyThrowBadEs(eNullPtr);
    auto pnts = getPolyPoints(*cc);
    if (!impObj()->isClosed())
    {
        AcGePoint3d pnt;
        impObj()->getStartPoint(pnt);
        pnts.append(pnt);
    }
    return isPointInPolygon(pnts, pnt);
}

bool PyDbPolyline::isCCW() const
{
    const size_t count = impObj()->numVerts();
    AcGePoint3dArray pnts;
    pnts.setPhysicalLength(count);
    for (int idx = 0; idx < count; idx++)
    {
        AcGePoint3d pnt;
        PyThrowBadEs(impObj()->getPointAt(idx, pnt));
        pnts.append(pnt);
    }
    return isPolygonCCW(pnts, impObj()->normal());
}

void PyDbPolyline::simplify(double dist) const
{
    try
    {
        if (!impObj()->isWriteEnabled())
        {
            PyThrowBadEs(eNotOpenForWrite);
            return;
        }
        if (!impObj()->isOnlyLines())
        {
            PyThrowBadEs(eInvalidInput);
            return;
        }
        const size_t count = impObj()->numVerts();
        using xy = boost::geometry::model::d2::point_xy<double>;
        boost::geometry::model::linestring<xy> line;
        line.reserve(count);
        for (int idx = 0; idx < count; idx++)
        {
            AcGePoint2d pnt;
            PyThrowBadEs(impObj()->getPointAt(idx, pnt));
            line.push_back(xy{ pnt.x, pnt.y });
        }
        boost::geometry::model::linestring<xy> simplified;
        boost::geometry::simplify(line, simplified, dist);
        if (simplified.size() < 2)
        {
            PyThrowBadEs(eInvalidInput);
            return;
        }
        for (int idx = count - 1; idx >= simplified.size(); idx--)
        {
            PyThrowBadEs(impObj()->removeVertexAt(idx));
        }
        if (impObj()->numVerts() != simplified.size())
        {
            PyThrowBadEs(impObj()->cancel());
            PyThrowBadEs(eInvalidInput);
            return;
        }
        for (int idx = 0; idx < simplified.size(); idx++)
        {
            PyThrowBadEs(impObj()->setPointAt(idx, AcGePoint2d(simplified[idx].x(), simplified[idx].y())));
        }
        PyThrowBadEs(impObj()->minimizeMemory());
    }
    catch (...)
    {
        PyThrowBadEs(impObj()->cancel());
        PyThrowBadEs(eInvalidInput);
    }
}

double PyDbPolyline::length() const
{
    double pram = 0;
    double dist = 0;
    PyThrowBadEs(impObj()->getEndParam(pram));
    PyThrowBadEs(impObj()->getDistAtParam(pram, dist));
    return dist;
}

std::string PyDbPolyline::className()
{
    return "AcDbPolyline";
}

PyRxClass PyDbPolyline::desc()
{
    return PyRxClass(AcDbPolyline::desc(), false);
}

PyDbPolyline PyDbPolyline::cloneFrom(const PyRxObject& src)
{
    return PyDbObjectCloneFrom<PyDbPolyline, AcDbPolyline>(src);
}

PyDbPolyline PyDbPolyline::cast(const PyRxObject& src)
{
    return PyDbObjectCast<PyDbPolyline>(src);
}

AcDbPolyline* PyDbPolyline::impObj(const std::source_location& src /*= std::source_location::current()*/) const
{
    if (m_pyImp == nullptr) [[unlikely]] {
        throw PyNullObject(src);
    }
    return static_cast<AcDbPolyline*>(m_pyImp.get());
}

//-----------------------------------------------------------------------------------
//PyDbDace
void makePyDbFaceWrapper()
{
    constexpr const std::string_view ctords = "Overloads:\n"
        "- None: Any\n"
        "- pt0 : PyGe.Point3d, pt1 : PyGe.Point3d, pt2 : PyGe.Point3d\n"
        "- pt0 : PyGe.Point3d, pt1 : PyGe.Point3d, pt2 : PyGe.Point3d,pt3 : PyGe.Point3d\n"
        "- pt0 : PyGe.Point3d, pt1 : PyGe.Point3d, pt2 : PyGe.Point3d, e0vis: bool, e1vis: bool, e2vis: bool, e3vis: bool\n"
        "- pt0 : PyGe.Point3d, pt1 : PyGe.Point3d, pt2 : PyGe.Point3d,pt3 : PyGe.Point3d, e0vis: bool, e1vis: bool, e2vis: bool, e3vis: bool\n"
        "- id: PyDb.ObjectId\n"
        "- id: PyDb.ObjectId, mode: PyDb.OpenMode\n"
        "- id: PyDb.ObjectId, mode: PyDb.OpenMode, erased: bool\n";

    PyDocString DS("Face");
    class_<PyDbFace, bases<PyDbEntity>>("Face")
        .def(init<>())
        .def(init<const PyDbObjectId&>())
        .def(init<const PyDbObjectId&, AcDb::OpenMode>())
        .def(init<const PyDbObjectId&, AcDb::OpenMode, bool>())
        .def(init<const AcGePoint3d&, const AcGePoint3d&, const AcGePoint3d&>())
        .def(init<const AcGePoint3d&, const AcGePoint3d&, const AcGePoint3d&, const AcGePoint3d&>())
        .def(init<const AcGePoint3d&, const AcGePoint3d&, const AcGePoint3d&, Adesk::Boolean, Adesk::Boolean, Adesk::Boolean, Adesk::Boolean>())
        .def(init<const AcGePoint3d&, const AcGePoint3d&, const AcGePoint3d&, const AcGePoint3d&, Adesk::Boolean, Adesk::Boolean, Adesk::Boolean, Adesk::Boolean>(DS.CTOR(ctords, 4555)))
        .def("getVertexAt", &PyDbFace::getVertexAt, DS.ARGS({ "vIndex:int" }, 4576))
        .def("setVertexAt", &PyDbFace::setVertexAt, DS.ARGS({ "vIndex:int","pnt:PyGe.Point3d" }, 4581))
        .def("isEdgeVisibleAt", &PyDbFace::isEdgeVisibleAt, DS.ARGS({ "vIndex:int" }, 4577))
        .def("makeEdgeVisibleAt", &PyDbFace::makeEdgeVisibleAt, DS.ARGS({ "vIndex:int" }, 4580))
        .def("makeEdgeInvisibleAt", &PyDbFace::makeEdgeInvisibleAt, DS.ARGS({ "vIndex:int" }, 4579))
        .def("intersectWith", &PyDbFace::intersectWith, DS.ARGS({ "linearEnt:PyGe.LinearEnt3d" }))
        .def("centroid", &PyDbFace::centroid, DS.ARGS())
        .def("className", &PyDbFace::className, DS.SARGS()).staticmethod("className")
        .def("desc", &PyDbFace::desc, DS.SARGS(15560)).staticmethod("desc")
        .def("cloneFrom", &PyDbFace::cloneFrom, DS.SARGS({ "otherObject: PyRx.RxObject" })).staticmethod("cloneFrom")
        .def("cast", &PyDbFace::cast, DS.SARGS({ "otherObject: PyRx.RxObject" })).staticmethod("cast")
        ;
}

PyDbFace::PyDbFace()
    : PyDbEntity(new AcDbFace(), true)
{
}

PyDbFace::PyDbFace(const PyDbObjectId& id)
    : PyDbFace(id, AcDb::OpenMode::kForRead)
{
}

PyDbFace::PyDbFace(const PyDbObjectId& id, AcDb::OpenMode mode)
    : PyDbEntity(openAcDbObject<AcDbFace>(id, mode), false)
{
}

PyDbFace::PyDbFace(AcDbFace* ptr, bool autoDelete)
    : PyDbEntity(ptr, autoDelete)
{
}

PyDbFace::PyDbFace(const AcGePoint3d& pt0, const AcGePoint3d& pt1, const AcGePoint3d& pt2)
    : PyDbEntity(new AcDbFace(pt0, pt1, pt2, Adesk::kTrue, Adesk::kTrue, Adesk::kTrue, Adesk::kTrue), true)
{
}

PyDbFace::PyDbFace(const AcGePoint3d& pt0, const AcGePoint3d& pt1, const AcGePoint3d& pt2, const AcGePoint3d& pt3)
    : PyDbEntity(new AcDbFace(pt0, pt1, pt2, pt3, Adesk::kTrue, Adesk::kTrue, Adesk::kTrue, Adesk::kTrue), true)
{
}

PyDbFace::PyDbFace(const AcGePoint3d& pt0, const AcGePoint3d& pt1, const AcGePoint3d& pt2, Adesk::Boolean e0vis, Adesk::Boolean e1vis, Adesk::Boolean e2vis, Adesk::Boolean e3vis)
    : PyDbEntity(new AcDbFace(pt0, pt1, pt2, e0vis, e1vis, e2vis, e3vis), true)
{
}

PyDbFace::PyDbFace(const AcGePoint3d& pt0, const AcGePoint3d& pt1, const AcGePoint3d& pt2, const AcGePoint3d& pt3, Adesk::Boolean e0vis, Adesk::Boolean e1vis, Adesk::Boolean e2vis, Adesk::Boolean e3vis)
    : PyDbEntity(new AcDbFace(pt0, pt1, pt2, pt3, e0vis, e1vis, e2vis, e3vis), true)
{
}

PyDbFace::PyDbFace(const PyDbObjectId& id, AcDb::OpenMode mode, bool erased)
    : PyDbEntity(openAcDbObject<AcDbFace>(id, mode, erased), false)
{
}

AcGePoint3d PyDbFace::getVertexAt(Adesk::UInt16 val) const
{
    AcGePoint3d rPoint;
    PyThrowBadEs(impObj()->getVertexAt(val, rPoint));
    return rPoint;
}

void PyDbFace::setVertexAt(Adesk::UInt16 val, const AcGePoint3d& pnt) const
{
    return PyThrowBadEs(impObj()->setVertexAt(val, pnt));
}

Adesk::Boolean PyDbFace::isEdgeVisibleAt(Adesk::UInt16 val) const
{
    Adesk::Boolean rval;
    PyThrowBadEs(impObj()->isEdgeVisibleAt(val, rval));
    return rval;
}

void PyDbFace::makeEdgeVisibleAt(Adesk::UInt16 val) const
{
    return PyThrowBadEs(impObj()->makeEdgeVisibleAt(val));
}

void PyDbFace::makeEdgeInvisibleAt(Adesk::UInt16 val) const
{
    return PyThrowBadEs(impObj()->makeEdgeInvisibleAt(val));
}

static bool checkTriangleIntersection(
    const AcGePoint3d& v0, const AcGePoint3d& v1, const AcGePoint3d& v2,
    const AcGeLinearEnt3d& linearEnt, AcGePoint3d& outPt)
{
    // Define explicit, descriptive tolerances at the top of the scope
    const double paramTol = 1e-5;
    const double baryTol = 1e-6;

    AcGePlane geoPlane(v0, v1, v2);

    // 1. Check if the line intersects the infinite plane
    if (!geoPlane.intersectWith(linearEnt, outPt)) {
        return false;
    }

    // 2. Air-tight Segment/Ray Parametric Boundary Check
    if (linearEnt.type() == AcGe::kLineSeg3d) {
        double param = linearEnt.paramOf(outPt);
        if (param < (0.0 - paramTol) || param >(1.0 + paramTol)) {
            return false;
        }
    }
    else if (linearEnt.type() == AcGe::kRay3d) {
        double param = linearEnt.paramOf(outPt);
        if (param < -paramTol) {
            return false;
        }
    }

    // 3. Robust 3D Barycentric coordinate bounds test
    AcGeVector3d u = v1 - v0;
    AcGeVector3d v = v2 - v0;
    AcGeVector3d w = outPt - v0;

    double u_dot_u = u.dotProduct(u);
    double u_dot_v = u.dotProduct(v);
    double v_dot_v = v.dotProduct(v);
    double w_dot_u = w.dotProduct(u);
    double w_dot_v = w.dotProduct(v);

    double denom = u_dot_u * v_dot_v - u_dot_v * u_dot_v;
    if (std::abs(denom) < 1e-9) {
        return false; // Safely bypass collinear / flat degenerate triangles
    }

    double s = (v_dot_v * w_dot_u - u_dot_v * w_dot_v) / denom;
    double t = (u_dot_u * w_dot_v - u_dot_v * w_dot_u) / denom;

    return (s >= -baryTol) && (t >= -baryTol) && ((s + t) <= 1.0 + baryTol);
}

// The main utility function matching your signature layout
static Acad::ErrorStatus faceIntersectWith(
    AcDbFace* pFace,
    const AcGeLinearEnt3d& linearEnt,
    AcGePoint3dArray& intersectionPoints)
{
    if (pFace == nullptr)
        return Acad::eNullPtr;

    AcGePoint3d p0, p1, p2, p3, intPt;
    PyThrowBadEs(pFace->getVertexAt(0, p0));
    PyThrowBadEs(pFace->getVertexAt(1, p1));
    PyThrowBadEs(pFace->getVertexAt(2, p2));
    PyThrowBadEs(pFace->getVertexAt(3, p3));

    // Test Triangle 1 (Vertices 0, 1, 2)
    if (checkTriangleIntersection(p0, p1, p2, linearEnt, intPt)) {
        intersectionPoints.append(intPt);
    }

    // Test Triangle 2 (Vertices 0, 2, 3) - Skip if a 3-sided face or degenerate quad
    if (p3 != p2 && p3 != p0) {
        if (checkTriangleIntersection(p0, p2, p3, linearEnt, intPt)) {
            if (intersectionPoints.isEmpty() || !intersectionPoints.last().isEqualTo(intPt)) {
                intersectionPoints.append(intPt);
            }
        }
    }

    return Acad::eOk;
}

boost::python::list PyDbFace::intersectWith(const PyGeLinearEnt3d& linearEnt) const
{
    AcGePoint3dArray intersectionPoints;
    PyThrowBadEs(faceIntersectWith(impObj(), *linearEnt.impObj(), intersectionPoints));
    return Point3dArrayToPyList(intersectionPoints);
}

AcGePoint3d PyDbFace::centroid() const
{
    const AcDbFace* pFace = impObj();
    AcGePoint3d pt0, pt1, pt2, pt3;

    // Extract all vertices
    pFace->getVertexAt(0, pt0);
    pFace->getVertexAt(1, pt1);
    pFace->getVertexAt(2, pt2);
    pFace->getVertexAt(3, pt3);

    // Per your requirement, we only consider 3-point faces.
    // In AutoCAD DXF/ObjectARX, a 3-point face duplicates the 3rd vertex into the 4th slot.
    if (pt2 == pt3)
    {
        // Formula for a triangle's centroid: (A + B + C) / 3
        double x = (pt0.x + pt1.x + pt2.x) / 3.0;
        double y = (pt0.y + pt1.y + pt2.y) / 3.0;
        double z = (pt0.z + pt1.z + pt2.z) / 3.0;
        return AcGePoint3d(x, y, z);
    }
    else
    {
        // Optional fallback: Handle 4-point quad centroid if it accidentally gets called
        double x = (pt0.x + pt1.x + pt2.x + pt3.x) / 4.0;
        double y = (pt0.y + pt1.y + pt2.y + pt3.y) / 4.0;
        double z = (pt0.z + pt1.z + pt2.z + pt3.z) / 4.0;
        return AcGePoint3d(x, y, z);
    }
}

std::string PyDbFace::className()
{
    return "AcDbFace";
}

PyRxClass PyDbFace::desc()
{
    return PyRxClass(AcDbFace::desc(), false);
}

PyDbFace PyDbFace::cloneFrom(const PyRxObject& src)
{
    return PyDbObjectCloneFrom<PyDbFace, AcDbFace>(src);
}

PyDbFace PyDbFace::cast(const PyRxObject& src)
{
    return PyDbObjectCast<PyDbFace>(src);
}

AcDbFace* PyDbFace::impObj(const std::source_location& src /*= std::source_location::current()*/) const
{
    if (m_pyImp == nullptr) [[unlikely]] {
        throw PyNullObject(src);
    }
    return static_cast<AcDbFace*>(m_pyImp.get());
}

//-----------------------------------------------------------------------------------
//AcDbFcf
void makePyDbFcfWrapper()
{
    constexpr const std::string_view ctords = "Overloads:\n"
        "- None: Any\n"
        "- val: str, pnt: PyGe.Point3d, normal: PyGe.Vector3d, direction: PyGe.Vector3d\n"
        "- id: PyDb.ObjectId\n"
        "- id: PyDb.ObjectId, mode: PyDb.OpenMode\n"
        "- id: PyDb.ObjectId, mode: PyDb.OpenMode, erased: bool\n";

    constexpr const std::string_view setDimstyleDataOverloads = "Overloads:\n"
        "- val: PyDb.DimStyleTableRecord\n"
        "- val: PyDb.ObjectId\n";

    PyDocString DS("Fcf");
    class_<PyDbFcf, bases<PyDbEntity>>("Fcf")
        .def(init<>())
        .def(init<const PyDbObjectId&>())
        .def(init<const PyDbObjectId&, AcDb::OpenMode>())
        .def(init<const PyDbObjectId&, AcDb::OpenMode, bool>())
        .def(init<const std::string&, const AcGePoint3d&, const AcGeVector3d&, const AcGeVector3d&>(DS.CTOR(ctords, 4585)))
        .def("setText", &PyDbFcf::setText, DS.ARGS({ "newText:str" }, 4611))
        .def("text", &PyDbFcf::text, DS.ARGS({ "lineNo: int" }, 4613))
        .def("textAll", &PyDbFcf::textAll, DS.ARGS(4613))
        .def("setLocation", &PyDbFcf::setLocation, DS.ARGS({ "newLocation:PyGe.Point3d" }, 4609))
        .def("location", &PyDbFcf::location, DS.ARGS(4598))
        .def("setOrientation", &PyDbFcf::setOrientation, DS.ARGS({ "normal:PyGe.Vector3d","direction:PyGe.Vector3d" }, 4610))
        .def("normal", &PyDbFcf::normal, DS.ARGS(4599))
        .def("direction", &PyDbFcf::direction, DS.ARGS(4594))
        .def("getBoundingPoints", &PyDbFcf::getBoundingPoints, DS.ARGS(4596))
        .def("getBoundingPline", &PyDbFcf::getBoundingPline, DS.ARGS(4595))
        .def("setDimensionStyle", &PyDbFcf::setDimensionStyle, DS.ARGS({ "newStyle:PyDb.ObjectId" }, 4602))
        .def("dimensionStyle", &PyDbFcf::dimensionStyle, DS.ARGS(4589))
        .def("getDimstyleData", &PyDbFcf::getDimstyleData, DS.ARGS(4597))
        .def("setDimstyleData", &PyDbFcf::setDimstyleData2)
        .def("setDimstyleData", &PyDbFcf::setDimstyleData1, DS.OVRL(setDimstyleDataOverloads, 4605))
        .def("setDimVars", &PyDbFcf::setDimVars, DS.ARGS(4608))
        .def("dimclrd", &PyDbFcf::dimclrd, DS.ARGS(4587))
        .def("dimclrt", &PyDbFcf::dimclrt, DS.ARGS(4588))
        .def("dimgap", &PyDbFcf::dimgap, DS.ARGS(4590))
        .def("dimscale", &PyDbFcf::dimscale, DS.ARGS(4591))
        .def("dimtxsty", &PyDbFcf::dimtxsty, DS.ARGS(4592))
        .def("dimtxt", &PyDbFcf::dimtxt, DS.ARGS(4593))
        .def("setDimclrd", &PyDbFcf::setDimclrd, DS.ARGS({ "newColor:PyDb.Color" }, 4600))
        .def("setDimclrt", &PyDbFcf::setDimclrt, DS.ARGS({ "newColor:PyDb.Color" }, 4601))
        .def("setDimgap", &PyDbFcf::setDimgap, DS.ARGS({ "newGap:float" }, 4603))
        .def("setDimscale", &PyDbFcf::setDimscale, DS.ARGS({ "newScale:float" }, 4604))
        .def("setDimtxsty", &PyDbFcf::setDimtxsty, DS.ARGS({ "id: PyDb.ObjectId" }, 4606))
        .def("setDimtxt", &PyDbFcf::setDimtxt, DS.ARGS({ "newTextHeight:float" }, 4607))
        .def("className", &PyDbFcf::className, DS.SARGS()).staticmethod("className")
        .def("desc", &PyDbFcf::desc, DS.SARGS(15560)).staticmethod("desc")
        .def("cloneFrom", &PyDbFcf::cloneFrom, DS.SARGS({ "otherObject: PyRx.RxObject" })).staticmethod("cloneFrom")
        .def("cast", &PyDbFcf::cast, DS.SARGS({ "otherObject: PyRx.RxObject" })).staticmethod("cast")
        ;
}

PyDbFcf::PyDbFcf()
    : PyDbEntity(new AcDbFcf(), true)
{
}

PyDbFcf::PyDbFcf(AcDbFcf* ptr, bool autoDelete)
    : PyDbEntity(ptr, autoDelete)
{
}

PyDbFcf::PyDbFcf(const PyDbObjectId& id, AcDb::OpenMode mode)
    : PyDbEntity(openAcDbObject<AcDbFcf>(id, mode), false)
{
}

PyDbFcf::PyDbFcf(const std::string& str, const AcGePoint3d& pnt, const AcGeVector3d& normal, const AcGeVector3d& direction)
    : PyDbEntity(new AcDbFcf(AsWStr(str), pnt, normal, direction), true)
{
}

PyDbFcf::PyDbFcf(const PyDbObjectId& id)
    : PyDbFcf(id, AcDb::OpenMode::kForRead)
{
}

PyDbFcf::PyDbFcf(const PyDbObjectId& id, AcDb::OpenMode mode, bool erased)
    : PyDbEntity(openAcDbObject<AcDbFcf>(id, mode, erased), false)
{
}

void PyDbFcf::setText(const std::string& val) const
{
    impObj()->setText(AsWStr(val));
}

std::string PyDbFcf::text(int lineNo) const
{
    return wstr_to_utf8(impObj()->text(lineNo));
}

std::string PyDbFcf::textAll() const
{
    return wstr_to_utf8(impObj()->text());
}

void PyDbFcf::setLocation(const AcGePoint3d& val) const
{
    impObj()->setLocation(val);
}

AcGePoint3d PyDbFcf::location() const
{
    return impObj()->location();
}

void PyDbFcf::setOrientation(const AcGeVector3d& norm, const AcGeVector3d& dir) const
{
    impObj()->setOrientation(norm, dir);
}

AcGeVector3d PyDbFcf::normal() const
{
    return impObj()->normal();
}

AcGeVector3d PyDbFcf::direction() const
{
    return impObj()->direction();
}

boost::python::list PyDbFcf::getBoundingPoints() const
{
    PyAutoLockGIL loc;
    AcGePoint3dArray a;
    boost::python::list l;
    impObj()->getBoundingPoints(a);
    for (auto& p : a)
        l.append(p);
    return l;
}

boost::python::list PyDbFcf::getBoundingPline() const
{
    PyAutoLockGIL loc;
    AcGePoint3dArray a;
    boost::python::list l;
    impObj()->getBoundingPline(a);
    for (auto& p : a)
        l.append(p);
    return l;
}

void PyDbFcf::setDimensionStyle(const PyDbObjectId& id) const
{
    AcDbHardPointerId _id(id.m_id);
    impObj()->setDimensionStyle(_id);
}

PyDbObjectId PyDbFcf::dimensionStyle() const
{
    return PyDbObjectId(impObj()->dimensionStyle());
}

PyDbDimStyleTableRecord PyDbFcf::getDimstyleData() const
{
    AcDbDimStyleTableRecord* pSyle = nullptr;
    PyThrowBadEs(impObj()->getDimstyleData(pSyle));
    return PyDbDimStyleTableRecord(pSyle, true);
}

void PyDbFcf::setDimstyleData2(const PyDbDimStyleTableRecord& pNewData) const
{
    return PyThrowBadEs(impObj()->setDimstyleData(pNewData.impObj()));
}

void PyDbFcf::setDimstyleData1(const PyDbObjectId& newDataId) const
{
    return PyThrowBadEs(impObj()->setDimstyleData(newDataId.m_id));
}

void PyDbFcf::setDimVars() const
{
    impObj()->setDimVars();
}

AcCmColor PyDbFcf::dimclrd() const
{
    return impObj()->dimclrd();
}

AcCmColor PyDbFcf::dimclrt() const
{
    return impObj()->dimclrt();
}

double PyDbFcf::dimgap() const
{
    return impObj()->dimgap();
}

double PyDbFcf::dimscale() const
{
    return impObj()->dimscale();
}

PyDbObjectId PyDbFcf::dimtxsty() const
{
    return PyDbObjectId(impObj()->dimtxsty());
}

double PyDbFcf::dimtxt() const
{
    return impObj()->dimtxt();
}

void PyDbFcf::setDimclrd(AcCmColor& val) const
{
    return PyThrowBadEs(impObj()->setDimclrd(val));
}

void PyDbFcf::setDimclrt(AcCmColor& val) const
{
    return PyThrowBadEs(impObj()->setDimclrt(val));
}

void PyDbFcf::setDimgap(double val) const
{
    return PyThrowBadEs(impObj()->setDimgap(val));
}

void PyDbFcf::setDimscale(double val) const
{
    return PyThrowBadEs(impObj()->setDimscale(val));
}

void PyDbFcf::setDimtxsty(PyDbObjectId& val) const
{
    return PyThrowBadEs(impObj()->setDimtxsty(val.m_id));
}

void PyDbFcf::setDimtxt(double val) const
{
    return PyThrowBadEs(impObj()->setDimtxt(val));
}

std::string PyDbFcf::className()
{
    return "AcDbFcf";
}

PyRxClass PyDbFcf::desc()
{
    return PyRxClass(AcDbFcf::desc(), false);
}

PyDbFcf PyDbFcf::cloneFrom(const PyRxObject& src)
{
    return PyDbObjectCloneFrom<PyDbFcf, AcDbFcf>(src);
}

PyDbFcf PyDbFcf::cast(const PyRxObject& src)
{
    return PyDbObjectCast<PyDbFcf>(src);
}

AcDbFcf* PyDbFcf::impObj(const std::source_location& src /*= std::source_location::current()*/) const
{
    if (m_pyImp == nullptr) [[unlikely]] {
        throw PyNullObject(src);
    }
    return static_cast<AcDbFcf*>(m_pyImp.get());
}

//-----------------------------------------------------------------------------------
//AcDbSolid
void makePyDbSolidWrapper()
{
    constexpr const std::string_view ctords = "Overloads:\n"
        "- None: Any\n"
        "- pnt0: PyGe.Point3d, pnt1: PyGe.Point3d, pnt2: PyGe.Point3d\n"
        "- pnt0: PyGe.Point3d, pnt1: PyGe.Point3d, pnt2: PyGe.Point3d, pnt3: PyGe.Point3d\n"
        "- id: PyDb.ObjectId\n"
        "- id: PyDb.ObjectId, mode: PyDb.OpenMode\n"
        "- id: PyDb.ObjectId, mode: PyDb.OpenMode, erased: bool\n";

    PyDocString DS("Solid");
    class_<PyDbSolid, bases<PyDbEntity>>("Solid")
        .def(init<>())
        .def(init<const PyDbObjectId&>())
        .def(init<const PyDbObjectId&, AcDb::OpenMode>())
        .def(init<const PyDbObjectId&, AcDb::OpenMode, bool>())
        .def(init<const AcGePoint3d&, const AcGePoint3d&, const AcGePoint3d&>())
        .def(init<const AcGePoint3d&, const AcGePoint3d&, const AcGePoint3d&, const AcGePoint3d&>(DS.CTOR(ctords, 8653)))
        .def("getPointAt", &PyDbSolid::getPointAt, DS.ARGS({ "idx: int" }, 8668))
        .def("setPointAt", &PyDbSolid::setPointAt, DS.ARGS({ "idx: int","pt: PyGe.Point3d" }, 8672))
        .def("thickness", &PyDbSolid::thickness, DS.ARGS(8675))
        .def("setThickness", &PyDbSolid::setThickness, DS.ARGS({ "thickness: float" }, 8673))
        .def("normal", &PyDbSolid::normal, DS.ARGS(8669))
        .def("setNormal", &PyDbSolid::setNormal, DS.ARGS({ "normal: PyGe.Vector3d" }, 8671))
        .def("className", &PyDbSolid::className, DS.SARGS()).staticmethod("className")
        .def("desc", &PyDbSolid::desc, DS.SARGS(15560)).staticmethod("desc")
        .def("cloneFrom", &PyDbSolid::cloneFrom, DS.SARGS({ "otherObject: PyRx.RxObject" })).staticmethod("cloneFrom")
        .def("cast", &PyDbSolid::cast, DS.SARGS({ "otherObject: PyRx.RxObject" })).staticmethod("cast")
        ;
}

PyDbSolid::PyDbSolid()
    : PyDbSolid(new AcDbSolid(), true)
{
}

PyDbSolid::PyDbSolid(const PyDbObjectId& id)
    : PyDbSolid(openAcDbObject<AcDbSolid>(id, AcDb::kForRead), false)
{
}

PyDbSolid::PyDbSolid(const PyDbObjectId& id, AcDb::OpenMode mode)
    : PyDbSolid(openAcDbObject<AcDbSolid>(id, mode), false)
{
}

PyDbSolid::PyDbSolid(const PyDbObjectId& id, AcDb::OpenMode mode, bool erased)
    : PyDbSolid(openAcDbObject<AcDbSolid>(id, mode, erased), false)
{
}

PyDbSolid::PyDbSolid(const AcGePoint3d& pnt0, const AcGePoint3d& pnt1, const AcGePoint3d& pnt2)
    : PyDbSolid(new AcDbSolid(pnt0, pnt1, pnt2), true)
{
}

PyDbSolid::PyDbSolid(const AcGePoint3d& pnt0, const AcGePoint3d& pnt1, const AcGePoint3d& pnt2, const AcGePoint3d& pnt3)
    : PyDbSolid(new AcDbSolid(pnt0, pnt1, pnt2, pnt3), true)
{
}

PyDbSolid::PyDbSolid(AcDbSolid* ptr, bool autoDelete)
    : PyDbEntity(ptr, autoDelete)
{
}

AcGePoint3d PyDbSolid::getPointAt(Adesk::UInt16 idx) const
{
    AcGePoint3d pntRes;
    PyThrowBadEs(impObj()->getPointAt(idx, pntRes));
    return pntRes;
}

void PyDbSolid::setPointAt(Adesk::UInt16 idx, const AcGePoint3d& val) const
{
    PyThrowBadEs(impObj()->setPointAt(idx, val));
}

double PyDbSolid::thickness() const
{
    return impObj()->thickness();
}

void PyDbSolid::setThickness(double val) const
{
    PyThrowBadEs(impObj()->setThickness(val));
}

AcGeVector3d PyDbSolid::normal() const
{
    return impObj()->normal();
}

void PyDbSolid::setNormal(const AcGeVector3d& val) const
{
    PyThrowBadEs(impObj()->setNormal(val));
}

std::string PyDbSolid::className()
{
    return "AcDbSolid";
}

PyRxClass PyDbSolid::desc()
{
    return PyRxClass(AcDbSolid::desc(), false);
}

PyDbSolid PyDbSolid::cloneFrom(const PyRxObject& src)
{
    return PyDbObjectCloneFrom<PyDbSolid, AcDbSolid>(src);
}

PyDbSolid PyDbSolid::cast(const PyRxObject& src)
{
    return PyDbObjectCast<PyDbSolid>(src);
}

AcDbSolid* PyDbSolid::impObj(const std::source_location& src /*= std::source_location::current()*/) const
{
    if (m_pyImp == nullptr) [[unlikely]] {
        throw PyNullObject(src);
    }
    return static_cast<AcDbSolid*>(m_pyImp.get());
}

//-----------------------------------------------------------------------------------
//AcDbTrace
void makePyDbTraceWrapper()
{
    constexpr const std::string_view ctords = "Overloads:\n"
        "- None: Any\n"
        "- pnt0: PyGe.Point3d, pnt1: PyGe.Point3d, pnt2: PyGe.Point3d, pnt3: PyGe.Point3d\n"
        "- id: PyDb.ObjectId\n"
        "- id: PyDb.ObjectId, mode: PyDb.OpenMode\n"
        "- id: PyDb.ObjectId, mode: PyDb.OpenMode, erased: bool\n";

    PyDocString DS("Trace");
    class_<PyDbTrace, bases<PyDbEntity>>("Trace")
        .def(init<>())
        .def(init<const PyDbObjectId&>())
        .def(init<const PyDbObjectId&, AcDb::OpenMode>())
        .def(init<const PyDbObjectId&, AcDb::OpenMode, bool>())
        .def(init<const AcGePoint3d&, const AcGePoint3d&, const AcGePoint3d&, const AcGePoint3d&>(DS.CTOR(ctords, 9769)))
        .def("getPointAt", &PyDbTrace::getPointAt, DS.ARGS({ "idx: int" }, 9773))
        .def("setPointAt", &PyDbTrace::setPointAt, DS.ARGS({ "idx: int","pt: PyGe.Point3d" }, 9778))
        .def("thickness", &PyDbTrace::thickness, DS.ARGS(9781))
        .def("setThickness", &PyDbTrace::setThickness, DS.ARGS({ "thickness: float" }, 9779))
        .def("normal", &PyDbTrace::normal, DS.ARGS(9775))
        .def("setNormal", &PyDbTrace::setNormal, DS.ARGS({ "normal: PyGe.Vector3d" }, 9777))
        .def("className", &PyDbTrace::className, DS.SARGS()).staticmethod("className")
        .def("desc", &PyDbTrace::desc, DS.SARGS(15560)).staticmethod("desc")
        .def("cloneFrom", &PyDbTrace::cloneFrom, DS.SARGS({ "otherObject: PyRx.RxObject" })).staticmethod("cloneFrom")
        .def("cast", &PyDbTrace::cast, DS.SARGS({ "otherObject: PyRx.RxObject" })).staticmethod("cast")
        ;
}

PyDbTrace::PyDbTrace()
    : PyDbTrace(new AcDbTrace(), true)
{
}

PyDbTrace::PyDbTrace(const PyDbObjectId& id)
    : PyDbTrace(openAcDbObject<AcDbTrace>(id, AcDb::kForRead), false)
{
}

PyDbTrace::PyDbTrace(const PyDbObjectId& id, AcDb::OpenMode mode)
    : PyDbTrace(openAcDbObject<AcDbTrace>(id, mode), false)
{
}

PyDbTrace::PyDbTrace(const PyDbObjectId& id, AcDb::OpenMode mode, bool erased)
    : PyDbTrace(openAcDbObject<AcDbTrace>(id, mode, erased), false)
{
}

PyDbTrace::PyDbTrace(const AcGePoint3d& pnt0, const AcGePoint3d& pnt1, const AcGePoint3d& pnt2, const AcGePoint3d& pnt3)
    : PyDbTrace(new AcDbTrace(pnt0, pnt1, pnt2, pnt3), true)
{
}

PyDbTrace::PyDbTrace(AcDbTrace* ptr, bool autoDelete)
    : PyDbEntity(ptr, autoDelete)
{
}

AcGePoint3d PyDbTrace::getPointAt(Adesk::UInt16 idx) const
{
    AcGePoint3d pntRes;
    PyThrowBadEs(impObj()->getPointAt(idx, pntRes));
    return pntRes;
}

void PyDbTrace::setPointAt(Adesk::UInt16 idx, const AcGePoint3d& val) const
{
    PyThrowBadEs(impObj()->setPointAt(idx, val));
}

double PyDbTrace::thickness() const
{
    return impObj()->thickness();
}

void PyDbTrace::setThickness(double val) const
{
    PyThrowBadEs(impObj()->setThickness(val));
}

AcGeVector3d PyDbTrace::normal() const
{
    return impObj()->normal();
}

void PyDbTrace::setNormal(const AcGeVector3d& val) const
{
    PyThrowBadEs(impObj()->setNormal(val));
}

std::string PyDbTrace::className()
{
    return "AcDbTrace";
}

PyRxClass PyDbTrace::desc()
{
    return PyRxClass(AcDbTrace::desc(), false);
}

PyDbTrace PyDbTrace::cloneFrom(const PyRxObject& src)
{
    return PyDbObjectCloneFrom<PyDbTrace, AcDbTrace>(src);
}

PyDbTrace PyDbTrace::cast(const PyRxObject& src)
{
    return PyDbObjectCast<PyDbTrace>(src);
}

AcDbTrace* PyDbTrace::impObj(const std::source_location& src /*= std::source_location::current()*/) const
{
    if (m_pyImp == nullptr) [[unlikely]] {
        throw PyNullObject(src);
    }
    return static_cast<AcDbTrace*>(m_pyImp.get());
}

//-----------------------------------------------------------------------------------
//AcDbShape
void makePyDbShapeWrapper()
{
    constexpr const std::string_view ctords = "Overloads:\n"
        "- None: Any\n"
        "- pnt: PyGe.Point3d, size: float, rotation: float, widthFactor: float\n"
        "- id: PyDb.ObjectId\n"
        "- id: PyDb.ObjectId, mode: PyDb.OpenMode\n"
        "- id: PyDb.ObjectId, mode: PyDb.OpenMode, erased: bool\n";

    PyDocString DS("Shape");
    class_<PyDbShape, bases<PyDbEntity>>("Shape")
        .def(init<>())
        .def(init<const PyDbObjectId&>())
        .def(init<const PyDbObjectId&, AcDb::OpenMode>())
        .def(init<const PyDbObjectId&, AcDb::OpenMode, bool>())
        .def(init<const AcGePoint3d&, double, double, double>(DS.CTOR(ctords, 8585)))
        .def("position", &PyDbShape::position, DS.ARGS(8592))
        .def("setPosition", &PyDbShape::setPosition, DS.ARGS({ "newPosition: PyGe.Point3d" }, 8597))
        .def("size", &PyDbShape::size, DS.ARGS(8607))
        .def("setSize", &PyDbShape::setSize, DS.ARGS({ "newSize: float" }, 8601))
        .def("name", &PyDbShape::name, DS.ARGS(8589))
        .def("setName", &PyDbShape::setName, DS.ARGS({ "newName: str" }, 8594))
        .def("rotation", &PyDbShape::rotation, DS.ARGS(8593))
        .def("setRotation", &PyDbShape::setRotation, DS.ARGS({ "newRotation: float" }, 8598))
        .def("widthFactor", &PyDbShape::widthFactor, DS.ARGS(8611))
        .def("setWidthFactor", &PyDbShape::setWidthFactor, DS.ARGS({ "newWidthFactor: float" }, 8604))
        .def("oblique", &PyDbShape::oblique, DS.ARGS(8591))
        .def("setOblique", &PyDbShape::setOblique, DS.ARGS({ "newOblique: float" }, 8596))
        .def("thickness", &PyDbShape::thickness, DS.ARGS(8610))
        .def("setThickness", &PyDbShape::setThickness, DS.ARGS({ "newThickness: float" }, 8603))
        .def("normal", &PyDbShape::normal, DS.ARGS(8590))
        .def("setNormal", &PyDbShape::setNormal, DS.ARGS({ "newNormal: PyGe.Vector3d" }, 8595))
        .def("shapeNumber", &PyDbShape::shapeNumber, DS.ARGS(8606))
        .def("setShapeNumber", &PyDbShape::setShapeNumber, DS.ARGS({ "newShapeIndex: int" }, 8600))
        .def("styleId", &PyDbShape::styleId, DS.ARGS(8608))
        .def("setStyleId", &PyDbShape::setStyleId, DS.ARGS({ "newStyleId: PyDb.ObjectId" }, 8602))
        .def("className", &PyDbShape::className, DS.SARGS()).staticmethod("className")
        .def("desc", &PyDbShape::desc, DS.SARGS(15560)).staticmethod("desc")
        .def("cloneFrom", &PyDbShape::cloneFrom, DS.SARGS({ "otherObject: PyRx.RxObject" })).staticmethod("cloneFrom")
        .def("cast", &PyDbShape::cast, DS.SARGS({ "otherObject: PyRx.RxObject" })).staticmethod("cast")
        ;
}

PyDbShape::PyDbShape()
    : PyDbShape(new AcDbShape(), true)
{
}

PyDbShape::PyDbShape(const PyDbObjectId& id)
    : PyDbShape(openAcDbObject<AcDbShape>(id, AcDb::kForRead), false)
{
}

PyDbShape::PyDbShape(const PyDbObjectId& id, AcDb::OpenMode mode)
    : PyDbShape(openAcDbObject<AcDbShape>(id, mode), false)
{
}

PyDbShape::PyDbShape(const PyDbObjectId& id, AcDb::OpenMode mode, bool erased)
    : PyDbShape(openAcDbObject<AcDbShape>(id, mode, erased), false)
{
}

PyDbShape::PyDbShape(const AcGePoint3d& position, double size, double rotation, double widthFactor)
    : PyDbShape(new AcDbShape(position, size, rotation, widthFactor), true)
{
}

PyDbShape::PyDbShape(AcDbShape* ptr, bool autoDelete)
    : PyDbEntity(ptr, autoDelete)
{
}

AcGePoint3d PyDbShape::position() const
{
    return impObj()->position();
}

void PyDbShape::setPosition(const AcGePoint3d& val) const
{
    PyThrowBadEs(impObj()->setPosition(val));
}

double PyDbShape::size() const
{
    return impObj()->size();
}

void PyDbShape::setSize(double val) const
{
    PyThrowBadEs(impObj()->setSize(val));
}

std::string PyDbShape::name() const
{
#if defined(_BRXTARGET270)
    return wstr_to_utf8(impObj()->name());
#else
    AcString val;
    PyThrowBadEs(impObj()->name(val));
    return wstr_to_utf8(val);
#endif
}

void PyDbShape::setName(const std::string& val) const
{
    PyThrowBadEs(impObj()->setName(AsWStr(val)));
}

double PyDbShape::rotation() const
{
    return impObj()->rotation();
}

void PyDbShape::setRotation(double val) const
{
    PyThrowBadEs(impObj()->setRotation(val));
}

double PyDbShape::widthFactor() const
{
    return impObj()->widthFactor();
}

void PyDbShape::setWidthFactor(double val) const
{
    PyThrowBadEs(impObj()->setWidthFactor(val));
}

double PyDbShape::oblique() const
{
    return impObj()->oblique();
}

void PyDbShape::setOblique(double val) const
{
    PyThrowBadEs(impObj()->setOblique(val));
}

double PyDbShape::thickness() const
{
    return impObj()->thickness();
}

void PyDbShape::setThickness(double val) const
{
    PyThrowBadEs(impObj()->setThickness(val));
}

AcGeVector3d PyDbShape::normal() const
{
    return impObj()->normal();
}

void PyDbShape::setNormal(const AcGeVector3d& val) const
{
    PyThrowBadEs(impObj()->setNormal(val));
}

Adesk::Int16 PyDbShape::shapeNumber() const
{
    return impObj()->shapeNumber();
}

void PyDbShape::setShapeNumber(Adesk::Int16 idx) const
{
    PyThrowBadEs(impObj()->setShapeNumber(idx));
}

PyDbObjectId PyDbShape::styleId() const
{
    return impObj()->styleId();
}

void PyDbShape::setStyleId(const PyDbObjectId& id) const
{
    PyThrowBadEs(impObj()->setStyleId(id.m_id));
}

std::string PyDbShape::className()
{
    return "AcDbShape";
}

PyRxClass PyDbShape::desc()
{
    return PyRxClass(AcDbShape::desc(), false);
}

PyDbShape PyDbShape::cloneFrom(const PyRxObject& src)
{
    return PyDbObjectCloneFrom<PyDbShape, AcDbShape>(src);
}

PyDbShape PyDbShape::cast(const PyRxObject& src)
{
    return PyDbObjectCast<PyDbShape>(src);
}

AcDbShape* PyDbShape::impObj(const std::source_location& src /*= std::source_location::current()*/) const
{
    if (m_pyImp == nullptr) [[unlikely]] {
        throw PyNullObject(src);
    }
    return static_cast<AcDbShape*>(m_pyImp.get());
}

//-------------------------------------------------------------------------------------------------------------
//PyDbOverrulableEntity
void makePyDbOverrulableEntity()
{
    constexpr const std::string_view ctords = "Overloads:\n"
        "- None: Any\n"
        "- id: PyDb.ObjectId\n"
        "- id: PyDb.ObjectId, mode: PyDb.OpenMode\n"
        "- id: PyDb.ObjectId, mode: PyDb.OpenMode, erased: bool\n";

    PyDocString DS("OverrulableEntity");
    class_<PyDbOverrulableEntity, bases<PyDbEntity>>("OverrulableEntity")
        .def(init<>())
        .def(init<const PyDbObjectId&>())
        .def(init<const PyDbObjectId&, AcDb::OpenMode>())
        .def(init<const PyDbObjectId&, AcDb::OpenMode, bool>())
        .def("position", &PyDbOverrulableEntity::position, DS.ARGS())
        .def("setPosition", &PyDbOverrulableEntity::setPosition, DS.ARGS({ "newPosition: PyGe.Point3d" }))
        .def("direction", &PyDbOverrulableEntity::direction, DS.ARGS())
        .def("setDirection", &PyDbOverrulableEntity::setDirection, DS.ARGS({ "newDirection: PyGe.Vector3d" }))
        .def("normal", &PyDbOverrulableEntity::normal, DS.ARGS())
        .def("setNormal", &PyDbOverrulableEntity::setNormal, DS.ARGS({ "newNormal: PyGe.Vector3d" }))
        .def("guid", &PyDbOverrulableEntity::guid, DS.ARGS())
        .def("setGuid", &PyDbOverrulableEntity::setGuid, DS.ARGS({ "newGuid: str" }))
        .def("name", &PyDbOverrulableEntity::name, DS.ARGS())
        .def("setName", &PyDbOverrulableEntity::setName, DS.ARGS({ "newName: str" }))
        .def("description", &PyDbOverrulableEntity::description, DS.ARGS())
        .def("setdescription", &PyDbOverrulableEntity::setdescription, DS.ARGS({ "newDescription: str" }))
        .def("typing", &PyDbOverrulableEntity::typing, DS.ARGS())
        .def("setTyping", &PyDbOverrulableEntity::setTyping, DS.ARGS({ "newTyping: int" }))
        .def("mask", &PyDbOverrulableEntity::mask, DS.ARGS())
        .def("setMask", &PyDbOverrulableEntity::setMask, DS.ARGS({ "newMask: int" }))
        .def("index", &PyDbOverrulableEntity::index, DS.ARGS())
        .def("setIndex", &PyDbOverrulableEntity::setIndex, DS.ARGS({ " newIndex: int" }))
        .def("flags", &PyDbOverrulableEntity::flags, DS.ARGS())
        .def("setFlags", &PyDbOverrulableEntity::setFlags, DS.ARGS({ "newFlags: list[int]" }))
        .def("ints", &PyDbOverrulableEntity::ints, DS.ARGS())
        .def("setInts", &PyDbOverrulableEntity::setInts, DS.ARGS({ "newInts: list[int]" }))
        .def("doubles", &PyDbOverrulableEntity::doubles, DS.ARGS())
        .def("setDoubles", &PyDbOverrulableEntity::setDoubles, DS.ARGS({ "newDoubles: list[float]" }))
        .def("strings", &PyDbOverrulableEntity::strings, DS.ARGS())
        .def("setStrings", &PyDbOverrulableEntity::setStrings, DS.ARGS({ "newStrings: list[str]" }))
        .def("points", &PyDbOverrulableEntity::points, DS.ARGS())
        .def("setPoints", &PyDbOverrulableEntity::setPoints, DS.ARGS({ "newPoints: list[PyGe.Point3d]" }))
        .def("version", &PyDbOverrulableEntity::version, DS.ARGS())
        .def("className", &PyDbOverrulableEntity::className, DS.SARGS()).staticmethod("className")
        .def("desc", &PyDbOverrulableEntity::desc, DS.SARGS(15560)).staticmethod("desc")
        .def("cloneFrom", &PyDbOverrulableEntity::cloneFrom, DS.SARGS({ "otherObject: PyRx.RxObject" })).staticmethod("cloneFrom")
        .def("cast", &PyDbOverrulableEntity::cast, DS.SARGS({ "otherObject: PyRx.RxObject" })).staticmethod("cast")
        .def("registerOnDoubleClick", &PyDbOverrulableEntity::registerOnDoubleClick, DS.SARGS({ "func: Any" })).staticmethod("registerOnDoubleClick")
        .def("removeOnDoubleClick", &PyDbOverrulableEntity::removeOnDoubleClick, DS.SARGS({ "func: Any" })).staticmethod("removeOnDoubleClick")
        ;
}

class AcDbDoubleClickOverrulableEntity : public AcDbDoubleClickEdit
{
protected:
    AcDbDoubleClickOverrulableEntity()
    {
        PyRxOverrulableEntity::desc()->addX(AcDbDoubleClickEdit::desc(), this);
    }
public:
    virtual ~AcDbDoubleClickOverrulableEntity()
    {
        PyRxOverrulableEntity::desc()->delX(AcDbDoubleClickEdit::desc());
    }
    void finishEdit(void)
    {
    }
    void startEdit(AcDbEntity* pEnt, AcGePoint3d pt)
    {
        PyDbOverrulableEntity::OnDblClkFn(pEnt, pt);
    }
    static AcDbDoubleClickOverrulableEntity& instance()
    {
        static AcDbDoubleClickOverrulableEntity mthis;
        return mthis;
    }
};

PyDbOverrulableEntity::PyDbOverrulableEntity()
    : PyDbOverrulableEntity(new PyRxOverrulableEntity(), true)
{
}

PyDbOverrulableEntity::PyDbOverrulableEntity(PyRxOverrulableEntity* ptr, bool autoDelete)
    : PyDbEntity(ptr, autoDelete)
{
}

PyDbOverrulableEntity::PyDbOverrulableEntity(const PyDbObjectId& id)
    : PyDbOverrulableEntity(openAcDbObject<PyRxOverrulableEntity>(id), false)
{
}

PyDbOverrulableEntity::PyDbOverrulableEntity(const PyDbObjectId& id, AcDb::OpenMode mode)
    : PyDbOverrulableEntity(openAcDbObject<PyRxOverrulableEntity>(id, mode), false)
{
}

PyDbOverrulableEntity::PyDbOverrulableEntity(const PyDbObjectId& id, AcDb::OpenMode mode, bool erased)
    : PyDbOverrulableEntity(openAcDbObject<PyRxOverrulableEntity>(id, mode, erased), false)
{
}

AcGePoint3d PyDbOverrulableEntity::position() const
{
    return impObj()->position();
}

void PyDbOverrulableEntity::setPosition(const AcGePoint3d& val) const
{
    impObj()->setPosition(val);
}

AcGeVector3d PyDbOverrulableEntity::direction() const
{
    return impObj()->direction();
}

void PyDbOverrulableEntity::setDirection(const AcGeVector3d& val) const
{
    impObj()->setDirection(val);
}

AcGeVector3d PyDbOverrulableEntity::normal() const
{
    return impObj()->normal();
}

void PyDbOverrulableEntity::setNormal(const AcGeVector3d& val) const
{
    impObj()->setNormal(val);
}

std::string PyDbOverrulableEntity::guid() const
{
    return wstr_to_utf8(impObj()->guid());
}

void PyDbOverrulableEntity::setGuid(const std::string& val) const
{
    impObj()->setGuid(utf8_to_wstr(val).c_str());
}

std::string PyDbOverrulableEntity::name() const
{
    return wstr_to_utf8(impObj()->name());
}

void PyDbOverrulableEntity::setName(const std::string& val) const
{
    impObj()->setName(utf8_to_wstr(val).c_str());
}

std::string PyDbOverrulableEntity::description() const
{
    return wstr_to_utf8(impObj()->description());
}

void PyDbOverrulableEntity::setdescription(const std::string& val) const
{
    impObj()->setdescription(utf8_to_wstr(val).c_str());
}

Adesk::Int64 PyDbOverrulableEntity::typing() const
{
    return impObj()->typing();
}

void PyDbOverrulableEntity::setTyping(Adesk::Int64 val) const
{
    impObj()->setTyping(val);
}

Adesk::Int64 PyDbOverrulableEntity::mask() const
{
    return impObj()->mask();
}

void PyDbOverrulableEntity::setMask(Adesk::Int64 val) const
{
    impObj()->setMask(val);
}

Adesk::Int64 PyDbOverrulableEntity::index() const
{
    return impObj()->index();
}

void PyDbOverrulableEntity::setIndex(Adesk::Int64 val) const
{
    impObj()->setIndex(val);
}

boost::python::list PyDbOverrulableEntity::flags() const
{
    PyAutoLockGIL lock;
    boost::python::list pyPyList;
    for (auto item : impObj()->flags())
        pyPyList.append(item);
    return pyPyList;
}

void PyDbOverrulableEntity::setFlags(const boost::python::list& vals) const
{
    PyAutoLockGIL lock;
    impObj()->setFlags(std::vector<Adesk::Int32>(boost::python::stl_input_iterator<Adesk::Int32>(vals),
        boost::python::stl_input_iterator<Adesk::Int32>()));
}

boost::python::list PyDbOverrulableEntity::ints() const
{
    PyAutoLockGIL lock;
    boost::python::list pyPyList;
    for (auto item : impObj()->ints())
        pyPyList.append(item);
    return pyPyList;
}

void PyDbOverrulableEntity::setInts(const boost::python::list& vals) const
{
    PyAutoLockGIL lock;
    impObj()->setInts(std::vector<Adesk::Int32>(boost::python::stl_input_iterator<Adesk::Int32>(vals),
        boost::python::stl_input_iterator<Adesk::Int32>()));
}

boost::python::list PyDbOverrulableEntity::doubles() const
{
    PyAutoLockGIL lock;
    boost::python::list pyPyList;
    for (auto item : impObj()->doubles())
        pyPyList.append(item);
    return pyPyList;
}

void PyDbOverrulableEntity::setDoubles(boost::python::list& vals) const
{
    PyAutoLockGIL lock;
    impObj()->setDoubles(std::vector<double>(boost::python::stl_input_iterator<double>(vals),
        boost::python::stl_input_iterator<double>()));
}

boost::python::list PyDbOverrulableEntity::strings() const
{
    PyAutoLockGIL lock;
    boost::python::list pyPyList;
    for (auto& item : impObj()->strings())
        pyPyList.append(wstr_to_utf8(item));
    return pyPyList;
}

void PyDbOverrulableEntity::setStrings(boost::python::list& vals) const
{
    PyAutoLockGIL lock;
    std::vector<AcString> acstrings;
    for (const auto& item : std::vector<std::string>(boost::python::stl_input_iterator<std::string>(vals), boost::python::stl_input_iterator<std::string>()))
    {
        acstrings.push_back(utf8_to_wstr(item).c_str());
    }
    impObj()->setStrings(acstrings);
}

boost::python::list PyDbOverrulableEntity::points() const
{
    PyAutoLockGIL lock;
    boost::python::list pyPyList;
    for (auto& item : impObj()->points())
        pyPyList.append(item);
    return pyPyList;
}

void PyDbOverrulableEntity::setPoints(const boost::python::list& vals) const
{
    PyAutoLockGIL lock;
    impObj()->setPoints(std::vector<AcGePoint3d>(boost::python::stl_input_iterator<AcGePoint3d>(vals),
        boost::python::stl_input_iterator<AcGePoint3d>()));
}

Adesk::UInt32 PyDbOverrulableEntity::version() const
{
    return impObj()->version();
}

std::string PyDbOverrulableEntity::className()
{
    return "PyRxOverrulableEntity";
}

PyRxClass PyDbOverrulableEntity::desc()
{
    return PyRxClass(PyRxOverrulableEntity::desc(), false);
}

PyDbOverrulableEntity PyDbOverrulableEntity::cloneFrom(const PyRxObject& src)
{
    return PyDbObjectCloneFrom<PyDbOverrulableEntity, PyRxOverrulableEntity>(src);
}

PyDbOverrulableEntity PyDbOverrulableEntity::cast(const PyRxObject& src)
{
    return PyDbObjectCast<PyDbOverrulableEntity>(src);
}

void PyDbOverrulableEntity::registerOnDoubleClick(const boost::python::object& obj)
{
    PyAutoLockGIL lock;
    AcDbDoubleClickOverrulableEntity::instance();
    if (PyCallable_Check(obj.ptr()))
    {
        onDblClkFuncs[obj.ptr()] = obj;
        return;
    }
    acutPrintf(_T("parameter must be callable:"));
}

void PyDbOverrulableEntity::removeOnDoubleClick(const boost::python::object& obj)
{
    onDblClkFuncs.erase(obj.ptr());
}

PyRxOverrulableEntity* PyDbOverrulableEntity::impObj(const std::source_location& src /*= std::source_location::current()*/) const
{
    if (m_pyImp == nullptr) [[unlikely]] {
        throw PyNullObject(src);
    }
    return static_cast<PyRxOverrulableEntity*>(m_pyImp.get());
}

static bool executeOnDblClkFunc(const boost::python::object& func, const PyDbOverrulableEntity& ent, AcGePoint3d pt)
{
    try
    {
        PyErr_Clear();
        if (func.ptr() != nullptr)
        {
            boost::python::call<void>(func.ptr(), ent, pt);
            return true;
        }
    }
    catch (...)
    {
        acutPrintf(_T("\nException in %ls:"), __FUNCTIONW__);
    }
    return false;
}

void PyDbOverrulableEntity::OnDblClkFn(AcDbEntity* pEnt, AcGePoint3d pt)
{
    if (onDblClkFuncs.size() != 0)
    {
        PyAutoLockGIL lock;
        PyDbOverrulableEntity pyent(static_cast<PyRxOverrulableEntity*>(pEnt), false);
        for (const auto& func : onDblClkFuncs)
        {
            if (!executeOnDblClkFunc(func.second, pyent, pt))
            {
                onDblClkFuncs.erase(func.first);
                return;
            }
        }
    }
}
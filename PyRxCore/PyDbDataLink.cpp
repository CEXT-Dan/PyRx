#include "stdafx.h"
#include "PyDbDataLink.h"
#include "PyDbObjectId.h"
#include "PyDbEval.h"
#include "DbDataLink.h"
#include <datetime.h> // Python C API header

using namespace boost::python;

void makePyDbDataLinkWrapper()
{
    constexpr const std::string_view ctords = "Overloads:\n"
        "- None: Any\n"
        "- id: PyDb.ObjectId\n"
        "- id: PyDb.ObjectId, mode: PyDb.OpenMode\n"
        "- id: PyDb.ObjectId, mode: PyDb.OpenMode, erased: bool\n";

    PyDocString DS("DataLink");
    class_<PyDbDataLink, bases<PyDbObject>>("DataLink")
        .def(init<>())
        .def(init<const PyDbObjectId&>())
        .def(init<const PyDbObjectId&, AcDb::OpenMode>())
        .def(init<const PyDbObjectId&, AcDb::OpenMode, bool>(DS.CTOR(ctords)))
        .def("name", &PyDbDataLink::name, DS.ARGS())
        .def("setName", &PyDbDataLink::setName, DS.ARGS({ "val : str" }))
        .def("description", &PyDbDataLink::description, DS.ARGS())
        .def("setDescription", &PyDbDataLink::setDescription, DS.ARGS({ "val : str" }))
        .def("getToolTip", &PyDbDataLink::getToolTip, DS.ARGS())
        .def("setToolTip", &PyDbDataLink::setToolTip, DS.ARGS({ "val : str" }))
        .def("dataAdapterId", &PyDbDataLink::dataAdapterId, DS.ARGS())
        .def("setDataAdapterId", &PyDbDataLink::setDataAdapterId, DS.ARGS({ "val : str" }))
        .def("connectionString", &PyDbDataLink::connectionString, DS.ARGS())
        .def("setConnectionString", &PyDbDataLink::setConnectionString, DS.ARGS({ "val : str" }))
        .def("option", &PyDbDataLink::option, DS.ARGS())
        .def("setOption", &PyDbDataLink::setOption, DS.ARGS({ "val : PyDb.DataLinkOption" }))
        .def("updateOption", &PyDbDataLink::updateOption, DS.ARGS())
        .def("setUpdateOption", &PyDbDataLink::setUpdateOption, DS.ARGS({ "val : int" }))
        .def("update", &PyDbDataLink::update, DS.ARGS({ "dir : PyDb.UpdateDirection","option : PyDb.UpdateOption" }))
        .def("getUpdateStatus", &PyDbDataLink::getUpdateStatus, DS.ARGS())
        .def("setUpdateStatus", &PyDbDataLink::setUpdateStatus, DS.ARGS({ "errMessage : str" }))
        .def("isValid", &PyDbDataLink::isValid, DS.ARGS())
        .def("getTargets", &PyDbDataLink::getTargets, DS.ARGS())
        .def("getSourceFiles", &PyDbDataLink::getSourceFiles, DS.ARGS({ "context : PyDb.DataLinkGetSourceContext" }))
        .def("repathSourceFiles", &PyDbDataLink::repathSourceFiles, DS.ARGS({ "basePath : str","option : PyDb.PathOption" }))
        .def("getCustomData", &PyDbDataLink::getCustomData, DS.ARGS({ "key : str" }))
        .def("setCustomData", &PyDbDataLink::setCustomData, DS.ARGS({ "key : str","value : PyDb.AcValue" }))
        .def("desc", &PyDbDataLink::desc, DS.SARGS()).staticmethod("desc")
        .def("className", &PyDbDataLink::className, DS.SARGS()).staticmethod("className")
        .def("cloneFrom", &PyDbDataLink::cloneFrom, DS.SARGS({ "otherObject: PyRx.RxObject" })).staticmethod("cloneFrom")
        .def("cast", &PyDbDataLink::cast, DS.SARGS({ "otherObject: PyRx.RxObject" })).staticmethod("cast")
        ;
}

PyDbDataLink::PyDbDataLink()
    : PyDbDataLink(new AcDbDataLink(), true)
{
}

PyDbDataLink::PyDbDataLink(const PyDbObjectId& id)
    : PyDbDataLink(openAcDbObject<AcDbDataLink>(id), false)
{
}

PyDbDataLink::PyDbDataLink(const PyDbObjectId& id, AcDb::OpenMode mode)
    : PyDbDataLink(openAcDbObject<AcDbDataLink>(id, mode), false)
{
}

PyDbDataLink::PyDbDataLink(const PyDbObjectId& id, AcDb::OpenMode mode, bool erased)
    : PyDbDataLink(openAcDbObject<AcDbDataLink>(id, mode, erased), false)
{
}

PyDbDataLink::PyDbDataLink(AcDbDataLink* ptr, bool autoDelete)
    : PyDbObject(ptr, autoDelete)
{
}

std::string PyDbDataLink::name() const
{
    return wstr_to_utf8(impObj()->name());
}

void PyDbDataLink::setName(const std::string& name) const
{
    PyThrowBadEs(impObj()->setName(AsWStr(name)));
}

std::string PyDbDataLink::description() const
{
    return wstr_to_utf8(impObj()->description());
}

void PyDbDataLink::setDescription(const std::string& description) const
{
    PyThrowBadEs(impObj()->setDescription(AsWStr(description)));
}

std::string PyDbDataLink::getToolTip() const
{
    return wstr_to_utf8(impObj()->getToolTip());
}

void PyDbDataLink::setToolTip(const std::string& toolTip) const
{
    PyThrowBadEs(impObj()->setToolTip(AsWStr(toolTip)));
}

std::string PyDbDataLink::dataAdapterId() const
{
    return wstr_to_utf8(impObj()->dataAdapterId());
}

void PyDbDataLink::setDataAdapterId(const std::string& adapterId) const
{
    PyThrowBadEs(impObj()->setDataAdapterId(AsWStr(adapterId)));
}

std::string PyDbDataLink::connectionString() const
{
    return wstr_to_utf8(impObj()->connectionString());
}

void PyDbDataLink::setConnectionString(const std::string& connectionString) const
{
    PyThrowBadEs(impObj()->setConnectionString(AsWStr(connectionString)));
}

AcDb::DataLinkOption PyDbDataLink::option() const
{
    return impObj()->option();
}

void PyDbDataLink::setOption(AcDb::DataLinkOption option) const
{
    PyThrowBadEs(impObj()->setOption(option));
}

int PyDbDataLink::updateOption() const
{
    return impObj()->updateOption();
}

void PyDbDataLink::setUpdateOption(int option) const
{
    PyThrowBadEs(impObj()->setUpdateOption(option));
}

void PyDbDataLink::update(AcDb::UpdateDirection dir, AcDb::UpdateOption option) const
{
    PyThrowBadEs(impObj()->update(dir, option));
}

boost::python::tuple PyDbDataLink::getUpdateStatus() const
{
    PyAutoLockGIL lock;

    if (!PyDateTimeAPI) {
        PyDateTime_IMPORT;
    }

    AcDb::UpdateDirection dir = AcDb::kUpdateDirSourceToData;
    std::tm time{};
    AcString errMsg;
    PyThrowBadEs(impObj()->getUpdateStatus(&dir, &time, &errMsg));

    PyObject* pyDt = PyDateTime_FromDateAndTime(
        time.tm_year + 1900,
        time.tm_mon + 1,
        time.tm_mday,
        time.tm_hour,
        time.tm_min,
        time.tm_sec,
        0
    );
    boost::python::object dtObj;
    if (pyDt) 
    {
        dtObj = boost::python::object{ boost::python::handle<>(pyDt) };
    }
    else 
    {
        PyErr_Clear();
    }
    return boost::python::make_tuple(dir,dtObj,wstr_to_utf8(errMsg));
}

void PyDbDataLink::setUpdateStatus(const std::string& errMessage) const
{
    PyThrowBadEs(impObj()->setUpdateStatus(utf8_to_wstr(errMessage).c_str()));
}

bool PyDbDataLink::isValid() const
{
    return impObj()->isValid();
}

boost::python::list PyDbDataLink::getTargets() const
{
    PyAutoLockGIL lock;
    AcDbObjectIdArray ids;
    impObj()->getTargets(ids);
    return ObjectIdArrayToPyList(ids);
}

boost::python::list PyDbDataLink::getSourceFiles(AcDb::DataLinkGetSourceContext context) const
{
    PyAutoLockGIL lock;
    AcStringArray files;
    PyThrowBadEs(impObj()->getSourceFiles(context, files));
    boost::python::list pyList;
    for (auto& f : files)
        pyList.append(wstr_to_utf8(f));
    return pyList;
}

void PyDbDataLink::repathSourceFiles(const std::string& basePath, AcDb::PathOption option) const
{
    PyThrowBadEs(impObj()->repathSourceFiles(utf8_to_wstr(basePath).c_str(), option));
}

PyDbAcValue PyDbDataLink::getCustomData(const std::string& key) const
{
    AcValue data;
    PyThrowBadEs(impObj()->getCustomData(utf8_to_wstr(key).c_str(), &data));
    return PyDbAcValue(data);
}

void PyDbDataLink::setCustomData(const std::string& key, const PyDbAcValue& value) const
{
    PyThrowBadEs(impObj()->setCustomData(utf8_to_wstr(key).c_str(), value.impObj()));
}

PyRxClass PyDbDataLink::desc()
{
    return PyRxClass(AcDbDataLink::desc(), false);
}

std::string PyDbDataLink::className()
{
    return "AcDbDataLink";
}

PyDbDataLink PyDbDataLink::cloneFrom(const PyRxObject& src)
{
    return PyDbObjectCloneFrom<PyDbDataLink, AcDbDataLink>(src);
}

PyDbDataLink PyDbDataLink::cast(const PyRxObject& src)
{
    return PyDbObjectCast<PyDbDataLink>(src);
}

AcDbDataLink* PyDbDataLink::impObj(const std::source_location& src /*= std::source_location::current()*/) const
{
    if (m_pyImp == nullptr) [[unlikely]] {
        throw PyNullObject(src);
    }
    return static_cast<AcDbDataLink*>(m_pyImp.get());
}

void makePyDbDataLinkManagerWrapper()
{
    PyDocString DS("DataLinkManager");
    class_<PyDbDataLinkManager, bases<PyRxObject>>("DataLinkManager")
        .def(init<>(DS.ARGS()))
        .def("createDataLink", &PyDbDataLinkManager::createDataLink, DS.ARGS({ "adapterId: str","name: str","description: str","connectionString: str" }))
        .def("getDataLinkId", &PyDbDataLinkManager::getDataLinkId, DS.ARGS({ "name: str" }))
        .def("getDataLink", &PyDbDataLinkManager::getDataLink, DS.ARGS({ "name: str","mode: PyDb.OpenMode" }))
        .def("dataLinkCount", &PyDbDataLinkManager::dataLinkCount, DS.ARGS())
        .def("getDataLinks", &PyDbDataLinkManager::getDataLinks, DS.ARGS())
        .def("addDataLink", &PyDbDataLinkManager::addDataLink, DS.ARGS({ "dataLink: PyDb.DataLink" }))
        .def("hasDatalink", &PyDbDataLinkManager::hasDatalink, DS.ARGS({ "name: str" }))
        .def("removeDataLink", &PyDbDataLinkManager::removeDataLink)
        .def("removeDataLink", &PyDbDataLinkManager::removeDataLinkById, DS.ARGS({ "val: str|PyDb.ObjectId" }))
        .def("update", &PyDbDataLinkManager::update, DS.ARGS({ "dataIds: list[PyDb.ObjectId]","dir: PyDb.UpdateDirection","option: PyDb.UpdateOption" }))
        .def("updateAll", &PyDbDataLinkManager::updateAll, DS.ARGS({ "dir: PyDb.UpdateDirection","option: PyDb.UpdateOption" }))
        .def("desc", &PyDbDataLinkManager::desc, DS.SARGS()).staticmethod("desc")
        .def("className", &PyDbDataLinkManager::className, DS.SARGS()).staticmethod("className")
        ;
}

PyDbDataLinkManager::PyDbDataLinkManager()
    : PyRxObject(acdbCurDwg()->getDataLinkManager(), false, false)
{
}

PyDbDataLinkManager::PyDbDataLinkManager(AcDbDataLinkManager* ptr)
    : PyRxObject(ptr, false, false)
{
}

PyDbObjectId PyDbDataLinkManager::createDataLink(const std::string& adapterId, const std::string& name,
    const std::string& description, const std::string& connectionString) const
{
    AcDbObjectId id;
    PyThrowBadEs(impObj()->createDataLink(utf8_to_wstr(adapterId).c_str(), utf8_to_wstr(name).c_str(),
        utf8_to_wstr(description).c_str(), utf8_to_wstr(connectionString).c_str(), id));
    return PyDbObjectId(id);
}

bool PyDbDataLinkManager::hasDatalink(const std::string& name) const
{
    AcDbObjectId id;
    auto res = impObj()->getDataLink(utf8_to_wstr(name).c_str(), id);
    if (res == eOk && !id.isNull())
        return true;
    return false;
}

PyDbObjectId PyDbDataLinkManager::getDataLinkId(const std::string& name) const
{
    AcDbObjectId id;
    PyThrowBadEs(impObj()->getDataLink(utf8_to_wstr(name).c_str(), id));
    return PyDbObjectId(id);
}

PyDbDataLink PyDbDataLinkManager::getDataLink(const std::string& name, AcDb::OpenMode mode) const
{
    AcDbDataLink* link = nullptr;
    PyThrowBadEs(impObj()->getDataLink(AsWStr(name), link, mode));
    return PyDbDataLink(link, true);
}

int PyDbDataLinkManager::dataLinkCount() const
{
    return impObj()->dataLinkCount();
}

boost::python::list PyDbDataLinkManager::getDataLinks() const
{
    PyAutoLockGIL lock;
    AcDbObjectIdArray ids;
    impObj()->getDataLink(ids);
    return ObjectIdArrayToPyList(ids);
}

PyDbObjectId PyDbDataLinkManager::addDataLink(const PyDbDataLink& dataLink) const
{
    AcDbObjectId id;
    PyThrowBadEs(impObj()->addDataLink(dataLink.impObj(), id));
    return PyDbObjectId(id);
}

PyDbObjectId PyDbDataLinkManager::removeDataLink(const std::string& name) const
{
    AcDbObjectId id;
    PyThrowBadEs(impObj()->removeDataLink(utf8_to_wstr(name).c_str(), id));
    return PyDbObjectId(id);
}

void PyDbDataLinkManager::removeDataLinkById(const PyDbObjectId& id) const
{
    PyThrowBadEs(impObj()->removeDataLink(id.m_id));
}

void PyDbDataLinkManager::update(const boost::python::object& dataIds, AcDb::UpdateDirection dir, AcDb::UpdateOption option) const
{
    PyThrowBadEs(impObj()->update(PyListToObjectIdArray(dataIds), dir, option));
}

void PyDbDataLinkManager::updateAll(AcDb::UpdateDirection dir, AcDb::UpdateOption option) const
{
    PyThrowBadEs(impObj()->update(dir, option));
}

PyRxClass PyDbDataLinkManager::desc()
{
    return PyRxClass(AcDbDataLinkManager::desc(), false);
}

std::string PyDbDataLinkManager::className()
{
    return "AcDbDataLinkManager";
}

AcDbDataLinkManager* PyDbDataLinkManager::impObj(const std::source_location& src /*= std::source_location::current()*/) const
{
    if (m_pyImp == nullptr) [[unlikely]] {
        throw PyNullObject(src);
    }
    return static_cast<AcDbDataLinkManager*>(m_pyImp.get());
}

#pragma once
#include "PyDbObject.h"
#include "PyRxObject.h"

#pragma pack (push, 8)
class AcDbDataLink;
class AcDbDataLinkManager;

//----------------------------------------------------------------------------------------
//PyDbDataLink
void makePyDbDataLinkWrapper();
class PyDbDataLink : public PyDbObject
{
public:
    PyDbDataLink();
    PyDbDataLink(AcDbDataLink* ptr, bool autoDelete);
    PyDbDataLink(const PyDbObjectId& id);
    PyDbDataLink(const PyDbObjectId& id, AcDb::OpenMode mode);
    PyDbDataLink(const PyDbObjectId& id, AcDb::OpenMode mode, bool erased);
    virtual ~PyDbDataLink() override = default;

    std::string         name() const;
    void                setName(const std::string& name) const;
    std::string         description() const;
    void                setDescription(const std::string& description) const;
    std::string         getToolTip() const;
    void                setToolTip(const std::string& toolTip) const;
    std::string         dataAdapterId() const;
    void                setDataAdapterId(const std::string& adapterId) const;
    std::string         connectionString() const;
    void                setConnectionString(const std::string& connectionString) const;
    AcDb::DataLinkOption option() const;
    void                setOption(AcDb::DataLinkOption option) const;
    int                 updateOption() const;
    void                setUpdateOption(int option) const;
    void                update(AcDb::UpdateDirection dir, AcDb::UpdateOption option) const;
    boost::python::tuple getUpdateStatus() const;
    void                setUpdateStatus(const std::string& errMessage) const;
    bool                isValid() const;
    boost::python::list getTargets() const;
    boost::python::list getSourceFiles(AcDb::DataLinkGetSourceContext context) const;
    void                repathSourceFiles(const std::string& basePath, AcDb::PathOption option) const;
    PyDbAcValue         getCustomData(const std::string& key) const;
    void                setCustomData(const std::string& key, const PyDbAcValue& value) const;

public:
    static PyRxClass    desc();
    static std::string  className();
    static PyDbDataLink cloneFrom(const PyRxObject& src);
    static PyDbDataLink cast(const PyRxObject& src);

public:
    AcDbDataLink* impObj(const std::source_location& src = std::source_location::current()) const;
};

//----------------------------------------------------------------------------------------
//PyDbDataLinkManager
void makePyDbDataLinkManagerWrapper();
class PyDbDataLinkManager : public PyRxObject
{
public:
    PyDbDataLinkManager();
    PyDbDataLinkManager(AcDbDataLinkManager* ptr);
    virtual ~PyDbDataLinkManager() override = default;

    PyDbObjectId        createDataLink(const std::string& adapterId, const std::string& name,
                                       const std::string& description, const std::string& connectionString) const;
    PyDbObjectId        getDataLinkId(const std::string& name) const;
    PyDbDataLink        getDataLink(const std::string& name, AcDb::OpenMode mode) const;
    int                 dataLinkCount() const;
    boost::python::list getDataLinks() const;
    void                addDataLink(const PyDbDataLink& dataLink) const;
    PyDbObjectId        addDataLinkWithId(const PyDbDataLink& dataLink) const;
    PyDbObjectId        removeDataLink(const std::string& name) const;
    void                removeDataLinkById(const PyDbObjectId& id) const;
    void                update(const boost::python::object& dataIds, AcDb::UpdateDirection dir, AcDb::UpdateOption option) const;
    void                updateAll(AcDb::UpdateDirection dir, AcDb::UpdateOption option) const;

public:
    static PyRxClass    desc();
    static std::string  className();

public:
    AcDbDataLinkManager* impObj(const std::source_location& src = std::source_location::current()) const;
};

#pragma pack (pop)

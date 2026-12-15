import os
import traceback
from pyrx import Ap, Db, Ed, Ge

print("added command MAKEDATALINK")
print("added command CHECKDATALINK")


updateflags = Db.UpdateOption(
    Db.UpdateOption.kUpdateOptionUpdateRowHeight
    | Db.UpdateOption.kUpdateOptionUpdateColumnWidth
    | Db.UpdateOption.kUpdateOptionOverwriteContentModifiedAfterUpdate
    | Db.UpdateOption.kUpdateOptionOverwriteFormatModifiedAfterUpdate
)


# Open the DataLink and pull the initial data from the Excel file
def updateDataLink(dl_id: Db.ObjectId):
    dl = Db.DataLink(dl_id, Db.OpenMode.kForWrite)
    dl.setOption(Db.DataLinkOption.kDataLinkOptionPersistCache)
    dl.setUpdateOption(Db.UpdateOption.kUpdateOptionAllowSourceUpdate)
    dl.update(Db.UpdateDirection.kUpdateDirSourceToData, updateflags)
    #dl.setCustomData("key", Db.AcValue("oof"))  # custom key


@Ap.Command()
def MAKEDATALINK():
    try:
        db = Db.curDb()
        mgr = db.getDataLinkManager()

        link_name = "NewCPU"
        desc = "CPU data from Excel"

        # Append "!Sheet1" (replace with your actual sheet name if different)
        # example conn_str = r"C:\Users\Dan\Desktop\newcpu.xlsx!Sheet1"
        _script_dir = os.path.dirname(os.path.abspath(__file__))
        _xlsx_path = os.path.join(_script_dir, "..", "dwg", "newcpu.xlsx")
        conn_str = os.path.normpath(_xlsx_path) + "!Sheet1"

        if mgr.hasDatalink(link_name):
            print("warning {} exists".format(link_name))
            mgr.removeDataLink(link_name)

        # Create the DataLink (returns the new Db.ObjectId)
        dl_id = mgr.createDataLink("AcExcel", link_name, desc, conn_str)
        updateDataLink(dl_id)

        table = Db.Table()
        table.setDatabaseDefaults(db)
        table.setTableStyle(db.tablestyle())
        table.setPosition(Ge.Point3d(0, 0, 0))
        db.addToCurrentspace(table)

        table.setDataLink(0, 0, dl_id, True)
        table.updateDataLink(Db.UpdateDirection.kUpdateDirSourceToData, updateflags)  # redundant?
        table.generateLayout()

        print(
            f"\nDataLink '{link_name}' created ({table.numRows()}x{table.numColumns()}): {dl_id}"
        )

    except Exception:
        traceback.print_exc()


@Ap.Command()
def CHECKDATALINK():
    try:
        db = Db.curDb()
        mgr = db.getDataLinkManager()
        mgr.updateAll(Db.UpdateDirection.kUpdateDirSourceToData, updateflags)
        print(mgr.dataLinkCount())
        print(mgr.hasDatalink("NewCPU"))
        for linkId in mgr.getDataLinks():
            dl = Db.DataLink(linkId)
            # print(dl.getUpdateStatus()) #throws in BricsCAD
            print(dl.name())
            print(dl.dataAdapterId())
            print(dl.connectionString())
            print(dl.description())
            #print(dl.getCustomData("key"))
            print(
                dl.getSourceFiles(Db.DataLinkGetSourceContext.kDataLinkGetSourceContextFileWatcher)
            )
            for targetId in dl.getTargets():
                print(Db.DbObject(targetId).isA().name())
    except Exception:
        traceback.print_exc()

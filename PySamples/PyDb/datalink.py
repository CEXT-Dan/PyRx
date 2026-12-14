import traceback
from pyrx import Ap, Db, Ed, Ge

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


@Ap.Command()
def doit():
    try:
        db = Db.curDb()
        mgr = db.getDataLinkManager()

        link_name = "NewCPU"
        desc = "CPU data from Excel"

        # Append "!Sheet1" (replace with your actual sheet name if different)
        conn_str = r"C:\Users\Dan\Desktop\newcpu.xlsx!Sheet1"

        # Remove existing link with the same name to avoid eAlreadyInDb / duplicate errors
        if mgr.hasDatalink(link_name):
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
        table.updateDataLink(Db.UpdateDirection.kUpdateDirSourceToData, updateflags) #redundant? 
        table.generateLayout()

        print(
            f"\nDataLink '{link_name}' created ({table.numRows()}x{table.numColumns()}): {dl_id}"
        )

    except Exception:
        traceback.print_exc()

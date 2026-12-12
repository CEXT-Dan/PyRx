import math
import os
import subprocess
from configparser import ConfigParser
from enum import Flag, auto
from pathlib import Path
from typing import NamedTuple

import wx
from wx import xrc

from pyrx import Ap, Db, Ed, Ge, Gs

WM_KEYDOWN = 0x0100
VK_LEFT = 0x25
VK_RIGHT = 0x27
ROTATE_STEP = math.pi / 4.0  # 45 degrees in radians


print("added command wxblockman")


def OnPyUnloadApp():
    # close any cached database here
    panel.ClearDatabase()


class OnScreenFlags(Flag):
    NONE = 0
    ROTATE = auto()  # 1
    SCALE = auto()  # 2


def set_bit(flags: OnScreenFlags, bit: OnScreenFlags, value: bool) -> OnScreenFlags:
    if value:
        return flags | bit
    else:
        return flags & ~bit


class BlockInfo(NamedTuple):
    id: int
    name: str
    image: wx.Image


# helpers
def getBlockInfos(db: Db.Database):
    ids = []
    infos: list[BlockInfo] = []
    theme = Ed.Core.getVar("COLORTHEME")
    rgb = [25, 25, 25]
    if theme == 1:
        rgb = [230, 230, 230]
    for name, id in db.blockTable():
        rec = Db.BlockTableRecord(id)
        if rec.isLayout() or rec.isAnonymous():
            continue
        if rec.isFromExternalReference() or rec.isFromOverlayReference():
            continue
        infos.append(BlockInfo(id, name, None))
        ids.append(id)
    for idx, image in enumerate(Gs.Core.getBlockImages(ids, 64, 64, 1.0, rgb)):
        infos[idx] = infos[idx]._replace(image=image)
    return sorted(infos, key=lambda info: info.name)


def insertDwg(db: Db.Database, scale: float, rotation: float, flags):
    if not db:
        raise Db.ErrorStatusException(Db.ErrorStatus.eNoDatabase)
    srcBlockId = db.currentSpaceId()
    blockName = db.getFilename()
    point = Ge.Point3d()
    flag, point, scale, rotation = xform_block_jig(srcBlockId, point, scale, rotation, flags)
    if flag:
        if insertBlockViaActiveX(blockName, point, scale, rotation):
            return Db.ErrorStatus.eOk
        raise Db.ErrorStatusException(Db.ErrorStatus.eInvalidInput)
    return Db.ErrorStatus.eInvalidInput


def xform_block_jig(block_id, point, scale, rotation, flags):
    __annotations__lock = Ap.AutoDocLock()
    jig = BlockJig(block_id, scale, rotation)
    if jig.doit() != Ed.PromptStatus.eOk:
        return False, point, scale, rotation
    point = jig.getPoint()
    rotation = jig.getRotation()
    if flags & OnScreenFlags.SCALE:
        sjig = BlockJigScale(block_id, point, rotation)
        if sjig.doit() != Ed.PromptStatus.eOk:
            return False, point, scale, rotation
        scale = sjig.getScale()
    if flags & OnScreenFlags.ROTATE:
        rjig = BlockJigRotate(block_id, point, rotation, scale)
        if rjig.doit() != Ed.PromptStatus.eOk:
            return False, point, scale, rotation
        rotation = rjig.getRotation()
    return True, point, scale, rotation



def insertBlockTableRecord(sourceDb: Db.Database, blockName, scale, rotation, flags):
    __annotations__lock = Ap.AutoDocLock()
    point = Ge.Point3d()
    # Check if the block is already inserted
    pDestDb = Db.workingDb()
    if not pDestDb:
        raise Db.ErrorStatusException(Db.ErrorStatus.eNoDatabase)

    pDestBlockTable = Db.BlockTable(pDestDb.blockTableId())
    bBlockExists = pDestBlockTable.has(blockName)

    if bBlockExists:
        srcBlockId = pDestBlockTable.getAt(blockName)
        pDestBlockTable.close()
        flag, point, scale, rotation = xform_block_jig(srcBlockId, point, scale, rotation, flags)
        if flag:
            if insertBlockViaActiveX(blockName, point, scale, rotation):
                return Db.ErrorStatus.eOk
            raise RuntimeError("insertBlockViaActiveX Failed")
    else:
        pDestBlockTable.close()

    # Else clone it
    if not sourceDb:
        print("\nDrawing was closed: ")
        return Db.ErrorStatus.eNoDatabase

    pSrcBlockTable = Db.BlockTable(sourceDb.blockTableId())
    if not pSrcBlockTable.has(blockName):
        pSrcBlockTable.close()
        return Db.ErrorStatus.eInvalidInput

    srcBlockId = pSrcBlockTable.getAt(blockName)
    pSrcBlockTable.close()
    pTmpDb = sourceDb.wblock(srcBlockId)

    blkId = Db.ObjectId()
    pDestDb.insert(blkId, blockName, pTmpDb, True)
    flag, point, scale, rotation = xform_block_jig(srcBlockId, point, scale, rotation, flags)
    pTmpDb = None
    if flag:
        if not insertBlockViaActiveX(blockName, point, scale, rotation):
            raise RuntimeError("insertBlockViaActiveX Failed")
    return Db.ErrorStatus.eOk


# use Ax to do the actual insert as it handles attributes, dynamic
def insertBlockViaActiveX(blkname: str, point: Ge.Point3d, scale: float, rot: float) -> bool:
    axApp = Ap.Application.acadApplication()
    axDoc = axApp.activeDocument()
    db = Db.workingDb()
    if db.tilemode():
        space = axDoc.modelSpace()
    else:
        space = axDoc.paperSpace()
    ref = space.insertBlock(point, blkname, Ge.Scale3d(scale), rot)
    return ref is not None


class PalettePanel(wx.Panel):
    def __init__(self):
        super().__init__()
        self.Bind(wx.EVT_SHOW, self.OnShow)
        self.imageDict = {}
        self.dwgimageDict = {}
        self.db = None

    def ClearDatabase(self):
        self.db = None

    def init_members(self):
        # init from xrc
        __annotations__res = Ap.ResourceOverride()
        self.previewctrl = xrc.XRCCTRL(self, "ID_STATIC_PREVIEW")
        self.choicectrl: wx.Choice = xrc.XRCCTRL(self, "ID_CHOICE")
        self.add_buttonctrl: wx.Button = xrc.XRCCTRL(self, "ID_ADD_BUTTON")
        self.rot_textctrl = xrc.XRCCTRL(self, "ID_ROTATION_TEXTCTRL")
        self.scale_txtctrl = xrc.XRCCTRL(self, "ID_SCALE_TEXTCTRL")
        self.dirctrl: wx.GenericDirCtrl = xrc.XRCCTRL(self, "ID_DIRCTRL")
        self.listctrl: wx.ListCtrl = xrc.XRCCTRL(self, "ID_LISTCTRL")
        self.rosCheckBoxCtrl = xrc.XRCCTRL(self, "ID_CHECKBOX_ROS")
        self.sosCheckBoxCtrl = xrc.XRCCTRL(self, "ID_CHECKBOX_SOS")

        # theme
        theme = Ed.Core.getVar("COLORTHEME")
        if theme != 1:
            bkl = wx.Colour(45, 45, 45)
            self.rot_textctrl.SetBackgroundColour(bkl)
            self.scale_txtctrl.SetBackgroundColour(bkl)

    def bind_events(self):
        __annotations__res = Ap.ResourceOverride()
        self.Bind(wx.EVT_SIZE, self.OnSize)
        # ctrl events
        self.dirctrl.Bind(wx.EVT_DIRCTRL_SELECTIONCHANGED, self.OnDirCtrlSelectionChanged)
        if self.dirctrl:
            internal_tree = self.dirctrl.GetTreeCtrl()
            if internal_tree:
                internal_tree.Bind(wx.EVT_TREE_ITEM_RIGHT_CLICK, self.OnDirCtrlRightClick)
        self.listctrl.Bind(wx.EVT_LIST_BEGIN_DRAG, self.OnDragInit)
        self.listctrl.Bind(wx.EVT_LEFT_DCLICK, self.OnListCtrlLeftDClick)
        self.previewctrl.Bind(wx.EVT_LEFT_DCLICK, self.OnPreviewLeftDClick)
        self.add_buttonctrl.Bind(wx.EVT_BUTTON, self.OnAddButtonClick)
        self.choicectrl.Bind(wx.EVT_CHOICE, self.OnChoiceSelected)
        self.choicectrl.Bind(wx.EVT_RIGHT_DOWN, self.OnChoiceRightClick)

    def OnShow(self, event):
        # import the .XRC file and init the controls
        __annotations__res = Ap.ResourceOverride()
        wx.ToolTip.Enable(True)
        xrcpath = Path(__file__).with_name("BlockMan.xrc")
        self.res = xrc.XmlResource(str(xrcpath))
        self.childpanel = self.res.LoadPanel(self, "wxID_BLOCKMAN")
        if not self.childpanel:
            raise Exception(f"Failed to load XRC file: {xrcpath}")

        # create a sizer and add the child
        sizer = wx.BoxSizer(wx.VERTICAL)
        sizer.Add(self.childpanel, 1, wx.ALL | wx.EXPAND)
        self.SetSizerAndFit(sizer)
        self.Layout()
        self.init_members()
        self.bind_events()
        self.LoadChoiceSetting()

    def OnAddButtonClick(self, event):
        __annotations__res = Ap.ResourceOverride()
        default_path = self.dirctrl.GetPath()
        style = wx.DD_DEFAULT_STYLE | wx.DD_DIR_MUST_EXIST
        with wx.DirDialog(
            self, "Choose a Folder", defaultPath=default_path, style=style
        ) as dirDlg:
            if dirDlg.ShowModal() == wx.ID_OK:
                result = dirDlg.GetPath()
                existingIndex = self.choicectrl.FindString(result)
                if existingIndex == wx.NOT_FOUND:
                    newIndex = self.choicectrl.Append(result)
                    self.choicectrl.SetSelection(newIndex)
                else:
                    self.choicectrl.SetSelection(existingIndex)
                self.NavigateToFolder(result)
                self.SaveChoiceSetting()

    def OnChoiceSelected(self, event):
        selected_path = event.GetString()
        self.NavigateToFolder(selected_path)

    def OnChoiceRightClick(self, event: wx.MouseEvent):
        _res = Ap.ResourceOverride()

        if not self.choicectrl or self.choicectrl.IsEmpty():
            return

        id_remove_current = wx.NewIdRef()
        id_clear_favorites = wx.NewIdRef()

        sel = self.choicectrl.GetSelection()

        menu = wx.Menu()
        if sel != wx.NOT_FOUND:
            menu.Append(id_remove_current, "Remove current favorite")
            menu.AppendSeparator()
        menu.Append(id_clear_favorites, "Clear all favorites")

        # Prevent wxMenuEvent from bubbling up to a null top-level parent in BricsCAD
        def swallow_menu_event(e: wx.MenuEvent):
            pass  # Do not call e.Skip()

        menu.Bind(wx.EVT_MENU_OPEN, swallow_menu_event)
        menu.Bind(wx.EVT_MENU_CLOSE, swallow_menu_event)
        menu.Bind(wx.EVT_MENU_HIGHLIGHT, swallow_menu_event)

        def on_menu_select(cmd_event: wx.CommandEvent):
            cmd_id = cmd_event.GetId()

            if cmd_id == id_remove_current:
                if sel != wx.NOT_FOUND and sel < self.choicectrl.GetCount():
                    self.choicectrl.Delete(sel)

                    if self.choicectrl.IsEmpty():
                        self.SaveChoiceSetting()
                    else:
                        # Select the item that took its place, or the last item if we deleted the end
                        next_sel = min(sel, self.choicectrl.GetCount() - 1)
                        self.choicectrl.SetSelection(next_sel)
                        self.NavigateToFolder(self.choicectrl.GetString(next_sel))
                        self.SaveChoiceSetting()

            elif cmd_id == id_clear_favorites:
                response = wx.MessageBox(
                    "Are you sure you want to clear all favorite folders?",
                    "Clear Favorites",
                    wx.YES_NO | wx.ICON_QUESTION,
                    self,
                )

                if response == wx.YES:
                    self.choicectrl.Clear()
                    self.SaveChoiceSetting()

        menu.Bind(wx.EVT_MENU, on_menu_select)
        self.choicectrl.PopupMenu(menu, event.GetPosition())
        menu.Destroy()

    def NavigateToFolder(self, folder: str):
        if not Path(folder).is_dir():
            print("\nNavigateToFolder failed: Path does not exist -> {}".format(folder))
        self.dirctrl.CollapseTree()
        self.dirctrl.SelectPath(folder)
        self.dirctrl.ExpandPath(folder)

    def getCachedDwgImage(self, dwgpath: str):
        """Get cached modelSpace image for the given DWG path, or generate and cache them."""
        if dwgpath in self.dwgimageDict:
            return self.dwgimageDict[dwgpath]
        self.dwgimageDict[dwgpath] = Gs.Core.getBlockImage(
            self.db.modelSpaceId(), 400, 225, 1.0, [25, 25, 25]
        )
        return self.dwgimageDict[dwgpath]

    def getCachedBlockInfos(self, dwgpath: str):
        """Get cached block infos for the given DWG path, or generate and cache them."""
        if dwgpath in self.imageDict:
            return self.imageDict[dwgpath]
        self.imageDict[dwgpath] = getBlockInfos(self.db)
        return self.imageDict[dwgpath]

    def OnDirCtrlSelectionChanged(self, event: wx.TreeEvent):
        __annotations__res = Ap.ResourceOverride()
        self.db = None
        self.listctrl.DeleteAllItems()
        self.listctrl.AssignImageList(None, wx.IMAGE_LIST_NORMAL)
        dwgpath = self.dirctrl.GetPath()
        if dwgpath.lower().endswith(".dwg"):
            self.db = Db.Database(False, True)
            self.db.readDwgFile(dwgpath, Db.DatabaseOpenMode.kTryForReadShare, False, "")
            self.db.closeInput(True)
            infos = self.getCachedBlockInfos(dwgpath)
            imagelist = wx.ImageList(64, 64, False, len(infos))
            imgIdx = 0
            for itemIndex, info in enumerate(infos):
                has_image = False
                if info.image and info.image.IsOk():
                    imagelist.Add(wx.Bitmap(info.image))
                    has_image = True
                current_img_idx = imgIdx if has_image else -1
                self.listctrl.InsertItem(itemIndex, info.name, current_img_idx)
                if has_image:
                    imgIdx += 1
            self.listctrl.AssignImageList(imagelist, wx.IMAGE_LIST_NORMAL)
            self.previewctrl.SetBitmap(self.getCachedDwgImage(dwgpath))
        event.Skip()

    def OnSize(self, event):
        __annotations__res = Ap.ResourceOverride()
        event.Skip()

    def OnListCtrlLeftDClick(self, event):
        __annotations__res = Ap.ResourceOverride()
        pos = event.GetPosition()
        item_index, flags = self.listctrl.HitTest(pos)
        if item_index != wx.NOT_FOUND:
            os_flags = self.getOnScreenFlags()
            item_text = self.listctrl.GetItemText(item_index)
            sc = self.getScaleValue()
            rot = self.getRotValue()
            if insertBlockTableRecord(self.db, item_text, sc, rot, os_flags) == Db.ErrorStatus.eOk:
                print("\n")
            else:
                print("\nOops, Something went wrong")
        event.Skip()

    def OnDirCtrlRightClick(self, event: wx.TreeEvent):
        _res = Ap.ResourceOverride()

        item_id = event.GetItem()
        if not item_id.IsOk():
            return

        tree_ctrl = self.dirctrl.GetTreeCtrl()
        tree_ctrl.SelectItem(item_id)

        path = self.dirctrl.GetPath(item_id)
        if not path:
            return

        is_dir = os.path.isdir(path)
        is_dwg = not is_dir and path.lower().endswith(".dwg")
        if not is_dir and not is_dwg:
            return

        id_add_favorite = wx.NewIdRef()
        id_open_in_cad = wx.NewIdRef()
        id_open_explorer = wx.NewIdRef()

        menu = wx.Menu()

        if is_dir:
            folder_name = os.path.basename(os.path.normpath(path)) or path
            menu.Append(id_add_favorite, f'Add "{folder_name}" folder to favorites')
            menu.Append(id_open_explorer, "Open folder in Explorer")
        elif is_dwg:
            menu.Append(id_open_in_cad, "Open in CAD")
            menu.Append(id_open_explorer, "Open folder in Explorer")

        def swallow_menu_event(e: wx.MenuEvent):
            pass  # Do not call e.Skip()

        menu.Bind(wx.EVT_MENU_OPEN, swallow_menu_event)
        menu.Bind(wx.EVT_MENU_CLOSE, swallow_menu_event)
        menu.Bind(wx.EVT_MENU_HIGHLIGHT, swallow_menu_event)

        def on_menu_select(cmd_event: wx.CommandEvent):
            cmd_id = cmd_event.GetId()

            if cmd_id == id_add_favorite:
                existing_index = self.choicectrl.FindString(path)
                if existing_index == wx.NOT_FOUND:
                    new_index = self.choicectrl.Append(path)
                    self.choicectrl.SetSelection(new_index)
                else:
                    self.choicectrl.SetSelection(existing_index)

                self.NavigateToFolder(path)
                self.SaveChoiceSetting()

            elif cmd_id == id_open_in_cad:
                self.ClearDatabase()
                if Ap.DocManager().isApplicationContext():
                    Ap.DocManager().appContextOpenDocument(path)
                else:
                    print("\n[Error] Failed to acquire main Application Context.\n")

            elif cmd_id == id_open_explorer:
                if is_dir:
                    subprocess.Popen(["explorer.exe", os.path.normpath(path)])
                else:
                    subprocess.Popen(["explorer.exe", "/select,", os.path.normpath(path)])

        menu.Bind(wx.EVT_MENU, on_menu_select)

        tree_ctrl.PopupMenu(menu, event.GetPoint())
        menu.Destroy()

    def SaveChoiceSetting(self):
        settings = ConfigParser(interpolation=None)
        settings["favorites"] = {
            str(index): path for index, path in enumerate(self.choicectrl.GetStrings())
        }
        settings_path = Path(__file__).with_name("favorites.ini")
        with settings_path.open("w", encoding="utf-8") as settings_file:
            settings.write(settings_file)

    def LoadChoiceSetting(self):
        self.choicectrl.Clear()
        settings_path = Path(__file__).with_name("favorites.ini")
        settings = ConfigParser(interpolation=None)
        if not settings_path.exists():
            return
        settings.read(settings_path, encoding="utf-8")
        if settings.has_section("favorites"):
            favorites = sorted(settings.items("favorites"), key=lambda item: int(item[0]))
            for _, path in favorites:
                self.choicectrl.Append(path)
            if favorites:
                self.choicectrl.SetSelection(0)

    def getScaleValue(self):
        strval = self.scale_txtctrl.GetValue()
        val = float(strval)
        return 1.0 if val == 0.0 else val

    def getRotValue(self):
        strval = self.rot_textctrl.GetValue()
        return float(strval)

    def OnDragInit(self, event: wx.ListEvent):
        __annotations__res = Ap.ResourceOverride()
        __annotations__lock = Ap.AutoDocLock()
        item_index = event.GetIndex()
        item_text = self.listctrl.GetItemText(item_index)
        os_flags = self.getOnScreenFlags()
        sc = self.getScaleValue()
        rot = self.getRotValue()

        drag = Ed.DragEffect()
        if drag.drag() and self.db is not None:
            if insertBlockTableRecord(self.db, item_text, sc, rot, os_flags) == Db.ErrorStatus.eOk:
                print("\n")
            else:
                print("\nOops, Something went wrong")

    def OnPreviewLeftDClick(self, event: wx.MouseEvent):
        __annotations__res = Ap.ResourceOverride()
        __annotations__lock = Ap.AutoDocLock()
        os_flags = self.getOnScreenFlags()
        insertDwg(self.db, self.getScaleValue(), self.getRotValue(), os_flags)
        event.Skip()

    def getOnScreenFlags(self):
        os_flags = OnScreenFlags.NONE
        os_flags = set_bit(os_flags, OnScreenFlags.ROTATE, self.rosCheckBoxCtrl.IsChecked())
        os_flags = set_bit(os_flags, OnScreenFlags.SCALE, self.sosCheckBoxCtrl.IsChecked())
        return os_flags


# BlockJig _watch_win_msg
_active_jig = None


def _watch_win_msg(msg: tuple):
    # msg = (messageId, hwnd, lParam, wParam, pt.x, pt.y, time)
    if _active_jig is not None and msg[0] == WM_KEYDOWN and not (msg[2] & 0x40000000):
        if msg[3] == VK_RIGHT:
            _active_jig._rotate_by(-ROTATE_STEP)
        elif msg[3] == VK_LEFT:
            _active_jig._rotate_by(ROTATE_STEP)


class BlockJig(Ed.Jig):
    def __init__(self, blockTableRecordId: Db.ObjectId, scale: float, rotation: float):
        self.ref = Db.BlockReference(Ge.Point3d.kOrigin, blockTableRecordId)
        self.ref.setDatabaseDefaults()
        Ed.Jig.__init__(self, self.ref)

        matUcs = Ed.Editor.getCurrentUCS()
        matUcs = matUcs * Ge.Matrix3d.rotation(rotation, matUcs.zAxis(), Ge.Point3d.kOrigin)
        matUcs = matUcs * Ge.Matrix3d.scaling(scale, Ge.Point3d.kOrigin)
        self.ref.transformBy(matUcs)

        self.point = Ge.Point3d.kOrigin
        self._force_update = False

    def _rotate_by(self, angle_rad: float):
        rot_mat = Ge.Matrix3d.rotation(angle_rad, self.ref.normal(), self.point)
        self.ref.transformBy(rot_mat)
        self._force_update = True
        self.update()
        Ed.Core.redraw()

    def sampler(self) -> Ed.DragStatus:
        if self._force_update:
            self._force_update = False
            return Ed.DragStatus.kNormal

        self.setUserInputControls(Ed.UserInputControls.kAccept3dCoordinates)
        status, temp_pt = self.acquirePoint(self.point)

        if status == Ed.DragStatus.kNormal:
            if temp_pt.isEqualTo(self.point):
                return Ed.DragStatus.kNoChange
            self.point = temp_pt

        return status

    def update(self) -> bool:
        self.ref.setPosition(self.point)
        return True

    def getPoint(self) -> Ge.Point3d:
        return self.point

    def getRotation(self) -> float:
        return self.ref.rotation()

    def doit(self) -> Ed.PromptStatus:
        global _active_jig
        self.setDispPrompt("\nInsertion Point (Left/Right arrows to rotate 45°): ")
        _active_jig = self
        Ap.Application.registerWatchWinMsg(_watch_win_msg)
        try:
            stat = self.drag()
        finally:
            Ap.Application.removeWatchWinMsg(_watch_win_msg)
            if _active_jig is self:
                _active_jig = None

        if stat == Ed.DragStatus.kNormal:
            return Ed.PromptStatus.kNormal
        return Ed.PromptStatus.eFailed


class BlockJigScale(Ed.Jig):
    def __init__(self, blockTableRecordId: Db.ObjectId, pos: Ge.Point3d, scale: float):
        self.pos = pos
        self.curScale = scale
        self.ref = Db.BlockReference(pos, blockTableRecordId)
        self.ref.setDatabaseDefaults()
        Ed.Jig.__init__(self, self.ref)
        self.baseMat = self.ref.blockTransform() * Ed.Editor.getCurrentUCS()
        self.refDist = self.curScale
        if self.refDist < 1e-4:
            self.refDist = 1.0

    def sampler(self) -> Ed.DragStatus:
        self.setUserInputControls(Ed.UserInputControls.kNullResponseAccepted)
        status, self.curScale = self.acquireDist(self.pos)
        if status == Ed.DragStatus.kCancel:
            return status
        return Ed.DragStatus.kNormal

    def update(self) -> bool:
        if self.curScale < 1e-6:
            self.curScale = 1e-6
        totalScaleFactor = self.curScale / self.refDist
        scaleMat = Ge.Matrix3d.scaling(totalScaleFactor, self.pos)
        self.ref.setBlockTransform(scaleMat * self.baseMat)
        return True

    def doit(self):
        self.setDispPrompt("\nSpecify scale factor: ")
        stat = self.drag()
        if stat == Ed.DragStatus.kNormal:
            return Ed.PromptStatus.kNormal
        return Ed.PromptStatus.eFailed

    def getScale(self):
        return self.curScale


class BlockJigRotate(Ed.Jig):
    def __init__(
        self, blockTableRecordId: Db.ObjectId, pos: Ge.Point3d, rotation: float, scale: float
    ):
        self.pos = pos
        self.curAng = rotation
        self.prevAng = 0.0
        self.ref = Db.BlockReference(pos, blockTableRecordId)
        self.ref.setDatabaseDefaults()
        Ed.Jig.__init__(self, self.ref)
        matUcs = Ed.Editor.getCurrentUCS()
        self.normal = matUcs.zAxis()
        scaleMat = Ge.Matrix3d.scaling(scale, self.pos)
        rotMat = Ge.Matrix3d.rotation(rotation, self.normal, self.pos)
        self.ref.transformBy(rotMat * scaleMat)
        self.baseMat = self.ref.blockTransform() * matUcs

    def sampler(self) -> Ed.DragStatus:
        self.setUserInputControls(Ed.UserInputControls.kNullResponseAccepted)
        status, self.curAng = self.acquireAngle(self.pos)
        if status == Ed.DragStatus.kCancel:
            return status
        return Ed.DragStatus.kNormal

    def update(self) -> bool:
        dynamicRot = Ge.Matrix3d.rotation(self.curAng, self.normal, self.pos)
        self.ref.setBlockTransform(dynamicRot * self.baseMat)
        return True

    def doit(self):
        self.setDispPrompt("\nSpecify rotation angle: ")
        stat = self.drag()
        if stat == Ed.DragStatus.kNormal:
            return Ed.PromptStatus.kNormal
        return Ed.PromptStatus.eFailed

    def getRotation(self):
        return self.curAng


palette = Ap.PaletteSet("BlockPalette")
panel = PalettePanel()


def createPalette() -> None:
    try:
        palette.add("BlockPanel", panel)
        palette.setVisible(True)
    except Exception as err:
        print(err)


def PyRxCmd_wxblockman() -> None:
    try:
        createPalette()
    except Exception as err:
        print(err)

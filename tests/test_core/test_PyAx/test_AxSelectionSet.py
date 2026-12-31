from __future__ import annotations

import pytest

from pyrx import Ap, Ge


def makeEnts(axDoc):
    axSpace = axDoc.modelSpace()
    for idx1 in range(1, 49):
        for idx2 in range(1, 49):
            axSpace.addPoint(Ge.Point3d(idx1, idx2, 0))
    for idx1 in range(1, 49):
        axSpace.addLine(Ge.Point3d(1, idx1, 0), Ge.Point3d(10, idx1, 0))

@pytest.mark.known_failure_IRX
@pytest.mark.known_failure_GRX
class TestAxSelectionSetFilter:
    def setup_class(self):
        self.axApp = Ap.Application.acadApplication()
        self.axDoc = self.axApp.activeDocument()
        for layout in self.axDoc.layouts():
            if layout.modelType():
                self.axDoc.setActiveLayout(layout)
                break
        makeEnts(self.axDoc)
        self.axApp.zoomExtents()

    def test_sscount(self):
        axSets = self.axDoc.selectionSets()
        sscount = axSets.count()  # brx has in not zero?
        axSet = axSets.add("PYRX1")
        assert axSets.count() == sscount + 1
        axSet.delete()
        assert axSets.count() == sscount

    def test_selectAllFilter(self):
        axSets = self.axDoc.selectionSets()
        axSet = axSets.add("PYRX2")
        axSet.selectAll([(0, "POINT")])
        count = axSet.count()
        cnt1 = 0
        for _ent in axSet.entities():
            cnt1 += 1
        cnt2 = 0
        for _ent in axSet:
            cnt2 += 1
        for ent in axSet:
            assert ent.objectName() == "AcDbPoint"
        axSet.delete()
        assert count >= 2304
        assert cnt1 >= 2304
        assert cnt2 >= 2304

    def test_selectWindowFilter(self):
        axSets = self.axDoc.selectionSets()
        axSet = axSets.add("PYRX3")
        ll = Ge.Point3d(0, 0, 0)
        ur = Ge.Point3d(100, 100, 0)
        axSet.selectWindow(ll, ur, [(0, "LINE")])
        count = axSet.count()
        cnt1 = 0
        for _ent in axSet.entities():
            cnt1 += 1
        cnt2 = 0
        for _ent in axSet:
            cnt2 += 1
        for ent in axSet:
            assert ent.objectName() == "AcDbLine"
        axSet.delete()
        assert count >= 48
        assert cnt1 >= 48
        assert cnt2 >= 48

    def test_selectCrossingFilter(self):
        axSets = self.axDoc.selectionSets()
        axSet = axSets.add("PYRX4")
        ll = Ge.Point3d(0, 0, 0)
        ur = Ge.Point3d(100, 100, 0)
        axSet.selectCrossing(ll, ur, [(0, "LINE")])
        count = axSet.count()
        cnt1 = 0
        for _ent in axSet.entities():
            cnt1 += 1
        cnt2 = 0
        for _ent in axSet:
            cnt2 += 1
        for ent in axSet:
            assert ent.objectName() == "AcDbLine"
        axSet.delete()
        assert count >= 48
        assert cnt1 >= 48
        assert cnt2 >= 48

    def test_selectFenceFilter(self):
        axSets = self.axDoc.selectionSets()
        axSet = axSets.add("PYRX5")
        filter = [(0, "LINE")]
        fence = [Ge.Point3d(5, 0, 0), Ge.Point3d(5, 100, 0)]
        axSet.selectFence(fence, filter)
        count = axSet.count()
        cnt1 = 0
        for _ent in axSet.entities():
            cnt1 += 1
        cnt2 = 0
        for _ent in axSet:
            cnt2 += 1
        for ent in axSet:
            assert ent.objectName() == "AcDbLine"
        axSet.delete()
        assert count >= 48
        assert cnt1 >= 48
        assert cnt2 >= 48

    def test_selectWindowPolygonFilter(self):
        axSets = self.axDoc.selectionSets()
        axSet = axSets.add("PYRX6")
        filter = [(0, "LINE")]
        poly = [
            Ge.Point3d(0, 0, 0),
            Ge.Point3d(0, 100, 0),
            Ge.Point3d(100, 100, 0),
            Ge.Point3d(100, 0, 0),
        ]
        axSet.selectWindowPolygon(poly, filter)
        count = axSet.count()
        cnt1 = 0
        for _ent in axSet.entities():
            cnt1 += 1
        cnt2 = 0
        for _ent in axSet:
            cnt2 += 1
        for ent in axSet:
            assert ent.objectName() == "AcDbLine"
        axSet.delete()
        assert count >= 48
        assert cnt1 >= 48
        assert cnt2 >= 48

    def test_selectCrossingPolygonFilter(self):
        axSets = self.axDoc.selectionSets()
        axSet = axSets.add("PYRX7")
        filter = [(0, "LINE")]
        poly = [
            Ge.Point3d(0, 0, 0),
            Ge.Point3d(0, 100, 0),
            Ge.Point3d(100, 100, 0),
            Ge.Point3d(100, 0, 0),
        ]
        axSet.selectCrossingPolygon(poly, filter)
        count = axSet.count()
        cnt1 = 0
        for _ent in axSet.entities():
            cnt1 += 1
        cnt2 = 0
        for _ent in axSet:
            cnt2 += 1
        for ent in axSet:
            assert ent.objectName() == "AcDbLine"
        assert axSet.name() == "PYRX7"
        axSet.delete()
        assert count >= 48
        assert cnt1 >= 48
        assert cnt2 >= 48

    def test_select_add_remove(self):
        axSpace = self.axDoc.modelSpace()
        line1 = axSpace.addLine(Ge.Point3d(0, 0, 0), Ge.Point3d(0, 100, 0))
        line2 = axSpace.addLine(Ge.Point3d(0, 0, 0), Ge.Point3d(100, 0, 0))
        axSets = self.axDoc.selectionSets()
        axSet = axSets.add("PYRX8")
        assert axSet.name() == "PYRX8"
        axSet.addItems([line1, line2])
        assert axSet.count() == 2
        axSet.removeItems([line1, line2])
        assert axSet.count() == 0
        axSet.delete()

    # No-filter (*1) overloads: previously only the filtered (*2) forms were
    # exercised, so the reduced-arity bindings had no coverage.
    def test_selectAll_no_filter(self):
        axSet = self.axDoc.selectionSets().add("PYRX9")
        axSet.selectAll()
        assert axSet.count() >= 2352
        axSet.delete()

    def test_selectWindow_no_filter(self):
        axSet = self.axDoc.selectionSets().add("PYRX10")
        axSet.selectWindow(Ge.Point3d(0, 0, 0), Ge.Point3d(100, 100, 0))
        assert axSet.count() >= 2352
        axSet.delete()

    def test_selectCrossing_no_filter(self):
        axSet = self.axDoc.selectionSets().add("PYRX11")
        axSet.selectCrossing(Ge.Point3d(0, 0, 0), Ge.Point3d(100, 100, 0))
        assert axSet.count() >= 2352
        axSet.delete()

    def test_selectFence_no_filter(self):
        axSet = self.axDoc.selectionSets().add("PYRX12")
        axSet.selectFence([Ge.Point3d(5, 0, 0), Ge.Point3d(5, 100, 0)])
        assert axSet.count() >= 48
        axSet.delete()

    def test_selectWindowPolygon_no_filter(self):
        axSet = self.axDoc.selectionSets().add("PYRX13")
        poly = [
            Ge.Point3d(0, 0, 0),
            Ge.Point3d(0, 100, 0),
            Ge.Point3d(100, 100, 0),
            Ge.Point3d(100, 0, 0),
        ]
        axSet.selectWindowPolygon(poly)
        assert axSet.count() >= 48
        axSet.delete()

    def test_selectCrossingPolygon_no_filter(self):
        axSet = self.axDoc.selectionSets().add("PYRX14")
        poly = [
            Ge.Point3d(0, 0, 0),
            Ge.Point3d(0, 100, 0),
            Ge.Point3d(100, 100, 0),
            Ge.Point3d(100, 0, 0),
        ]
        axSet.selectCrossingPolygon(poly)
        assert axSet.count() >= 48
        axSet.delete()

    def test_selectAtPoint_no_filter(self):
        axSet = self.axDoc.selectionSets().add("PYRX15")
        # (5, 10) lies on the setup line from (1, 10) to (10, 10).
        axSet.selectAtPoint(Ge.Point3d(5, 10, 0))
        assert axSet.count() >= 1
        axSet.delete()

    def test_selectLast(self):
        axSpace = self.axDoc.modelSpace()
        line = axSpace.addLine(Ge.Point3d(0, 300, 0), Ge.Point3d(100, 300, 0))
        assert line.objectName() == "AcDbLine"
        axSet = self.axDoc.selectionSets().add("PYRX16")
        axSet.selectLast()
        assert axSet.count() == 1
        assert axSet.item(0).objectName() == "AcDbLine"
        axSet.delete()

    def test_erase(self):
        axSpace = self.axDoc.modelSpace()
        line1 = axSpace.addLine(Ge.Point3d(0, 200, 0), Ge.Point3d(100, 200, 0))
        line2 = axSpace.addLine(Ge.Point3d(0, 201, 0), Ge.Point3d(100, 201, 0))
        axSets = self.axDoc.selectionSets()
        axSet = axSets.add("PYRX17")
        sscount = axSets.count()
        axSet.addItems([line1, line2])
        assert axSet.count() == 2
        axSet.erase()
        # Erase removes the entities in the set, not the set itself.
        assert axSet.count() == 0
        assert axSets.count() == sscount
        axSet.delete()
        assert axSets.count() == sscount - 1

from __future__ import annotations

import pytest

from pyrx import Ap, Ax, Ge


class TestAxPaperSpace:

    def setup_class(self):
        self.axApp = Ap.Application.acadApplication()
        self.axDoc = self.axApp.activeDocument()

    # --- static / class methods ---

    def test_className(self):
        assert Ax.PaperSpace.className() == "AcadPaperSpace"

    def test_init_raises(self):
        with pytest.raises(Exception):
            Ax.PaperSpace()

    def test_cast(self):
        paper_space = self.axDoc.paperSpace()
        casted = Ax.PaperSpace.cast(paper_space)
        assert casted.className() == "AcadPaperSpace"

    # --- AcadObject inherited ---

    def test_isNull(self):
        assert self.axDoc.paperSpace().isNull() is False

    # --- addPViewport ---

    def test_addPViewport(self):
        vp = self.axDoc.paperSpace().addPViewport(Ge.Point3d(10, 10, 0), 5.0, 5.0)
        assert vp.className() == "AcadPViewport"
        assert vp.center() == Ge.Point3d(10, 10, 0)
        assert vp.width() == 5.0
        assert vp.height() == 5.0

    def test_addPViewport_requires_arguments(self):
        # The published signature takes center/width/height; the old
        # DS.ARGS() advertised no parameters at all.
        with pytest.raises(TypeError):
            self.axDoc.paperSpace().addPViewport()
        with pytest.raises(TypeError):
            self.axDoc.paperSpace().addPViewport(Ge.Point3d(10, 10, 0))

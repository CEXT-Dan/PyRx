from __future__ import annotations

import pytest

from pyrx import Ap, Ax


class TestAxViewports:

    def setup_class(self):
        self.axApp = Ap.Application.acadApplication()
        self.axDoc = self.axApp.activeDocument()

    def _viewports(self) -> Ax.AcadViewports:
        return self.axDoc.viewports()

    # --- static / class methods ---

    def test_className(self):
        assert Ax.AcadViewports.className() == "AcadViewports"

    def test_init_raises(self):
        with pytest.raises(Exception):
            Ax.AcadViewports()

    def test_cast(self):
        viewports = self._viewports()
        casted = Ax.AcadViewports.cast(viewports)
        assert casted.count() == viewports.count()

    # --- count ---

    def test_count(self):
        viewports = self._viewports()
        assert isinstance(viewports.count(), int)
        # A drawing always contains at least the default viewport configuration.
        assert viewports.count() >= 1

    # --- add ---

    def test_add(self):
        viewports = self._viewports()
        count = viewports.count()
        viewport = viewports.add("axviewports_add")
        assert viewport.className() == "AcadViewport"
        assert viewport.name() == "axviewports_add"
        assert viewports.count() == count + 1

    # --- item / __getitem__ / items / __iter__ ---

    def test_item(self):
        viewports = self._viewports()
        viewports.add("axviewports_item")
        names = [viewports.item(i).name() for i in range(viewports.count())]
        assert "axviewports_item" in names

    def test_item_out_of_range(self):
        viewports = self._viewports()
        with pytest.raises(IndexError):
            viewports.item(viewports.count())

    def test_getitem(self):
        viewports = self._viewports()
        viewports.add("axviewports_getitem")
        names = [viewports[i].name() for i in range(viewports.count())]
        assert "axviewports_getitem" in names

    def test_getitem_out_of_range(self):
        viewports = self._viewports()
        with pytest.raises(IndexError):
            viewports[viewports.count()]

    def test_items(self):
        viewports = self._viewports()
        items = viewports.items()
        assert len(items) == viewports.count()
        assert all(item.className() == "AcadViewport" for item in items)

    def test_iter(self):
        viewports = self._viewports()
        names = [viewport.name() for viewport in viewports]
        assert len(names) == viewports.count()

    # --- deleteConfiguration ---

    def test_deleteConfiguration(self):
        viewports = self._viewports()
        count = viewports.count()
        viewports.add("axviewports_delete")
        assert viewports.count() == count + 1
        assert viewports.deleteConfiguration("axviewports_delete") is None
        assert viewports.count() == count
        names = [viewport.name() for viewport in viewports]
        assert "axviewports_delete" not in names

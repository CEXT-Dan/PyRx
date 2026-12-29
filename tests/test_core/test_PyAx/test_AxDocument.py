from __future__ import annotations

import tempfile
from pathlib import Path

import pytest

from pyrx import Ap, Ax
from tests import MEDIA_DIR


class TestAxDocument:
    def test_getinstance(self):
        axApp = Ap.Application.acadApplication()
        axDoc = axApp.activeDocument()
        assert len(axDoc.name()) != 0
        assert axDoc.className() == 'AcadDocument'

    def test_getVariable(self):
        axApp = Ap.Application.acadApplication()
        axDoc = axApp.activeDocument()
        axDoc.setVariable("osmode", 191)
        assert axDoc.getVariable("osmode") == 191
        axDoc.setVariable("osmode", 0)
        assert axDoc.getVariable("osmode") == 0

    def test_undo_marks(self):
        axApp = Ap.Application.acadApplication()
        axDoc = axApp.activeDocument()
        assert axDoc.startUndoMark() is None
        assert axDoc.endUndoMark() is None

    @pytest.mark.known_failure_ARX
    @pytest.mark.known_failure_BRX
    @pytest.mark.known_failure_GRX
    @pytest.mark.known_failure_ZRX
    def test_newDoc(self):
        axApp = Ap.Application.acadApplication()
        axDoc = axApp.activeDocument()
        axDocs = axApp.documents()
        count = axDocs.count()
        doc = axDoc.newDoc(str(MEDIA_DIR / "acad.dwt"))
        assert isinstance(doc, Ax.AcadDocument)
        assert doc.className() == "AcadDocument"
        assert len(doc.name()) != 0
        assert axDocs.count() == count + 1
        doc.close(False)
        assert axDocs.count() == count

    def test_newDoc_requires_path(self):
        axApp = Ap.Application.acadApplication()
        axDoc = axApp.activeDocument()
        with pytest.raises(TypeError):
            axDoc.newDoc()

    @pytest.mark.known_failure_ZRX
    @pytest.mark.known_failure_GRX
    def test_close_no_args(self):
        axApp = Ap.Application.acadApplication()
        axDocs = axApp.documents()
        doc = axDocs.add()
        count = axDocs.count()
        doc.close()
        assert axDocs.count() == count - 1

    @pytest.mark.known_failure_ZRX
    @pytest.mark.known_failure_GRX
    def test_close_save_changes(self):
        axApp = Ap.Application.acadApplication()
        axDocs = axApp.documents()
        doc = axDocs.add()
        count = axDocs.count()
        doc.close(False)
        assert axDocs.count() == count - 1

    @pytest.mark.known_failure_ZRX
    @pytest.mark.known_failure_GRX
    def test_close_save_changes_and_file_name(self):
        axApp = Ap.Application.acadApplication()
        axDocs = axApp.documents()
        doc = axDocs.add()
        count = axDocs.count()
        doc.setVariable("osmode", 191)
        path = Path(tempfile.mkdtemp(prefix="pyrx_axdoc_")) / "closed.dwg"
        doc.close(True, str(path))
        assert axDocs.count() == count - 1

    def test_close_too_many_arguments(self):
        axApp = Ap.Application.acadApplication()
        axDoc = axApp.activeDocument()
        with pytest.raises(TypeError):
            axDoc.close(False, "unused.dwg", True)

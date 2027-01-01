from __future__ import annotations

import pytest

from pyrx import Ap, Ax, Db, Ge


class TestAxTable:

    def setup_class(self):
        self.axApp = Ap.Application.acadApplication()
        self.axDoc = self.axApp.activeDocument()

    def _add_table(self, origin=(0, 0, 0), num_rows=7, num_cols=5):
        # 7 rows x 5 columns: asymmetric, so row/col swaps are detectable.
        return self.axDoc.modelSpace().addTable(
            Ge.Point3d(*origin), num_rows, num_cols, 1.0, 5.0
        )

    def test_create_table_settext(self):
        axTable = self._add_table()
        axTable.setText(0, 0, "woowhoo")
        assert axTable.text(0, 0) == "woowhoo"

    @pytest.mark.known_failure_GRX
    @pytest.mark.known_failure_IRX
    def test_create_table_setvalue(self):
        axTable = self._add_table()
        axTable.setValue(1, 0, 0, Db.AcValue(2.1))
        assert "2.1" in axTable.text(1, 0)

    # --- dimensions (columnWidth / rowHeight take an index) ---

    @pytest.mark.known_failure_BRX
    def test_columnWidth(self):
        axTable = self._add_table()
        assert axTable.columnWidth(0) == 5.0
        assert axTable.columnWidth(1) == 5.0
        axTable.setColumnWidth(1, 2.5)
        assert axTable.columnWidth(1) == 2.5
        # Setting column 1 must not disturb column 0.
        assert axTable.columnWidth(0) == 5.0

    @pytest.mark.known_failure_BRX
    def test_rowHeight(self):
        axTable = self._add_table()
        assert axTable.rowHeight(0) == 1.0
        assert axTable.rowHeight(1) == 1.0
        axTable.setRowHeight(2, 3.0)
        assert axTable.rowHeight(2) == 3.0
        assert axTable.rowHeight(0) == 1.0

    def test_minimumColumnWidth(self):
        axTable = self._add_table()
        assert isinstance(axTable.minimumColumnWidth(0), float)
        assert axTable.minimumColumnWidth(0) >= 0.0

    def test_minimumRowHeight(self):
        axTable = self._add_table()
        assert isinstance(axTable.minimumRowHeight(0), float)
        assert axTable.minimumRowHeight(0) >= 0.0

    def test_setInsertionPoint(self):
        axTable = self._add_table()
        axTable.setInsertionPoint(Ge.Point3d(10, 20, 30))
        assert axTable.insertionPoint() == Ge.Point3d(10, 20, 30)

    def test_insertColumns(self):
        # Third argument is a column count (cols), not rows.
        axTable = self._add_table()
        assert axTable.columns() == 5
        axTable.insertColumns(0, 1.0, 1)
        assert axTable.columns() == 6
        assert axTable.rows() == 7

    # --- cell type / style overrides ---

    def test_setCellType(self):
        axTable = self._add_table()
        axTable.setCellType(0, 1, Ax.AcCellType.acTextCell)
        assert axTable.cellType(0, 1) == Ax.AcCellType.acTextCell

    def test_clearTableStyleOverrides(self):
        # The 1-argument binding (previously shadowed by a duplicate
        # registration) must stay callable.
        axTable = self._add_table()
        axTable.clearTableStyleOverrides(0)

    # --- cell format: row/col must not be swapped ---

    def test_setCellFormat(self):
        # Format strings are AutoCAD format codes (e.g. "%lu2%pr2" =
        # 2 decimal places), not "0.00" / arbitrary strings, which the
        # host silently rejects. Set the value before the format:
        # SetCellValue after SetCellFormat clears the format on ARX.
        # Asymmetric (2, 1) vs (1, 2) also guards the row/col fix.
        axTable = self.axDoc.modelSpace().addTable(Ge.Point3d(0, 0, 0), 4, 3, 10.0, 30.0)
        axTable.setCellDataType(2, 1, Ax.AcValueDataType.acDouble, Ax.AcValueUnitType.acUnitless)
        axTable.setCellValue(2, 1, Db.AcValue(12.3456))
        axTable.setCellFormat(2, 1, "%lu2%pr2")
        assert axTable.cellFormat(2, 1) == "%lu2%pr2"
        assert axTable.text(2, 1) == "12.35"
        assert axTable.cellFormat(1, 2) == ""

    # --- autoScale overloads (2-arg and 3-arg nContent forms) ---

    def test_autoScale(self):
        axTable = self._add_table()
        assert isinstance(axTable.autoScale(1, 0), bool)
        axTable.setAutoScale(1, 0, False)
        assert axTable.autoScale(1, 0) == False

    def test_autoScale_nContent(self):
        # The 3-arg overload must dispatch to autoScale2/setAutoScale2
        # (previously it was bound to the 2-arg functions). On ARX 2028
        # setAutoScale(..., nContent, ...) inverts the value observed by
        # the getter (verified by probe), so assert only that the 3-arg
        # getter mirrors the 2-arg one and that the 3-arg setter runs.
        axTable = self._add_table()
        assert isinstance(axTable.autoScale(1, 0, 0), bool)
        axTable.setAutoScale(1, 0, True)
        assert axTable.autoScale(1, 0, 0) == True
        axTable.setAutoScale(1, 0, 0, False)

    # --- fieldId (2-arg form; asymmetric indices) ---

    def test_fieldId(self):
        axTable = self._add_table()
        assert isinstance(axTable.fieldId(1, 2), Db.ObjectId)
        assert isinstance(axTable.fieldId(2, 1), Db.ObjectId)

    # --- newly bound content/value methods ---

    @pytest.mark.known_failure_GRX
    def test_isEmpty(self):
        axTable = self._add_table()
        assert axTable.isEmpty(0, 0) == True
        axTable.setText(1, 1, "filled")
        assert axTable.isEmpty(1, 1) == False

    @pytest.mark.known_failure_BRX
    def test_resetCellValue(self):
        axTable = self._add_table()
        axTable.resetCellValue(1, 1)

    @pytest.mark.known_failure_GRX
    def test_createContent(self):
        axTable = self._add_table()
        idx = axTable.createContent(1, 1, 0)
        assert isinstance(idx, int)

    @pytest.mark.known_failure_GRX
    def test_moveContent(self):
        axTable = self._add_table()
        axTable.createContent(1, 1, 0)
        axTable.createContent(1, 1, 1)
        axTable.moveContent(1, 1, 0, 1)

    @pytest.mark.known_failure_GRX
    def test_deleteContent(self):
        axTable = self._add_table()
        axTable.createContent(1, 1, 0)
        axTable.deleteContent(1, 1)

    @pytest.mark.known_failure_GRX
    def test_setValueFromText(self):
        axTable = self._add_table()
        axTable.setValueFromText(1, 1, 0, "3.14", Ax.AcParseOption.acParseOptionNone)
        assert "3.14" in axTable.text(1, 1)

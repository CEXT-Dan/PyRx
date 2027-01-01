from __future__ import annotations

from pyrx import Br


class TestComplex:
    def test_ComplexDefaultConstructor(self):
        assert isinstance(Br.Complex(), Br.Complex)

    def test_ComplexStatic(self):
        assert Br.Complex.className() == "AcBrComplex"
        assert Br.Complex.desc() is not None

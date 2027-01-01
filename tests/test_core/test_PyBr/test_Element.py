from __future__ import annotations

import pytest

from pyrx import Br


class TestElement:
    def test_ElementStatic(self):
        assert Br.Element.className() == "AcBrElement"
        assert Br.Element.desc() is not None

    def test_ElementDerivedInstance(self):
        assert isinstance(Br.Element2d(), Br.Element)
        with pytest.raises(Exception):
            Br.Element()  # noqa: B018 - no_init by design

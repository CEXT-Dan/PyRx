from __future__ import annotations

import pytest

from pyrx import Ap, Ax


@pytest.mark.known_failure_IRX
class TestAxState:

    def setup_class(self):
        self.axApp = Ap.Application.acadApplication()
        self.axDoc = self.axApp.activeDocument()

    def test_className(self):
        assert Ax.AcadState.className() == "AcadState"

    def test_isQuiescent(self):
        state = self.axApp.acadState()
        assert isinstance(state, Ax.AcadState)
        # The host is busy running the test command, so it is not quiescent.
        assert state.isQuiescent() == False

    def test_application(self):
        app = self.axApp.acadState().application()
        assert isinstance(app, Ax.AcadApplication)
        assert app.className() == "AcadApplication"
        assert app.getName() == self.axApp.getName()
        assert app.activeDocument().name() == self.axDoc.name()

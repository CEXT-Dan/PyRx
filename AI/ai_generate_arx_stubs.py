"""PyRx module template with file logging (start your experiments from here).

Logs every PyRx callback (and the generate_stubs() hook) to a local file so the results
can be inspected without watching the AutoCAD command line.  The log path
comes from the AI_RUN_LOG environment variable (set by autocad_run.py),
falling back to ai_run.log next to this module.
"""

import datetime
import os
import traceback
from pyrx import Ap, Ed
from importlib.machinery import SourceFileLoader

LOG_PATH = os.environ.get("AI_RUN_LOG") or os.path.join(
    os.path.dirname(os.path.abspath(__file__)), "ai_run.log"
)

gitpath = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))

# Sentinels bracket the runARX() pass: PyDb.pyi is written early and PySm.pyi
# last (see the module order in gen_pyi.runARX). Requiring both timestamps to
# advance proves runARX actually wrote stubs, not merely returned without
# raising -- and that it ran to completion.
_SENTINEL_PYI = ("PyDb.pyi", "PySm.pyi")

_generated = False


def _mtime_ns(path):
    """st_mtime_ns for path, or None if it does not exist."""
    try:
        return os.stat(path).st_mtime_ns
    except OSError:
        return None


def log(*args):
    """Write one line to the log file and also print it to the AutoCAD command line.

    Accepts any number of values (or a single pre-formatted string);
    multiple values are joined with ", ", e.g. log(1, 2.0) or log((1, 2.0)).
    """
    msg = ", ".join(str(a) for a in args)
    line = "[%s] %s" % (datetime.datetime.now().strftime("%H:%M:%S.%f")[:-3], msg)
    try:
        with open(LOG_PATH, "a", encoding="utf-8") as f:
            f.write(line + "\n")
            f.flush()
            os.fsync(f.fileno())
    except Exception:
        pass
    print(line)


try:
    log("module loaded: %s" % __file__)
except Exception:
    pass


def OnPyInitApp():
    log("OnPyInitApp")


def OnPyUnloadApp():
    log("OnPyUnloadApp")


def OnPyReload():
    log("OnPyReload")


def OnPyLoadDwg():
    log("OnPyLoadDwg")
    generate_stubs()


def OnPyUnloadDwg():
    log("OnPyUnloadDwg")


def generate_stubs():
    global _generated
    if _generated:
        return
    try:
        gen_pyi_path = os.path.join(gitpath, "gen_pyi.py")
        log("loading gen_pyi: %s" % gen_pyi_path)
        if not os.path.isfile(gen_pyi_path):
            raise FileNotFoundError(gen_pyi_path)
        foo = SourceFileLoader("gen_pyi", gen_pyi_path).load_module()
        before = {name: _mtime_ns(os.path.join(gitpath, "pyrx", name)) for name in _SENTINEL_PYI}
        foo.runARX()
        after = {name: _mtime_ns(os.path.join(gitpath, "pyrx", name)) for name in _SENTINEL_PYI}
        for name in _SENTINEL_PYI:
            log("sentinel %s: before_ns=%s after_ns=%s" % (name, before[name], after[name]))
        if all(after[name] is not None and (before[name] is None or after[name] > before[name])
               for name in _SENTINEL_PYI):
            log(True)
            _generated = True
        else:
            log(False)
    except Exception:
        log(traceback.format_exc())

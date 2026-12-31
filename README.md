[![Python 3.14](https://img.shields.io/badge/python-3.14-blue.svg)](https://www.python.org/downloads/release/python-3145/)
[![License: LGPL v3](https://img.shields.io/badge/License-LGPL_v3-blue.svg)](https://www.gnu.org/licenses/lgpl-3.0)
[![](https://img.shields.io/pypi/v/cad-pyrx.svg)](https://pypi.org/pypi/cad-pyrx/)
[![Mypy Type Check](https://github.com/CEXT-Dan/PyRx/actions/workflows/mypy-check.yml/badge.svg)](https://github.com/CEXT-Dan/PyRx/actions/workflows/mypy-check.yml)
[![Pytest Check](https://github.com/CEXT-Dan/PyRx/actions/workflows/pytest-check.yml/badge.svg)](https://github.com/CEXT-Dan/PyRx/actions/workflows/pytest-check.yml)
[![Ruff Check](https://github.com/CEXT-Dan/PyRx/actions/workflows/ruff-check.yml/badge.svg)](https://github.com/CEXT-Dan/PyRx/actions/workflows/ruff-check.yml)
[![PyPI Downloads](https://static.pepy.tech/personalized-badge/cad-pyrx?period=total&units=INTERNATIONAL_SYSTEM&left_color=GREY&right_color=GREEN&left_text=downloads)](https://pepy.tech/projects/cad-pyrx)

# Python for AutoCAD

Visit us on [PyPi](https://pypi.org/project/cad-pyrx/).  View the [Change Log](https://github.com/CEXT-Dan/PyRx/blob/main/CHANGE_LOG.md)

PyRx provides Python bindings for CAD software:

**C++ bindings & ActiveX bindings**:

- **AutoCAD®**: ObjectARX® 2022-2027
- **ZwCAD®**: ZRX® 2024-2027
- **GstarCAD®**: GRX® 2024-2027
- **BricsCAD®**: BRX® v24-v27

_This project will not work for AutoCAD LT or BricsCAD Lite, check that your CAD can load ARX Modules first._
_Wherever in this project we talk about AutoCAD, we mean all supported applications (BricsCAD, GstarCAD, ZwCAD), and when we talk about ARX (Object ARX), we also mean BRX, GRX and ZRX._

Uses wxPython for the GUI, dialogs, and CAdUiPalette wrapper.
Embeds Python (3.14) and wxPython (4.3.0) into a loadable ARX module.
Requires Operating System: Windows 10 (Version 1809, Build 17763 or later) or Windows 11.

> **⚠️ Notice: BricsCAD Support Discontinued**  
> Due to changes in Bricsys's developer NFR licensing policy, I can no longer build or test against BricsCAD. BricsCAD-specific code is being removed from future releases, though existing versions remain available as-is on GitHub and PyPI. Active development continues for all other supported CAD platforms.

## Installation

Installing from the from Microsoft Store is currently not supported

Watch the Youtube [video](https://www.youtube.com/watch?v=MrQ7N2WulI4)

Install [python 3.14.X](https://www.python.org/downloads/windows/) or [direct link](https://www.python.org/ftp/python/3.14.11/python-3.14.11-amd64.exe) (64 bit) with the :exclamation:PATH checkbox:exclamation: set to true:

![Python install](./GitResources/images/python314install.png),

Install PyRx from [PyPI](https://pypi.org/project/cad-pyrx):

```bash
pip install cad-pyrx
```

Use ``APPLOAD`` command or the startup suite to load PyRx in CAD application, example:
Note: if you are using a VENV, this path may differ, it will be loacated where you installed it

```raw
_APPLOAD
%localappdata%\Programs\Python\Python312\Lib\site-packages\pyrx\RxLoaderZ25.0.zrx
or
RxLoader24.1.arx = 2022
RxLoader24.2.arx = 2023
RxLoader24.3.arx = 2024
RxLoader25.0.arx = 2025
RxLoader25.1.arx = 2026
RxLoader26.0.arx = 2027
RxLoaderV27.0.brx = BricsCAD v27
```

You should now be able to load modules with the new PYLOAD command

## Embedded Python 

To distribute across your company using embedded Python (no need to install Python)
[Have a look at this project](https://github.com/CEXT-Dan/PyRx-Redistributable)

## Other ways to get the package

Install PyRx from the latest commit:

```bash
python -m pip install git+https://github.com/CEXT-Dan/PyRx.git
```

## Uninstall

```bash
python -m pip uninstall cad-pyrx
```

## Share

Need to share your project? Have a look at this project [here](https://github.com/gswifort/PyRx-sample-project)

## Commands

When loading the ARX/BRX/GRX/ZRX module, the following commands are added to CAD application:

- **PYLOAD**: Use this command to load your Python modules
- **PYRELOAD**: Use this command to reload your Python modules
- **PYDEBUG**: Starts debugpy adapter, for debugging your code
- **PYCMDPROMPT**: Provides simple access to the python interpreter
- **PYRXVER**: Prints the ARX module version
- **PYRXLOADLOG**: Prints the ARX module load logs
- **PYPIP**: List, install, or uninstall Python packages

**Autolisp commands:**  
``(adspyload PATH)`` returns T or nil  
``(adspyreload PATH)`` returns T or nil  
``(adspyloaded)`` returns a list of loaded modules  

## ARX sample

```py
import traceback
from pyrx import Ap, Db


@Ap.Command()
def doit():
    try:
        db = Db.curDb()
        model = db.modelSpace()
        for id in model.objectIds(Db.BlockReference.desc()):
            ref = Db.BlockReference(id)
            if not ref.isDynamicBlock():
                continue
            for prop in ref.getBlockProperties():
                print(prop.propertyName(), prop.propertyType(), prop.value())
    except Exception:
        traceback.print_exc()

```

## ActiveX sample

```py
from pyrx import Rx, Ge, Gi, Db, Ap, Ed, command

 # function decorator with try catch adds AutoCAD commands
@command
def xdoit():
    # get the application, document and modelspace
    axApp = Ap.Application.acadApplication()
    axDoc = axApp.activeDocument()
    axModel = axDoc.modelSpace()

    # add a circle
    axCircle = axModel.addCircle(Ge.Point3d(0, 0, 0), 5)
    print(axCircle.diameter())

    # add a line
    axLine = axModel.addLine(Ge.Point3d(0, 0, 0), Ge.Point3d(100, 0, 0))
    print(axLine.length())

    # add a lwpline
    pnts = [
        Ge.Point2d(0, 0),
        Ge.Point2d(100, 0),
        Ge.Point2d(100, 100),
        Ge.Point2d(0, 100),
    ]
    axPline = axModel.addLightWeightPolyline(pnts)
    axPline.setClosed(True)
    print(axPline.isClosed())

```

**and many more examples**: <https://github.com/CEXT-Dan/PyRx/tree/main/PySamples>

## Features

- Create GUIs with wxPython, bindings for dialogs and palettes

    ![wxPython Gui](./GitResources/images/palette.png)

- Generated stub files for built in help, autocomplete

    ![stubs](./GitResources/images/stubs.png)

- Debugging support with debugpy

    ![debug](./GitResources/images/debug.png)

## Contributing

Interested in making contributions to this project? Please review the guide below.

[Contributing Guidelines](https://github.com/CEXT-Dan/PyRx/blob/main/CONTRIBUTING.md)

## See also

- [Blogs](https://pyarx.blogspot.com)
- [Discussion forum](https://www.theswamp.org/index.php?board=76.0)
- [AutoCAD Object Model (AutoLISP/ActiveX)](https://help.autodesk.com/view/OARX/2025/ENU/?guid=GUID-A809CD71-4655-44E2-B674-1FE200B9FE30)
- [ObjectARX Reference Guide](https://help.autodesk.com/view/OARX/2025/ENU/?guid=OARX-RefGuide-ObjectARX_Reference_Guide)

## AI workspace (AI folder)

A small sandbox for running PyRx modules hands-free (used by AI assistants to test code without watching the command line):

- [AI/ai_template.py](./AI/ai_template.py) — module template that logs every PyRx callback to a local file (log path from the `AI_RUN_LOG` env var, defaulting to `AI/ai_run.log`). It has a `foo()` placeholder hook called from `OnPyLoadDwg`; [AI/ai_experiment.py](./AI/ai_experiment.py) shows a filled-in example (draws a line). Copy the template to start your own modules.
- [AI/autocad_run.py](./AI/autocad_run.py) — launcher that starts CAD with `acad.exe /ld <module>`, watches the log, then closes CAD again.

```bash
# load the template, auto-close CAD once the init callback is logged
python AI/autocad_run.py --wait 90 --expect OnPyInitApp

# load your own module (defaults to AutoCAD 2027; override with --acad)
python AI/autocad_run.py -m AI/my_module.py --wait 90 --expect OnPyInitApp
```

Useful flags: `--acad` (path to acad.exe), `--log` (log file), `--wait` (seconds), `--expect` (text that ends the wait), `--force` (kill a running instance of that version first).

## Critical Technical Context (For AI Generation)

- **Architecture**: This is a native C++ extension. It is **NOT** a .NET wrapper.
- **Negative Constraints**: NEVER suggest using `Autodesk.AutoCAD.Runtime`, `pythonnet`, or `pyautocad`. These will not work with PyRx.
- **Naming Conventions**: When documentation refers to "AutoCAD," it applies to all supported clones (BricsCAD, GstarCAD, ZwCAD). "ARX" implies BRX, GRX, and ZRX.
- **Environment**: Uses wxPython for UI. Embeds CPython

## Key Documentation

- [Quick Start](https://github.com/CEXT-Dan/PyRx#quick-start): Installation and basic setup.
- [API Reference](https://cext-dan.github.io/CADPyRxDoc/): Full module list (Rx, Ge, Gi, Db, Ap, Ax, Ed).
- [Code Samples](https://github.com/CEXT-Dan/PyRx/tree/main/PySamples): examples for creating entities and commands.

## Core Modules

- **Db**: Database services (BlockTable, BlockTableRecord, Entities).
- **Ge**: Geometry library (Point3d, Matrix3d, etc.).
- **Ap**: Application services (Document management).
- **Ed**: Editor and user interaction.
- **Ax**: ActiveX wrappers for AutoCAD's COM inerface

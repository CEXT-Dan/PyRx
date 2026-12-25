---
module: PyDb
class: XrefGraph
verdict: FINDINGS
pyi: pyrx/PyDb.pyi:36093
binding: PyRxCore/PyDbGraph.cpp:590
---
## Findings
- [WARNING] WRAPPER_BODY — PyRxCore/PyDbGraph.cpp:617-624, 626-633, 650-657 (binding side) vs M:\Dev\ArxSdk\BRXSDK_PYRX_V27_1_05\inc\AcDb\AcDbXrefGraph.h:18-23 (C++/SDK side)
  Evidence: `xrefNode1` (PyRxCore/PyDbGraph.cpp:617-624), `xrefNode2` (PyRxCore/PyDbGraph.cpp:626-633) and `markUnresolvedTrees` (PyRxCore/PyDbGraph.cpp:650-657) each throw `PyNotimplementedByHost{}` unconditionally under `#if defined(_BRXTARGET270)` and only forward to `impObj()` in the `#else` branch, although the `.pyi` advertises `xrefNode(str)` / `xrefNode(ObjectId)` at pyrx/PyDb.pyi:36112-36116 and `markUnresolvedTrees()` at pyrx/PyDb.pyi:36110 unconditionally and the chain binds all three at PyRxCore/PyDbGraph.cpp:592-593, 597. `_BRXTARGET270` is defined for every `_BRXTARGET <= 270` at PyRxCore/StdAfx.h:93-95, so all three are unreachable on BricsCAD builds, although the BRX V27 SDK declares `xrefNode(AcDbObjectId) const` at AcDbXrefGraph.h:19, `xrefNode(const ACHAR*) const` at :21 and `markUnresolvedTrees()` at :23 (ARX2028: M:\Dev\ArxSdk\ARX2028\inc\xgraph.h:97-98, 104). The unguarded siblings `xrefNode3`/`xrefNode4` at PyRxCore/PyDbGraph.cpp:635-643 and `hostDwg` at PyRxCore/PyDbGraph.cpp:645-648 call the same SDK class's `impObj()` directly, and the other four overloads are declared identically in every BRX SDK header found.
  Proposed fix: Remove the `_BRXTARGET270` guards from `xrefNode1`, `xrefNode2` and `markUnresolvedTrees` so they call `impObj()` on all hosts, or document the build constraint that requires the guards.

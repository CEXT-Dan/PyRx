---
module: PyDb
class: Wipeout
verdict: FINDINGS
pyi: pyrx/PyDb.pyi:35750
binding: PyRxCore/PyDbImage.cpp:732
---
## Findings
- [WARNING] MISSING_BINDING — PyRxCore/PyDbImage.cpp:732-744 (binding side) vs M:\Dev\ArxSdk\ARX2027\inc\dbwipe.h:71 (C++/SDK side)
  Evidence: The SDK declares the public, Wipeout-specific `Acad::ErrorStatus append(AcDbObjectId&)` at M:\Dev\ArxSdk\ARX2027\inc\dbwipe.h:71 (also `AcDbWipeout.h:36` in the BricsCAD SDK), but the `class_<PyDbWipeout>` chain at PyRxCore/PyDbImage.cpp:732-744 binds only the five constructors, `frame`, `setFrom`, and the static `className`/`desc`/`cloneFrom`/`cast`, and PyRxCore/PyDbImage.h:179-186 declares no `append` wrapper; no `append` binding exists for Wipeout elsewhere in `PyRxCore/`. The remaining layers agree: the constructors at PyRxCore/PyDbImage.cpp:733-737 match PyRxCore/PyDbImage.h:170-175 and pyrx/PyDb.pyi:35751-35790; `frame` at PyRxCore/PyDbImage.cpp:738 forwards to `AcDbWipeout::frame()` at PyRxCore/PyDbImage.cpp:785-788 / M:\Dev\ArxSdk\ARX2027\inc\dbwipe.h:78; and `setFrom` at PyRxCore/PyDbImage.cpp:739,790-814 matches pyrx/PyDb.pyi:35817 and uses `AcDbWipeout::fitPointsToImage` (dbwipe.h:73-77), `AcDbRasterImage::setClipBoundary` (M:\Dev\ArxSdk\ARX2027\inc\imgent.h:160-163) and `setOrientation` (imgent.h:123-126) in SDK order. The `*args` overload at pyrx/PyDb.pyi:35792 and `__reduce__` at pyrx/PyDb.pyi:35799 are generated stub entries, not separate bindings; Wipeout overrides such as `isClipped`/`brightness`/`contrast`/`fade`/`scale`/`imageSize` are covered by virtual dispatch through the inherited `RasterImage` bindings at PyRxCore/PyDbImage.cpp:408-424, and the class is listed as tested in AI/Data/tested_classes.json:440-445.
  Proposed fix: Declare `void append(const PyDbObjectId&) const` in PyRxCore/PyDbImage.h, implement it in PyRxCore/PyDbImage.cpp by copying the id to a local `AcDbObjectId` (the SDK takes a non-const reference) and forwarding with `PyThrowBadEs(impObj()->append(...))`, bind it in the `makePyDbWipeoutWrapper` chain with `.def("append", &PyDbWipeout::append, DS.ARGS({ "id: PyDb.ObjectId" }))`, and regenerate pyrx/PyDb.pyi.

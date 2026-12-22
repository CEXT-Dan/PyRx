---
module: PyGi
class: VertexData
verdict: FINDINGS
pyi: pyrx/PyGi.pyi:1152
binding: PyRxCore/PyGiParameter.cpp:635
---
## Findings
- [WARNING] MISSING_BINDING — PyRxCore/PyGiParameter.cpp:635-640 (binding side) vs M:\Dev\ArxSdk\ARX2027\inc\acgi.h:2056-2063 (C++/SDK side)
  Evidence: The `class_<PyGiVertexData>` chain at PyRxCore/PyGiParameter.cpp:635-640 and the wrapper declaration at PyRxCore/PyGiParameter.h:205-218 bind only `init<>`, `cast`, `className`, and `desc`, matching pyrx/PyGi.pyi:1152-1160. No wrapper, `.def`, or pyi entry exists for the SDK `AcGiVertexData` accessors/mutators `setNormals`/`normals`, `setOrientationFlag`/`orientationFlag`, `setTrueColors`/`trueColors`, and `setMappingCoords`/`mappingCoords` (M:\Dev\ArxSdk\ARX2027\inc\acgi.h:2056-2063; M:\Dev\ArxSdk\BRXSDK_PYRX_V27_1_05\inc\AcGi\AcGiVertexData.h:29-36). The present bindings themselves match: `bases<PyGiParameter>` at PyRxCore/PyGiParameter.cpp:635 matches the header base at PyRxCore/PyGiParameter.h:205, the pyi base at pyrx/PyGi.pyi:1152, and `AcGiVertexData: public AcGiParameter` at M:\Dev\ArxSdk\ARX2027\inc\acgi.h:2036; `init<>` at PyRxCore/PyGiParameter.cpp:636 matches `__init__` at pyrx/PyGi.pyi:1153 and `new AcGiVertexData()` at PyRxCore/PyGiParameter.cpp:643-646 (SDK constructor at M:\Dev\ArxSdk\ARX2027\inc\acgi.h:2054); `cast` at PyRxCore/PyGiParameter.cpp:637 matches pyrx/PyGi.pyi:1155-1156 and returns `PyRxCopyOnWriteObjectCast<PyGiVertexData>(src)` at PyRxCore/PyGiParameter.cpp:663-666; `className` at PyRxCore/PyGiParameter.cpp:638 returns `"AcGiVertexData"` at PyRxCore/PyGiParameter.cpp:658-661; `desc` at PyRxCore/PyGiParameter.cpp:639 forwards to `AcGiVertexData::desc()` at PyRxCore/PyGiParameter.cpp:653-656.
  Proposed fix: Add `PyGiVertexData` wrappers forwarding via `impObj()` to the eight SDK methods above (using the already-bound `PyGi.OrientationType` for `orientationFlag`/`setOrientationFlag`), decide how to expose the raw `AcGeVector3d*`/`AcCmEntityColor*`/`AcGePoint3d*` arrays, bind them in the chain at PyRxCore/PyGiParameter.cpp:635-640, and regenerate pyrx/PyGi.pyi.
- [WARNING] MISSING_BINDING — PyRxCore/PyGiParameter.cpp:635-640 (binding side) vs M:\Dev\ArxSdk\ARX2027\inc\acgi.h:2046-2050 (C++/SDK side)
  Evidence: No `MapChannel` enum binding exists in the `class_<PyGiVertexData>` chain at PyRxCore/PyGiParameter.cpp:635-640, the wrapper declaration at PyRxCore/PyGiParameter.h:205-218, or pyrx/PyGi.pyi:1152-1160, although the SDK declares `AcGiVertexData::MapChannel { kAllChannels, kMapChannels }` at M:\Dev\ArxSdk\ARX2027\inc\acgi.h:2046-2050 (BRX V27 declares only `kAllChannels` at M:\Dev\ArxSdk\BRXSDK_PYRX_V27_1_05\inc\AcGi\AcGiVertexData.h:18-21). This enum is required by `mappingCoords`/`setMappingCoords`.
  Proposed fix: Bind `AcGiVertexData::MapChannel` as a Python enum (`kAllChannels`, plus `kMapChannels` on ARX hosts) before binding `mappingCoords`/`setMappingCoords`, and regenerate pyrx/PyGi.pyi.
- [INFO] TEST_GAP — PyRxCore/PyGiParameter.cpp:635 (binding side) vs AI/Data/classes_without_tests.json:2178-2181 (C++/SDK side)
  Evidence: `PyGi` / `VertexData` is listed in `AI/Data/classes_without_tests.json:2178-2181` and has no entry in `AI/Data/tested_classes.json`; context only, not a defect by itself.
  Proposed fix: Add a CAD test exercising `VertexData()` construction and the static `cast`/`className`/`desc` bindings.

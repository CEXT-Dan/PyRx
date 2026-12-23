---
module: PyBrxCv
class: CvDbStringLine
verdict: FINDINGS
pyi: pyrx/PyBrxCv.pyi:2078
binding: PyRxCore/PyBrxCvObject.cpp:358
---
## Findings
- [BLOCKER] SIG_DEF_VS_CPP — PyRxCore/PyBrxCvObject.cpp:403 (binding side) vs M:\Dev\ArxSdk\BRXSDK_PYRX_V27_1_05\inc\BrxSpecific\civil\BrxCvDbStringLine.h:94 (C++/SDK side)
  Evidence: `.pyi` says `setLocation(self, index: int, location: PyGe.Point3d, /)` at pyrx/PyBrxCv.pyi:2148 and `DS.ARGS` repeats `location:PyGe.Point3d` at PyRxCore/PyBrxCvObject.cpp:403, but the wrapper declaration takes `const AcGePoint2d& location` at PyRxCore/PyBrxCvObject.h:189, the body forwards a `Point2d` at PyRxCore/PyBrxCvObject.cpp:700-702, and the SDK declares `setLocation(Adesk::UInt32 index, const AcGePoint2d& location)` at BrxCvDbStringLine.h:94.
  Proposed fix: Change `PyGe.Point3d` to `PyGe.Point2d` in the `.pyi` at pyrx/PyBrxCv.pyi:2148 and in `DS.ARGS` at PyRxCore/PyBrxCvObject.cpp:403; the wrapper and SDK call are already correct.
- [BLOCKER] SIG_DEF_VS_CPP — PyRxCore/PyBrxCvObject.cpp:385 (binding side) vs M:\Dev\ArxSdk\BRXSDK_PYRX_V27_1_05\inc\BrxSpecific\civil\BrxCvDbStringLine.h:74 (C++/SDK side)
  Evidence: `.pyi` says `get2dDistancesAtPoints(self, points: list[PyGe.Point2d], /)` at pyrx/PyBrxCv.pyi:2120 and `DS.ARGS` repeats `points: list[PyGe.Point2d]` at PyRxCore/PyBrxCvObject.cpp:385, but the wrapper body converts the list with `PyListToPoint3dArray(points)` at PyRxCore/PyBrxCvObject.cpp:594-599 and the SDK declares `get2dDistancesAtPoints(const AcGePoint3dArray& points, AcGeDoubleArray& distances)` at BrxCvDbStringLine.h:74.
  Proposed fix: Change `list[PyGe.Point2d]` to `list[PyGe.Point3d]` in the `.pyi` at pyrx/PyBrxCv.pyi:2120 and in `DS.ARGS` at PyRxCore/PyBrxCvObject.cpp:385; the wrapper and SDK call are already correct.
- [BLOCKER] DEFAULT — PyRxCore/PyBrxCvObject.cpp:413 (binding side) vs M:\Dev\ArxSdk\BRXSDK_PYRX_V27_1_05\inc\BrxSpecific\civil\BrxCvDbStringLine.h:108 (C++/SDK side)
  Evidence: `.pyi` says `update(self, forceUpdate: bool = True, /)` at pyrx/PyBrxCv.pyi:2156 and `DS.ARGS` repeats `forceUpdate:bool=True` at PyRxCore/PyBrxCvObject.cpp:413, but the no-argument overload `update1()` calls `impObj()->update()` at PyRxCore/PyBrxCvObject.cpp:745-748 and the SDK declares `update(bool forceUpdate = false)` at BrxCvDbStringLine.h:108, so a zero-argument call uses `false`, not `True`.
  Proposed fix: Change the default from `True` to `False` in the `.pyi` at pyrx/PyBrxCv.pyi:2156 and in `DS.ARGS` at PyRxCore/PyBrxCvObject.cpp:413.
- [WARNING] MISSING_BINDING — PyRxCore/PyBrxCvObject.cpp:394 (binding side) vs M:\Dev\ArxSdk\BRXSDK_PYRX_V27_1_05\inc\BrxSpecific\civil\BrxCvDbStringLine.h:85 (C++/SDK side)
  Evidence: The only `insertElevationPoint` binding is the `(param, elevation)` overload at PyRxCore/PyBrxCvObject.cpp:394 (wrapper at PyRxCore/PyBrxCvObject.cpp:653-657 forwarding to the SDK `insertElevationPoint(double param, double elevation, ...)` at BrxCvDbStringLine.h:86), and `.pyi` likewise exposes only that form at pyrx/PyBrxCv.pyi:2134. The SDK also declares `insertElevationPoint(const AcGePoint3d& point, Adesk::UInt32* insertedIndex = nullptr, double* distance2d = nullptr, Adesk::Int32 knownPreviousIndex = -1, const AcGeInterval* pInterval = nullptr)` at BrxCvDbStringLine.h:85, which has no wrapper, `.def`, or `.pyi` entry.
  Proposed fix: Add a wrapper overload for the `Point3d` form of `insertElevationPoint` (BrxCvDbStringLine.h:85), bind it in the chain at PyRxCore/PyBrxCvObject.cpp:358-418, and regenerate the `.pyi` with a corresponding `@overload`.
- [INFO] TEST_GAP — PyRxCore/PyBrxCvObject.cpp:358 (binding side) vs AI/Data/classes_without_tests.json:886-889 (C++/SDK side)
  Evidence: `CvDbStringLine` is listed in AI/Data/classes_without_tests.json:886-889 and has no entry in AI/Data/tested_classes.json; context only, not a defect by itself. Apart from the findings above, the chain at PyRxCore/PyBrxCvObject.cpp:358-418 matches the `.pyi` slice at pyrx/PyBrxCv.pyi:2078-2156 and the declarations at PyRxCore/PyBrxCvObject.h:128-207, with wrapper bodies forwarding to the same-named SDK members at BrxCvDbStringLine.h:47-108 in SDK order.
  Proposed fix: Add a CAD test exercising the constructor overloads, representative accessors/mutators bound at PyRxCore/PyBrxCvObject.cpp:358-418, and the static `className`/`desc`/`cloneFrom`/`cast` helpers.

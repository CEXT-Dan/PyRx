---
module: PyGe
class: Entity2d
verdict: FINDINGS
pyi: pyrx/PyGe.pyi:2106
binding: PyRxCore/PyGeEntity2d.cpp:12
---
## Findings
- [BLOCKER] SIG_DEF_VS_CPP — PyRxCore/PyGeEntity2d.cpp:28 vs PyRxCore/PyGeEntity2d.h:35
  Evidence: pyi says `keepAlive(self, /) -> None` at pyrx/PyGe.pyi:2123 and `.def("keepAlive", &PyGeEntity2d::keepAlive, DS.ARGS())` at PyRxCore/PyGeEntity2d.cpp:28 supplies no argument, but C++ does `void keepAlive(bool flag)` at PyRxCore/PyGeEntity2d.h:35, implemented at PyRxCore/PyGeEntity2d.cpp:177-183 forwarding `flag` to `setKeepAlive(flag)`. With no `arg()` default, Boost.Python requires one positional argument, so a call per the stub/doc fails at runtime.
  Proposed fix: Bind with `DS.ARGS({ "flag: bool" })` (as `PyRxObject::keepAlive` at PyRxCore/PyRxObject.cpp:17) and regenerate pyrx/PyGe.pyi:2123 as `def keepAlive(self, flag: bool, /) -> None: ...`.
- [WARNING] DEFAULT — PyRxCore/PyGeEntity2d.cpp:21 vs M:\Dev\ArxSdk\ARX2027\inc\geent2d.h:54-55
  Evidence: pyi says `rotateBy(self, angle: float, pt: PyGe.Point2d = PyGe.Point2d.kOrgin, /)` at pyrx/PyGe.pyi:2125 and the `rotateBy2` DS.ARGS at PyRxCore/PyGeEntity2d.cpp:21 repeats `kOrgin`, but no `kOrgin` attribute exists — the static property is `kOrigin` at pyrx/PyGe.pyi:3541 (bound at PyRxCore/PyAcGe.cpp:843), and the SDK default is `AcGePoint2d::origin()` at M:\Dev\ArxSdk\ARX2027\inc\geent2d.h:54-55. Runtime callability is preserved by the 1-arg `rotateBy1` overload at PyRxCore/PyGeEntity2d.cpp:20, so this is DS.ARGS/pyi-only drift.
  Proposed fix: Change the DS.ARGS default at PyRxCore/PyGeEntity2d.cpp:21 to `PyGe.Point2d.kOrigin` and regenerate pyrx/PyGe.pyi:2125.
- [WARNING] DEFAULT — PyRxCore/PyGeEntity2d.cpp:24 vs M:\Dev\ArxSdk\ARX2027\inc\geent2d.h:57-59
  Evidence: pyi says `scaleBy(self, scaleFactor: float, pt: PyGe.Point2d = PyGe.Point2d.kOrgin, /)` at pyrx/PyGe.pyi:2126 and the `scaleBy2` DS.ARGS at PyRxCore/PyGeEntity2d.cpp:24 repeats `kOrgin`, but no `kOrgin` attribute exists — the static property is `kOrigin` at pyrx/PyGe.pyi:3541 (bound at PyRxCore/PyAcGe.cpp:843), and the SDK default is `AcGePoint2d::origin()` at M:\Dev\ArxSdk\ARX2027\inc\geent2d.h:57-59. Runtime callability is preserved by the 1-arg `scaleBy1` overload at PyRxCore/PyGeEntity2d.cpp:23, so this is DS.ARGS/pyi-only drift.
  Proposed fix: Change the DS.ARGS default at PyRxCore/PyGeEntity2d.cpp:24 to `PyGe.Point2d.kOrigin` and regenerate pyrx/PyGe.pyi:2126.
- [INFO] TEST_GAP — PyRxCore/PyGeEntity2d.cpp:12 vs AI/Data/classes_without_tests.json:1962-1965
  Evidence: `PyGe.Entity2d` is listed in AI/Data/classes_without_tests.json:1962-1965 (context only; not a defect by itself).
  Proposed fix: Add a dedicated CAD test covering `isEqualTo`/`isOn`/`rotateBy`/`scaleBy` overloads, `keepAlive(flag)`, and `copy`/`copycast`.

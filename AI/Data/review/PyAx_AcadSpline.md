---
module: PyAx
class: AcadSpline
verdict: FINDINGS
pyi: pyrx/PyAx.pyi:5702
binding: PyRxCore/PyAcadEntity.cpp:3708
---
## Findings
- [BLOCKER] WRAPPER_BODY — PyRxCore/PyAcadEntityImpl.cpp:3882 vs M:\Dev\ArxSdk\ARX2027\inc-x64\axdb.h:44033
  Evidence: `GetWeights()` converts an uninitialized `_variant_t` with `VariantToDoubleArray` before any getter call, then calls `put_Knots(vtcoords)` (a setter, copy-pasted from `SetKnots` at PyRxCore/PyAcadEntityImpl.cpp:3875) instead of `get_Weights(&vtcoords)`; `IAcadSpline::get_Weights(VARIANT *WeightValues)` is the only correct source. The Python wrapper at PyRxCore/PyAcadEntity.cpp:3921 and the stub at pyrx/PyAx.pyi:5757 (`list[float]`) are correct in intent but unreachable/correct data never flows.
  Proposed fix: In `GetWeights()`, call `PyThrowBadHr(impObj()->get_Weights(&vtcoords));` first, then `PyThrowBadHr(VariantToDoubleArray(vtcoords, coords));` and return `coords`.
- [BLOCKER] SIG_PYI_VS_DEF — pyrx/PyAx.pyi:5728 vs PyRxCore/PyAcadEntity.cpp:3797
  Evidence: pyi says `isPlanar(self) -> tuple[bool, PyGe.Plane]`, but the `.def` at PyRxCore/PyAcadEntity.cpp:3716 binds `PyAcadSpline::isPlanar()` which returns plain `bool` (PyRxCore/PyAcadEntity.h:961, PyRxCore/PyAcadEntityImpl.cpp:3714), and the SDK `IAcadSpline::get_IsPlanar(VARIANT_BOOL *fPlanar)` (M:\Dev\ArxSdk\ARX2027\inc-x64\axdb.h:43955) returns only a boolean — there is no plane output.
  Proposed fix: Change the stub to `def isPlanar(self, /) -> bool: ...`.
- [BLOCKER] WRAPPER_BODY — PyRxCore/PyAcadEntityImpl.cpp:3866 vs M:\Dev\ArxSdk\ARX2027\inc-x64\axdb.h:44027
  Evidence: `GetKnots()`/`SetKnots()` (PyRxCore/PyAcadEntityImpl.cpp:3866-3879) treat the COM `KnotValues` VARIANT as a flat array of `AcGeVector3d` via `VariantToAcGeVector3ds`/`AcGeVector3dsToVariant` (which regroup a `VT_ARRAY|VT_R8` array in triples, PyRxCore/PyAcadObjectImpl.cpp:211), propagated by `knots()`/`setKnots()` at PyRxCore/PyAcadEntity.cpp:3911-3919 and the stub at pyrx/PyAx.pyi:5731,5747 (`Vector3d`). Knot values are scalar parameters — cf. `AcGeDoubleArray knots` in M:\Dev\ArxSdk\ARX2027\inc\dbspline.h:76 and the sibling `GetWeights()`/`SetWeights()` which correctly use `Doubles`/`VariantToDoubleArray`/`DoubleArrayToVariant` (PyRxCore/PyAcadEntityImpl.cpp:3891). Counts not divisible by 3 are silently truncated by the triple loop.
  Proposed fix: Change `GetKnots()`/`SetKnots()` to `Doubles` with `VariantToDoubleArray`/`DoubleArrayToVariant`, return `list[float]` from `knots()`, and change the stub/DS.ARGS for `knots()`/`setKnots()` to `float`/`Collection[float]`.
- [WARNING] WRAPPER_BODY — PyRxCore/PyAcadEntityImpl.cpp:3989 vs M:\Dev\ArxSdk\ARX2027\inc-x64\axdb.h:44063
  Evidence: `SetClosed2(bool val)` passes `val` directly to `put_Closed2(VARIANT_BOOL)`, so `true` arrives as `1`, not `VARIANT_TRUE` (`-1`); every other `VARIANT_BOOL` setter in the same file converts with `val ? VARIANT_TRUE : VARIANT_FALSE` (e.g. `SetClosed` at PyRxCore/PyAcadEntityImpl.cpp:1096, `SetUpsideDown` at PyRxCore/PyAcadEntityImpl.cpp:1512).
  Proposed fix: Pass `val ? VARIANT_TRUE : VARIANT_FALSE` to `put_Closed2`.
- [WARNING] MISSING_BINDING — PyRxCore/PyAcadEntity.cpp:3708 vs M:\Dev\ArxSdk\ARX2027\inc-x64\axdb.h:43940
  Evidence: SDK `IAcadSpline::get_NumberOfFitPoints(long *numFitPoints)` has no corresponding `.def` in this class's `class_<...>` chain (PyRxCore/PyAcadEntity.cpp:3708-3754) and no `numberOfFitPoints` entry in pyrx/PyAx.pyi:5702-5757, although every other SDK accessor on the interface is bound.
  Proposed fix: Add a `numberOfFitPoints` getter through `PyAcadSpline`/`PyIAcadSplineImpl` and stub it as `-> int`.

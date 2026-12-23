---
module: PyDb
class: AcValue
verdict: FINDINGS
pyi: pyrx/PyDb.pyi:2375
binding: PyRxCore/PyDbEval.cpp:561
---
## Findings
- [WARNING] SIG_DEF_VS_CPP — PyRxCore/PyDbEval.cpp:582-583 (binding side) vs PyRxCore/PyDbEval.h:138-139 (C++/SDK side)
  Evidence: `setPoint3d` is documented as `DS.ARGS({ "pt: PyGe.Point2d" })` at PyRxCore/PyDbEval.cpp:582 and `setPoint2d` as `DS.ARGS({ "pt: PyGe.Point3d" })` at PyRxCore/PyDbEval.cpp:583, and the generated stub repeats the swap: `setPoint2d(self, pt: PyGe.Point3d)` at pyrx/PyDb.pyi:2424 and `setPoint3d(self, pt: PyGe.Point2d)` at pyrx/PyDb.pyi:2425. The C++ declarations take the opposite, correct types — `setPoint3d(const AcGePoint3d&)` at PyRxCore/PyDbEval.h:138 and `setPoint2d(const AcGePoint2d&)` at PyRxCore/PyDbEval.h:139 — and the bodies forward to `AcValue::set(const AcGePoint3d&)` / `set(const AcGePoint2d&)` at M:\Dev\ArxSdk\ARX2027\inc\AcValue.h:189,186 (PyRxCore/PyDbEval.cpp:711-719). Runtime dispatch is unaffected because the `.def` binds the typed function pointers; only the hand-entered `DS.ARGS` and the generated `.pyi` misstate the parameter types. All other bindings in the chain (PyRxCore/PyDbEval.cpp:561-598) match the `.pyi` slice at pyrx/PyDb.pyi:2375-2428, the declarations at PyRxCore/PyDbEval.h:110-156, and the SDK at M:\Dev\ArxSdk\ARX2027\inc\AcValue.h:91-224, with no swapped arguments or wrong receivers found.
  Proposed fix: Swap the types back in `DS.ARGS` — `setPoint3d` to `pt: PyGe.Point3d` at PyRxCore/PyDbEval.cpp:582 and `setPoint2d` to `pt: PyGe.Point2d` at PyRxCore/PyDbEval.cpp:583 — then regenerate pyrx/PyDb.pyi:2424-2425.

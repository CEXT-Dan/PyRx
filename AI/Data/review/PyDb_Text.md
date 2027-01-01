---
module: PyDb
class: Text
verdict: FINDINGS
pyi: pyrx/PyDb.pyi:32101
binding: PyRxCore/PyDbMText.cpp:732
---
## Findings
- [BLOCKER] WRAPPER_BODY — PyRxCore/PyDbMText.cpp:878 vs M:\Dev\ArxSdk\ARX2027\inc\dbents.h:123
  Evidence: `PyDbText::direction()` at PyRxCore/PyDbMText.cpp:878-882 does `AcGeVector3d::kXAxis` then `v.rotateBy(impObj()->rotation(), impObj()->normal())`. `AcDbText` has no `direction()` in M:\Dev\ArxSdk\ARX2027\inc\dbents.h:103-211 — only `normal()` at dbents.h:123 and `rotation()` at dbents.h:135. The pyi at pyrx/PyDb.pyi:32276-32281 states rotation is relative to the OCS X axis, which is determined from the normal, the WCS Z axis, and the arbitrary-axis algorithm — not from the WCS X axis. Rotating the WCS X axis about the normal preserves its component along the normal, so for a normal with an X component (e.g. normal `(1,0,0)`) the result stays `(1,0,0)` for every rotation, i.e. parallel to the normal instead of lying in the text plane. It is only correct when the normal is parallel to WCS Z. The existing test at tests/test_core/test_PyDb/test_Text.py:142-148 only checks the return type, not the value.
  Proposed fix: Derive the OCS X axis from `impObj()->normal()` (perpendicular to both the normal and WCS Z, with the parallel-to-Z case handled) and rotate that vector by `impObj()->rotation()` about the normal; or remove the synthesized `direction()` binding.
- [WARNING] SIG_DEF_VS_CPP — PyRxCore/PyDbMText.cpp:747 vs pyrx/doc_utils/resources/docstrings.json:34320
  Evidence: `.def("direction", &PyDbText::direction, DS.ARGS(6859))` at PyRxCore/PyDbMText.cpp:747 uses helpkey 6859, which resolves to `acdbmtext__direction` at pyrx/doc_utils/resources/docstrings.json:34320-34322, not to an `AcDbText` entry — there is no `acdbtext__direction` entry in the `acdbtext__*` range at pyrx/doc_utils/resources/docstrings.json:48644-48867, and every other `Text` binding uses its own `acdbtext__*` helpkey (9726-9767). The propagated pyi docstring at pyrx/PyDb.pyi:32187-32191 is the verbatim `AcDbMText::direction` text. The runtime signature is unaffected; only the doc-id attribution is wrong.
  Proposed fix: Drop the helpkey — `DS.ARGS()` — for this binding, or add a dedicated `acdbtext__direction` docstring entry and use its id; then regenerate the `.pyi`.

Note: Fixed DbText::direction() and added test
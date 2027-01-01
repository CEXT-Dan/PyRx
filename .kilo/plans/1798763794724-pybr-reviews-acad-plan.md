# Plan: Fix all PyBr review findings — acad (AutoCAD 2028 / ARX) only

## Goal

Close all findings in `AI/Data/review/PyBr_*.md` that are fixable and verifiable
on the acad host, one commit per review file, pushed to GitHub after each
commit passes build + scoped test.

## Scope (decided)

- **All 54 findings in all 32 files** — 10 BLOCKER, 13 WARNING, 31 INFO
  (`TEST_GAP`). Count verified: 32 files, not 30. Every file has
  `verdict: FINDINGS`.
- **acad only**: build/test only `python AI/build_pyrx.py acad` and
  `python AI/run_pyrx_tests.py --hosts acad`. Never build all hosts,
  never `--rebuild` (incremental only; rebuild only if a build fails from a
  stale state, and record it).
- **Host guards deferred**: the 6 guard/default findings are no-ops or
  wrong on acad and stay untouched — no C++ change:
  - `PyBr_Hit.md`: 5 methods guarded by `_BRXTARGET270` (already work on acad).
  - `PyBr_Face.md`: `getAreaWithTol` (`!defined(_ARXTARGET)`) and
    `getShell` (`_BRXTARGET270`) — already work on acad.
  - `PyBr_EdgeLoopTraverser.md`: `setVertexAndEdge` (`_BRXTARGET270`).
  - `PyBr_Traverser.md`: `brepChanged` (`_BRXTARGET270`); **and** do NOT add
    a 0-arg `setValidationLevel()` overload on acad — the ARX SDK default is a
    `NULL` sentinel, not `kFullValidation` (that default is BRX-only).
  - For each such file, the commit adds acad tests proving the method
    already works, and the commit message states the guard/default is
    deferred to a BRX pass. Do not edit the guards.
- **Mesh/2D TEST_GAPs + `Mesh2d::generate`**: Phase-0 probe first; test
  what existing fixtures support, defer the rest with evidence in the
  commit message. `generate()` is implemented only if the probe shows a
  testable input path (see Phase 0).
- **One commit per review file (32 commits), push each immediately** after
  its build + scoped test pass. Stage only that review's files; verify
  `git status` clean before starting the next.

## Verified facts — do not re-derive from review line numbers

Review line numbers are stale; locate code by class/method name with grep.
Re-verify every finding against current code before editing.

- `pyrx/PyBr.pyi` (791 lines) is **generated** by `gen_pyi.runARX()`
  (`gen_pyi.py:109-110`, includes `Br`) via
  `python AI/autocad_run.py -m AI/ai_generate_arx_stubs.py --wait 180 --expect True`.
  Hand-edits to the pyi will be overwritten. The one exception mechanism:
  return-type overrides live in `pyrx/doc_utils/resources/return_types.json`.
  **Correction to `PyBr_Brep.md`**: `Brep::getSurface` is wrong via
  `return_types.json:2146-2147` (`"PyGe.Surface"`), not via a pyi edit.
- Only two binding translation units exist for PyBr:
  `PyRxCore/PyBrEntity.{h,cpp}` and `PyRxCore/PyBrTraverser.{h,cpp}`,
  plus `PyBr::MassProps` in `PyRxCore/PyAcBr.cpp:58`. `PyBrx*` files are a
  different module family — out of scope.
- Test fixture: `tests/conftest.py:43-46`, session-scoped `db_brep`
  loads `TestBrep.dwg` (`Db.DatabaseOpenMode.kForReadAndAllShare`).
  Existing tests in `tests/test_core/test_PyBr/test_Brep.py` use handles
  `"1962"` (cylinder), `"195e"` (cube), `"1392"` (16 vertices). The DB is
  read-only: use read-only traversers/accessors only. Do not write tests
  that mutate objects opened for read (README: known host-crash path).
- New tests: one `tests/test_core/test_PyBr/test_<Class>.py` per review
  class, except `Brep` which appends to the existing `test_Brep.py`.
  Each file repeats the small handle-lookup helper (as existing tests do);
  do not import helpers across test files.
- Tests run only inside AutoCAD via `AI/run_pyrx_tests.py`. No plain pytest.

## Preflight

1. Record current branch. If it is the default/protected branch, create a
   feature branch first (e.g. `fix/pybr-reviews-acad`); never push directly
   to it.
2. `git status` must be clean (verified at planning time). Confirm
   `ARX2028` SDK env var resolves and `M:\Dev\ArxSdk\ARX2028\utils\brep\inc\`
   exists — reviews cite ARX2026/2027/BRX headers; use ARX2028 as authority.
3. Baseline: `python AI/build_pyrx.py acad` (incremental) must succeed
   before any edit, so later failures are attributable.

## Phase 0 — Probe (no commits; findings go into the relevant commit messages)

Probe via a temporary test appended to `test_Brep.py` (or a scratch test
file deleted before the first commit) run with
`python AI/run_pyrx_tests.py --hosts acad --pyinit 0x1 --no-slow -k <probe>`:

1. Enumerate `TestBrep.dwg` modelspace: list entity types/handles beyond
   the three known ones — is there any mesh / 2D brep / `Mesh2d` source?
2. From ARX2028 `brmesh2d.h`: `AcBrMesh2dFilter` API (`insert`,
   `make_pair`, `AcBrMesh2dControl` types) and what `generate()` needs as
   input. Decide go/no-go for the new `PyBrMesh2dFilter` wrapper.
3. From ARX2028 `brface.h`/`brtrav.h`/`bredge.h`/`brloop.h` (and current
   `PyGeNurbSurface`/`PyGeNurbCurve3d`/`PyGeNurbCurve2d` guards):
   confirm signatures for the 4 Nurb `MISSING_BINDING`s; confirm
   `getSurfaceAsTrimmedNurbs` element ownership — the review says
   `delete[]` the pointer array after transferring elements via the
   `PyGeExternalBoundedSurface` pointer ctor; verify whether elements are
   also SDK-allocated and must be `delete`d individually. Do not assume.
4. Confirm current `pyi` state for `Entity::getMassProps` (does it already
   declare a 1-arg form?) before adding the density-only overload.

## Per-commit workflow (repeat for every review file)

1. Fix the C++ (if any), re-locating code by name. Prefer existing wrapper
   patterns in the same file; throw via `PyThrowBadBr` where neighbours do.
2. If C++ changed: `python AI/build_pyrx.py acad` (incremental).
3. If a binding signature/return type changed: regenerate stubs with
   `python AI/autocad_run.py -m AI/ai_generate_arx_stubs.py --wait 180 --expect True`
   and inspect `git status --short pyrx/` + `git diff pyrx/PyBr.pyi` —
   the diff must be confined to this review's classes (plus, for Brep,
   the `return_types.json` edit). Check `gen_pyi.log` for ruff/mypy
   failures (they are logged, not fatal).
4. Write/extend the test file for this review. Run
   `python AI/run_pyrx_tests.py --hosts acad --pyinit 0x1 --no-slow -k <TestClass>`
   (add `--tail 40` when diagnosing). Test-only commits skip steps 2–3.
5. Commit (only this review's files) with message
   `fix(PyBr/<Class>): <finding codes> — <review file>`, then push.
   If a test cannot be written (Phase-0 evidence), still commit the
   binding fix and state the TEST_GAP deferral + evidence in the message.

## Work order (32 commits)

Order: foundational bindings first, then traversers, then entity classes,
mesh/2D last (probe-dependent).

| # | Review file | Fix | Test |
|---|---|---|---|
| 1 | `PyBr_Brep.md` | `return_types.json:2146` `PyGe.Surface` → `PyDb.Surface`; regenerate stubs. No C++ change. | Append to `test_Brep.py`: `getSurface()` returns `PyDb.Surface` (cube/cylinder handle). |
| 2 | `PyBr_Entity.md` | `getSurfaceArea2` must call `getSurfaceArea`, not `getVolume`; add density-only `getMassProps(double)` overload; `getLineContainment` must `delete[] hits`. | `test_Entity.py`: volume/surfaceArea/perimeter, `getMassProps` 0/1/2-arg, containment, `getBoundBlock`, subent path, validation level. |
| 3 | `PyBr_MassProps.md` | No binding change (covered by #2). | `test_MassProps.py`: all 8 accessors via `getMassProps` on cube. |
| 4 | `PyBr_FaceTraverser.md` | `setBrepAndFace` must call `impObj()->setBrepAndFace(*face.impObj())`, not `setFace`. | `test_FaceTraverser.py`: ctors, `getBrep`/`getFace`/`getFaces`, `setBrep`/`setBrepAndFace`/`setFace`. |
| 5 | `PyBr_ComplexShellTraverser.md` | `className()` literal `"AcBrBrComplexShellTraverser"` → `"AcBrComplexShellTraverser"`; add `, true` to both owning ctors. | `test_ComplexShellTraverser.py`: ctor, `get/setComplex`, `get/setShell`, `setComplexAndShell`, `setComplexTraverser`, `className`/`desc`. |
| 6 | `PyBr_Complex.md` | No binding change. | `test_Complex.py`: `Complex()`, `className()`, `desc()`. |
| 7 | `PyBr_ComplexTraverser.md` | No binding change. | `test_ComplexTraverser.py`: ctors, `getBrep`/`getComplex`/`getComplexs`, `setBrep`/`setBrepAndComplex`/`setComplex`. |
| 8 | `PyBr_Edge.md` | Add `getCurveAsNurb` wrapper (current `PyGeNurbCurve3d` guard, not stale `*(double*)NULL` TODO) + binding; regenerate stubs. | `test_Edge.py`: `getCurve`/`getCurveType`/`getOrientToCurve`/`getVertex1`/`getVertex2` (+ `getCurveAsNurb` on a spline/circle edge if reachable). |
| 9 | `PyBr_EdgeLoopTraverser.md` | Guard deferred (see Scope). No C++ change. | `test_EdgeLoopTraverser.py`: `getEdge`/`getLoop`, `setEdge`/`setLoop`/`setEdgeAndLoop`/`setVertexAndEdge` (acad proof). |
| 10 | `PyBr_EdgeTraverser.md` | No binding change. | `test_EdgeTraverser.py`: ctors, `getBrep`/`getEdge`/`getEdges`, `setBrep`/`setBrepAndEdge`/`setEdge`. |
| 11 | `PyBr_Face.md` | Guards deferred. Add `getSurfaceAsNurb` (→ `PyGeNurbSurface`) and `getSurfaceAsTrimmedNurbs` (→ list of `PyGeExternalBoundedSurface`, ownership per Phase 0) + bindings; regenerate stubs. | `test_Face.py`: `getSurfaceType`/`getSurface`/`getOrientToSurface`/`getArea`/`getAreaWithTol`/`getShell` + the two new methods on cube/cylinder faces. |
| 12 | `PyBr_FaceLoopTraverser.md` | No binding change. | `test_FaceLoopTraverser.py`: ctor, `getFace`/`getLoop`, `setFace`/`setFaceAndLoop`/`setLoop`/`setFaceTraverser`, `className`/`desc`. |
| 13 | `PyBr_LoopEdgeTraverser.md` | `className()` literal fix (`"AcBrBrLoopEdgeTraverser"`); add `getOrientedCurveAsNurb` (→ `PyGeNurbCurve3d`) and `getParamCurveAsNurb` (→ `PyGeNurbCurve2d`) + bindings; regenerate stubs. | `test_LoopEdgeTraverser.py`: ctor, `getEdge`/`getLoop`/`getEdgeOrientToLoop`/`getParamCurve`/`getOrientedCurve`, setters, `className`/`desc`. |
| 14 | `PyBr_LoopVertexTraverser.md` | `className()` literal fix (`"AcBrBrLoopVertexTraverser"`). | `test_LoopVertexTraverser.py`: ctor, `getLoop`/`getVertex`/`getParamPoint`, setters, `className`/`desc`. |
| 15 | `PyBr_Loop.md` | No binding change. | `test_Loop.py`: `Loop()`, `className`/`desc`, `getFace`, `getType`. |
| 16 | `PyBr_ShellFaceTraverser.md` | `className()` literal fix (`"AcBrBrShellFaceTraverser"`). | `test_ShellFaceTraverser.py`: ctor, `getShell`/`getFace`, setters, `className`/`desc`. |
| 17 | `PyBr_ShellTraverser.md` | No binding change. | `test_ShellTraverser.py`: ctors, `getBrep`/`getShell`/`getShells`, `setBrep`/`setBrepAndShell`/`setShell`. |
| 18 | `PyBr_Shell.md` | No binding change. | `test_Shell.py`: `Shell()`, `getComplex`/`getType`, `className`/`desc`. |
| 19 | `PyBr_VertexLoopTraverser.md` | `className()` literal fix (`"AcBrBrVertexLoopTraverser"`). | `test_VertexLoopTraverser.py`: `getVertex`/`getLoop`/`setVertex`/`setLoop`/`setVertexAndLoop`, `className`/`desc`. |
| 20 | `PyBr_VertexTraverser.md` | No binding change. | `test_VertexTraverser.py`: ctors, `getBrep`/`getVertex`/`getVertexs`, `setBrep`/`setBrepAndVertex`/`setVertex`, `className`/`desc`. |
| 21 | `PyBr_Vertex.md` | No binding change. | `test_Vertex.py`: `Vertex()`, `getPoint()`, `className`/`desc` via vertex traverser. |
| 22 | `PyBr_VertexEdgeTraverser.md` | No binding change. | `test_VertexEdgeTraverser.py`: ctor, `getEdge`/`getVertex`, `setEdge`/`setVertex`, `className`/`desc`. |
| 23 | `PyBr_Hit.md` | Guards deferred. No C++ change. | `test_Hit.py`: `Hit()`, `getEntityHit/Entered/Associated`, `getPoint`, validation level, `brepChanged`, `isEqualTo`/`isNull`, `className`/`desc`. |
| 24 | `PyBr_Traverser.md` | Guards/default deferred. No C++ change. | `test_Traverser.py`: `done`/`next`/`restart`, `getValidationLevel`/`setValidationLevel` (1-arg only), `brepChanged`, `isEqualTo`/`isNull`, `className`/`desc` on derived traversers. |
| 25 | `PyBr_Element.md` | No binding change. | `test_Element.py`: `Element.className()`/`desc()` + `isinstance` on derived `Element2d` (do not instantiate `Element()` — `no_init` by design). |
| 26 | `PyBr_Element2d.md` | No binding change. | `test_Element2d.py`: `Element2d()`, `getNormal()`, `className`/`desc` via mesh traverser — only if Phase 0 found mesh data; else defer with evidence. |
| 27 | `PyBr_Element2dNodeTraverser.md` | No binding change. | `test_Element2dNodeTraverser.py`: ctor, `set/getElement`, `setElementTraverser`, `set/getNode`, `getSurfaceNormal`, `getParamPoint` — only if Phase 0 found mesh data; else defer. |
| 28 | `PyBr_MeshEntity.md` | No binding change. | `test_MeshEntity.py`: derived-instance `isNull`, `brepChanged`, validation level, `isEqualTo`, `getEntityAssociated`, `className`/`desc` — only if Phase 0 found a mesh instance; else defer. |
| 29 | `PyBr_Mesh.md` | No binding change. | `test_Mesh.py`: `Mesh.className()`/`desc()` + `isinstance` on derived `Mesh2d` (do not instantiate `Mesh()` — `no_init`). |
| 30 | `PyBr_Node.md` | No binding change. | `test_Node.py`: `Node.className`/`desc`, `getPoint()` via mesh traverser — only if Phase 0 found mesh data; else defer. |
| 31 | `PyBr_Mesh2dElement2dTraverser.md` | No binding change. | `test_Mesh2dElement2dTraverser.py`: ctor, `get/setMesh`, `get/setElement`, `setMeshAndElement`, `className`/`desc` — only if Phase 0 found mesh data; else defer. |
| 32 | `PyBr_Mesh2d.md` | Add `generate()` + new `PyBrMesh2dFilter` wrapper **only if Phase 0 go**; otherwise no C++ change and defer both findings with evidence. | `test_Mesh2d.py`: `Mesh2d()`, `className`/`desc`, `generate()` once bound (go case only). |

## Final validation (after commit 32)

1. Confirm 32 new commits on the branch, each pushed, `git status` clean.
2. `python AI/build_pyrx.py acad` (incremental, clean).
3. Run the full acad suite: `python AI/run_pyrx_tests.py --hosts acad --pyinit 0x1 --no-slow`
   and confirm the `test_PyBr` section passes. If that is too slow for
   iteration, the minimum acceptable gate is every new `test_<Class>.py`
   run via `--pytest-args` targeting `tests/test_core/test_PyBr/` — verify
   the runner accepts the path form first; do not silently drop tests.
4. Report: commits made, any deferred findings (with Phase-0 evidence),
   and any review finding found to be already fixed / stale in current code.

## Risks

- Stub regeneration rewrites all 11 ARX stubs; unrelated churn in
  `pyrx/*.pyi` must be inspected and, if not attributable to the binding
  change, the regeneration re-run before committing rather than committing
  foreign diffs.
- `getSurfaceAsTrimmedNurbs` ownership (Phase 0 item 3) — a wrong
  `delete[]` leaks or double-frees; verify against ARX2028 headers.
- `Mesh2d::generate` is the largest new surface (new wrapper class); it is
  gated on the Phase-0 probe precisely to avoid an untestable binding.
- A crash in AutoCAD (exit code 4 / missing log) aborts the whole scoped
  run; bisect by removing the newest test, never by rebuilding blindly.

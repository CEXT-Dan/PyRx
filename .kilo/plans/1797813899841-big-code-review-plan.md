# Big code review: Boost.Python bindings vs C++ (702 non-enum classes)

## Goal

Review every non-enum class in `AI/Data/classes_all.json` for (1) Boost.Python
signatures that do not match the C++ truth, and (2) dumb copy-paste errors in the
C++ implementation. Report-only: append recommendations to a log under
`AI/Data/`; fix nothing in this pass. Current suite passes but coverage is
incomplete (`AI/Data/classes_without_tests.json` / `tested_classes.json`), so a
passing test does not clear a class.

## Decisions (settled)

| Decision | Choice |
|---|---|
| Scope | 702 non-enum classes (`is_enum: false`) in `AI/Data/classes_all.json`. Enums (`_BoostPythonEnum`) excluded, recorded in log header. |
| Fix vs report | **Report only.** No edits to `PyRxCore/*.cpp|h` or `pyrx/*.pyi`. Findings carry a proposed fix for a later fix pass. |
| Ground truth | **C++ is truth**: wrapper body + underlying SDK call (`M:\Dev\ArxSdk`) > `.def()`/`init<>`/`arg()` target > hand-entered `DS.ARGS` doc strings > `.pyi` (generated from the compiled package via `gen_pyi.py`, so it can faithfully reproduce a wrong binding). A `.pyi` == `.def` match that both contradict C++ is still a finding. |
| Collection | Per-class shard files, coordinator merges into one log. Never parallel-append to a shared file. |
| Rollout | Pilot of 10 diverse classes first; fix prompt/schema; then batched parallel run with resumable state. |
| Schema | Fixed severity/category/verdict schema per shard (below); free-form prose is not acceptable. |
| Binding locator | Precomputed index (`review_index.json`) before any review; grep only as fallback. |

## Evidence found during planning

- `classes_all.json`: `{module, class, line, bases, is_enum}` where `line` is the
  **`.pyi` line**, not a C++ location. 14 modules, 14 top-level stubs `pyrx/*.pyi`.
- `.pyi` is generated: `gen_pyi.py` -> `pyrx/doc_utils/pyi_gen.py` from live
  Boost.Python introspection + `DS.ARGS` strings hand-entered in `PyRxCore/*.cpp`.
- Worked example of drift: `PyGe.Point3d` — `pyrx/PyGe.pyi:3685` `scaleBy(..., pnt="orgin")`
  (typo propagated from `PyRxCore/PyAcGe.cpp:1919` `DS.ARGS(...'orgin')`) while the
  real default is `arg("AcGePoint3d") = AcGePoint3dkOrigin()`; `__sub__` overload
  at `PyAcGe.cpp:1940` returns `AcGePoint3d`, `.pyi:3635` says `-> Vector3d`.
- Name variants confirmed: `PyRxCore/PyApDocManager.cpp:15-27` binds
  `.def("documentCreated", &PyApDocManagerReactor::documentCreatedWr, ...)`
  (`Wr` suffix); overloads use repeated `.def("set", ...)` with explicit
  `.def<Ret (C::*)(Args)>` templates (`PyAcGe.cpp:1927-1928`); free functions
  (`AcGePoint3dMirror`, `*ToString`, `*GetItem`) and `make_constructor` inits
  exist; many classes share one `.cpp` (`PyAcadDimension.cpp`, `PyAcDb.cpp`,
  `PyAcGe.cpp`); some bindings wrap SDK types directly (`class_<AcGePoint3d>`),
  others wrap `Py*` wrapper classes.
- **Caution:** `AI/scripts/list_untested_classes.py` writes to `AI/` (`OUT_DIR = ROOT/"AI"`),
  but the data files live in `AI/Data/`. Do not rerun it blindly — use the
  existing `AI/Data/classes_all.json` as input; if regeneration is ever needed,
  fix `OUT_DIR` first and diff before overwriting.

## Name-matching rules (subagents must apply before calling a mismatch)

1. `.def("foo", &X::foo)` — exact.
2. `.def("foo", &X::fooWr)` — `Wr` suffix stripped (reactor callbacks).
3. Overloads: repeated `.def("foo", ...)` / `.def<Ret (C::*)(Args)>` / multiple
   `init<...>()` / `make_constructor` — compare as a **set** vs the `@overload`
   set in the `.pyi`, including arity, types, defaults.
4. Free functions and static helpers bound by name.
5. `.def_readwrite` / `.def_property` / `add_static_property` vs `@property` /
   class attribute in `.pyi`.
6. Only bindings in **this class's own `class_<...>` chain**; inherited bindings
   belong to the base class's review — flag here only if shadowed/overridden.
   SDK header not found -> verdict `UNREVIEWABLE` / `INFO`, never guess.

## Tasks

### 0. Build the binding index (precondition for pilot)

- [ ] Create `AI/scripts/build_review_index.py` (stdlib only, mirroring
      `AI/scripts/list_untested_classes.py`): scan `PyRxCore/*.cpp` and `*.h` for
      `class_<...>("Name")`, `makePy*Wrapper()` functions, and `Py*` class
      definitions; emit `AI/Data/review_index.json` keyed by `module + class` ->
      `{binding_file, binding_line, wrapper_function, header, cpp_class}`.
      Handle: SDK-type bindings, `Py*` wrappers, `*Impl.cpp` split files,
      monolith files, duplicate class names across modules.
- [ ] Verify: every one of the 702 non-enum classes resolves to exactly one
      entry, or is listed explicitly as `missing` / `ambiguous` in the index.
      Do not proceed to pilot with silent gaps.

### 1. Pilot (10 classes) — calibrate before scaling

- [ ] Write `AI/PROMPT_review_class.md` (analogue of
      `AI/PROMPT_create_class_tests.md`): input = one `module + class + pyi line`
      from `classes_all.json` + index entry; steps = read `.pyi` slice (from
      `line` to next `class `), read only the `class_<...>` chain + cited wrapper
      bodies (never the whole `.cpp` — some chains are 700+ lines), apply the
      name-matching rules, compare param order/types/defaults/return across the
      four layers, inspect wrapper bodies against the SDK header, write one shard.
- [ ] Pilot set must include at least: a small value type with free functions /
      overloads / pickle / operators (`PyGe.Point3d`), a `Wr` reactor
      (`PyAp.DocManagerReactor`), an overload-heavy `no_init` class in a monolith
      (`PyAx.AcadDimension` family), a base class (`PyAx.AcadEntity`), an array
      type (`PyGe.Point3dArray`), and one class each from `PyBrx*` / `PySm` /
      `PyDb`. Pick the remaining slots from `classes_all.json` by module.
- [ ] Review all 10 shards as coordinator; correct the prompt/schema/index
      where they misfired; re-run any pilot class that was `UNREVIEWABLE` for a
      fixable reason. Only then scale.

### 2. Full run (remaining ~692 classes)

- [ ] Dispatch via the `Task` tool in parallel batches of 5-10 review subagents
      (`subagent_type: explore` — read-only is sufficient and safe). Each
      subagent receives exactly one class (prompt above) and writes exactly one
      shard: `AI/Data/review/<Module>_<Class>.md`. No subagent writes any other
      file.
- [ ] Coordinator maintains `AI/Data/review_state.json`:
      `{module, class, shard, verdict, reviewed_at}`. A class is done only when
      its shard exists and passes the schema check. On interruption, resume by
      skipping done classes; retry only missing/failed shards — never re-append.
- [ ] Shard schema (required, frontmatter + findings):
  ```markdown
  ---
  module: PyGe
  class: Point3d
  verdict: CLEAN | FINDINGS | UNREVIEWABLE
  pyi: pyrx/PyGe.pyi:<line>
  binding: PyRxCore/PyAcGe.cpp:<line>
  ---
  ## Findings
  - [SEVERITY] CATEGORY — file:line (binding side) vs file:line (C++/SDK side)
    Evidence: pyi says … / .def says … / C++ does …
    Proposed fix: …
  ```
  Severity: `BLOCKER` (wrong param/return/default, wrong member call, swapped
  args, wrong constant/variable returned), `WARNING` (missing/extra binding,
  property mismatch, DS.ARGS-only drift), `INFO` (style, doc, untested).
  Categories: `SIG_PYI_VS_DEF`, `SIG_DEF_VS_CPP`, `WRAPPER_BODY`,
  `DEFAULT`, `OVERLOAD`, `PROPERTY`, `MISSING_BINDING`, `EXTRA_BINDING`,
  `TEST_GAP` (context only, from `classes_without_tests.json` /
  `tested_classes.json` — never a defect by itself).
  Copy-paste checks in wrapper bodies: wrong receiver/member, swapped
  arguments, wrong enum/constant, wrong local returned, copy of a sibling
  overload's body, `DS.ARGS` doc-id/arg-name mismatch vs `arg()`.
- [ ] Large-class guard: if a `class_<...>` chain + cited bodies exceed a
      reasonable single-agent read, the subagent reviews the chain in slices
      and notes the slices in the shard; do not silently truncate.

### 3. Merge and verify

- [ ] Coordinator merges shards into `AI/Data/review_log.md` in
      `classes_all.json` order (module, then `line`), with a header: scope
      (702 non-enum, enums excluded), ground-truth hierarchy, date, counts by
      verdict and severity. Shards remain the source of truth; the log is derived.
- [ ] Completeness audit: shard count == 702, every non-enum class accounted
      for exactly once, no enum reviewed, no duplicate entries. Report
      `CLEAN` / `FINDINGS` / `UNREVIEWABLE` totals per module.
- [ ] Second pass on `BLOCKER`s only: an independent subagent re-checks each
      BLOCKER against the SDK header before it stays in the log. Downgrade or
      annotate any that do not reproduce.
- [ ] Spot-check 3 random shards by re-reading the cited files manually.

### Out of scope for this pass

- Fixing any C++ / `.pyi` / test code, rebuilding (`AI/build_pyrx.py`), or
  re-running the CAD test suite (`AI/run_pyrx_tests.py`) — no code changes, so
  nothing to validate by build. A separate fix pass consumes `review_log.md`,
  then rebuilds + runs the scoped/full suite per `AI/README.md`.

## Risks

- `.pyi` generated from the compiled package: if the binary is stale, `.pyi`
  may lag the source. Treat `.pyi` vs `.def` drift as a finding and note
  possible staleness; never "fix" by trusting `.pyi`.
- SDK headers (`M:\Dev\ArxSdk`) may be absent on some machines — affected
  classes become `UNREVIEWABLE`, not clean.
- Duplicate class names across modules (e.g. `PyBrx`/`PyBrxBim`/`PyBrxCv`
  share `test_Brx`) — index and state are keyed by `module + class`, never by
  name alone.
- Parallel `Task` subagents are internal only (no worktrees); shard-per-class
  writes keep them isolated.

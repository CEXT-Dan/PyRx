# Generic prompt: review one class (binding vs C++ vs SDK)

Copy the prompt below, replace `<Module>`, `<ClassName>`, and the index entry, and hand it to a review subagent.
It assumes this repo (PyRx) and the conventions in `AI/README.md` and `.kilo/plans/1797813899841-big-code-review-plan.md`.
**Report-only:** write exactly one shard file. Never edit `PyRxCore/`, `pyrx/`, or tests.

---

## PROMPT (copy from here)

Review the class **`<ClassName>`** in module **`<Module>`** for Boost.Python binding
vs C++ signature mismatches and copy-paste errors in the C++ implementation.

**Inputs (given by coordinator — do not re-derive from scratch)**
- `AI/Data/classes_all.json` entry: `module`, `class`, `line` (`.pyi` line only).
- Index entry from `AI/Data/review_index.json` (`entries[]`): `binding_file`,
  `binding_line`, `wrapper_function`, `header`, `cpp_class`, `binding_name`.
  If the index entry has `variants`, review each listed line — they are
  preprocessor variants of the same binding; report drift between variants as a finding.
  If `binding_kind` is `exception_registration`, there is no `class_<...>` chain:
  review the `PyErr_NewException` registration instead.

**Steps**
1. Read the `.pyi` slice: `pyrx/<Module>.pyi` from `line` to the next `class ` (or EOF).
2. Read **only** this class's `class_<...>` chain in `binding_file` starting at
   `binding_line` (through the closing `;` / end of the `.def` chain), plus the
   wrapper bodies it cites (by name, in the same file or `header`).
   Do **not** read the whole `.cpp` — chains can be 700+ lines. If the chain +
   cited bodies exceed a reasonable read, review in slices and note the slices
   in the shard; never silently truncate.
3. Read the wrapper class declaration in `header` (if any) and, for every SDK
   call a wrapper body makes, the corresponding declaration in `M:\Dev\ArxSdk`
   (search `M:\Dev\ArxSdk\**\*.h` for the class/method). SDK header not found →
   verdict `UNREVIEWABLE` for that item, never guess.
4. Apply the name-matching rules (plan § "Name-matching rules"): `Wr` suffix
   stripped; overloads compared as a **set** vs the `@overload` set (arity,
   types, defaults); free functions / static helpers bound by name;
   `.def_readwrite` / `.def_property` / `add_static_property` vs `@property` /
   class attribute; only bindings in **this** class's own `class_<...>` chain —
   inherited bindings belong to the base class; flag here only if shadowed/overridden.
5. Compare param order/types/defaults/return across the four layers:
   wrapper body (highest truth) → `.def()`/`init<>`/`arg()` → hand-entered
   `DS.ARGS` doc strings → `.pyi` (lowest; it is generated from the binary, so
   `.pyi` == `.def` can both contradict C++ and still be a finding).
   A passing CAD test does **not** clear a class.
6. Copy-paste checks in wrapper bodies: wrong receiver/member, swapped
   arguments, wrong enum/constant, wrong local returned, copy of a sibling
   overload's body, `DS.ARGS` doc-id/arg-name mismatch vs `arg()`.
   Check `classes_without_tests.json` / `tested_classes.json` for `TEST_GAP`
   context only — never a defect by itself.

**Output — exactly one shard: `AI/Data/review/<Module>_<ClassName>.md`**

```markdown
---
module: <Module>
class: <ClassName>
verdict: CLEAN | FINDINGS | UNREVIEWABLE
pyi: pyrx/<Module>.pyi:<line>
binding: <binding_file>:<binding_line>
---
## Findings
- [SEVERITY] CATEGORY — file:line (binding side) vs file:line (C++/SDK side)
  Evidence: pyi says … / .def says … / C++ does …
  Proposed fix: …
```

- Verdict `CLEAN`: no findings of any severity. `FINDINGS`: ≥1 WARNING or BLOCKER.
  `UNREVIEWABLE`: SDK header or wrapper body could not be located.
- Severity: `BLOCKER` (wrong param/return/default, wrong member call, swapped
  args, wrong constant/variable returned), `WARNING` (missing/extra binding,
  property mismatch, `DS.ARGS`-only drift), `INFO` (style, doc, untested).
- Categories: `SIG_PYI_VS_DEF`, `SIG_DEF_VS_CPP`, `WRAPPER_BODY`, `DEFAULT`,
  `OVERLOAD`, `PROPERTY`, `MISSING_BINDING`, `EXTRA_BINDING`, `TEST_GAP`.
- If no findings, write `## Findings` followed by `- None.`
- Return a one-line summary to the coordinator: verdict + finding count.

**Hard rules**
- Report-only. Do not fix, rebuild, or run the CAD suite.
- Every finding must cite `file:line` on **both** sides of the mismatch.
- Use the dedicated read/search tools; do not use `grep`/`rg` on the PowerShell shell.
- Write only the one shard file for your class — no other file.

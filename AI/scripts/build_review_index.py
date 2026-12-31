#!/usr/bin/env python3
"""Build the binding index for the big code review (report-only pass).

Scans PyRxCore/*.cpp and *.h for Boost.Python ``class_<...>("Name")``
bindings. Wrapper naming is inconsistent (``makePy*Wrapper()``,
``makePyDbTransactionManager()``, ``makeBrxBimBuilding()``, ...), so
detection is definition-based: any top-level function whose body contains
a ``class_<`` is a binding function, and its Python module is resolved
from ``BOOST_PYTHON_MODULE(PyX)`` call sites (directly or through a
helper function). Bindings in no module's call graph are reported as
``unregistered_bindings`` instead of being silently assigned a module.

Stdlib only. Writes ``AI/Data/review_index.json``:
    {"entries": [...], "missing": [...], "ambiguous": [...],
     "unregistered_bindings": [...], "extra_bindings": [...],
     "summary": {...}}
Entry: {module, class, pyi_line, binding_file, binding_line,
        wrapper_function, header, cpp_class, binding_name}
``missing`` - non-enum classes with no (registered) binding found.
``ambiguous`` - non-enum classes with >1 registered binding.
Run:  py AI/scripts/build_review_index.py
"""

from __future__ import annotations

import json
import re
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
CORE_DIR = ROOT / "PyRxCore"
DATA_DIR = ROOT / "AI" / "Data"
CLASSES_PATH = DATA_DIR / "classes_all.json"
OUT_PATH = DATA_DIR / "review_index.json"

MODULE_RE = re.compile(r"BOOST_PYTHON_MODULE\s*\(\s*(\w+)\s*\)")
# Top-level function definition start: return-type + name + '(', no ';'.
# Trailing // comments allowed (e.g. `void f() //TODO`).
FUNC_START_RE = re.compile(
    r"^(?:static\s+|inline\s+|virtual\s+|explicit\s+|constexpr\s+)*"
    r"[\w:<>&\*\[\]]+\s+(\w+)\s*\([^;]*?\)\s*(?:noexcept\s*)?(?:\{|//.*)?$"
)
CONTROL_WORDS = {"if", "for", "while", "switch", "return", "sizeof", "catch"}
CALL_RE = re.compile(r"(?<![\w:.])(\w+)\s*\(\s*\)")
CLASS_DEF_RE = re.compile(r"^\s*(?:class|struct)\s+(\w+)\b")


def split_class_template(line: str) -> tuple[str, str] | None:
    """Parse ``class_<T, ...>("Name")`` -> (first template arg, Name)."""
    m = re.search(r"class_\s*<", line)
    if not m:
        return None
    _i = m.start() #AI check unused
    j = m.end()
    depth, k = 1, j
    while k < len(line) and depth:
        if line[k] == "<":
            depth += 1
        elif line[k] == ">":
            depth -= 1
        k += 1
    if depth:
        return None
    inner = line[j : k - 1]
    d, first = 0, inner
    for idx, ch in enumerate(inner):
        if ch == "<":
            d += 1
        elif ch == ">":
            d -= 1
        elif ch == "," and d == 0:
            first = inner[:idx]
            break
    m = re.match(r"\(\s*\"([^\"]+)\"", line[k:].lstrip())
    return (first.strip(), m.group(1)) if m else None


def parse_functions(lines: list[str]) -> list[dict]:
    """Extract top-level functions with brace-depth body tracking."""
    funcs = []
    i = 0
    while i < len(lines):
        line = lines[i]
        mod = MODULE_RE.search(line)
        name = None
        if mod:
            name = f"BOOST_PYTHON_MODULE({mod.group(1)})"
        else:
            fm = FUNC_START_RE.match(line)
            if fm and fm.group(1) not in CONTROL_WORDS and ";" not in line.split("//", 1)[0]:
                name = fm.group(1)
        if name is None:
            i += 1
            continue
        # Find the opening '{' (signature line or within the next 5
        # lines), then scan from there until brace depth returns to zero.
        opening = next(
            (j for j in range(i, min(len(lines), i + 6)) if "{" in lines[j]), None
        )
        if opening is None:
            i += 1
            continue
        depth, end = 0, opening
        while end < len(lines):
            depth += lines[end].count("{") - lines[end].count("}")
            if depth <= 0:
                break
            end += 1
        body = lines[i : end + 1]
        funcs.append(
            {
                "name": name,
                "start": i + 1,
                "end": end + 1,
                "calls": {c for c in CALL_RE.findall("\n".join(body)) if c != name},
                "bindings": [
                    {"cpp_class": parsed[0], "binding_name": parsed[1], "line": i + off + 1}
                    for off, bl in enumerate(body)
                    if (parsed := split_class_template(bl))
                ],
            }
        )
        i = end + 1
    return funcs


def build_header_index() -> dict[str, list[str]]:
    index: dict[str, list[str]] = {}
    for path in sorted(CORE_DIR.glob("*.h")):
        for line in path.read_text(encoding="utf-8", errors="ignore").splitlines():
            m = CLASS_DEF_RE.match(line)
            if m:
                index.setdefault(m.group(1), []).append(path.name)
    return index


def main() -> None:
    classes = json.loads(CLASSES_PATH.read_text(encoding="utf-8"))
    in_scope = [c for c in classes if not c["is_enum"]]
    header_index = build_header_index()

    all_funcs: list[dict] = []
    for path in sorted(CORE_DIR.glob("*.cpp")):
        for f in parse_functions(path.read_text(encoding="utf-8", errors="ignore").splitlines()):
            all_funcs.append({**f, "file": path.name})
    by_name: dict[str, dict] = {}
    for f in all_funcs:
        by_name.setdefault(f["name"], f)

    # Module -> set of binding functions, via BFS over calls from module
    # blocks (direct or through helper functions). Bindings written
    # directly inside a BOOST_PYTHON_MODULE block belong to that module.
    func_module: dict[str, str] = {}
    for f in all_funcs:
        if f["name"].startswith("BOOST_PYTHON_MODULE("):
            module = f["name"][len("BOOST_PYTHON_MODULE(") : -1]
            if f["bindings"]:
                func_module.setdefault(f["name"], module)
            seen, queue = set(), list(f["calls"])
            while queue:
                callee = queue.pop()
                if callee in seen:
                    continue
                seen.add(callee)
                target = by_name.get(callee)
                if target is None:
                    continue
                if target["bindings"]:
                    func_module.setdefault(target["name"], module)
                else:
                    queue.extend(target["calls"])

    bindings = []
    for f in all_funcs:
        for b in f["bindings"]:
            bindings.append(
                {
                    "cpp_class": b["cpp_class"],
                    "binding_name": b["binding_name"],
                    "line": b["line"],
                    "file": f["file"],
                    "wrapper_function": f["name"],
                    "module": func_module.get(f["name"]),
                }
            )

    by_key: dict[tuple[str, str], list[dict]] = {}
    for b in bindings:
        if b["module"]:
            by_key.setdefault((b["module"], b["binding_name"]), []).append(b)

    def cand(b: dict) -> dict:
        return {
            "binding_name": b["binding_name"],
            "binding_file": f"PyRxCore/{b['file']}",
            "binding_line": b["line"],
            "wrapper_function": b["wrapper_function"],
            "cpp_class": b["cpp_class"],
        }

    # Exception classes registered via PyErr_NewException (no class_<),
    # e.g. PyDb.ErrorStatusException in PyException.cpp.
    exc_re = re.compile(r'constexpr const char\* name = "(\w+)";')
    qual_re = re.compile(r'constexpr const char\* qualifiedName = "(\w+)\.(\w+)";')
    n_before_exc = len(bindings)
    for path in sorted(CORE_DIR.glob("*.cpp")):
        lines = path.read_text(encoding="utf-8", errors="ignore").splitlines()
        for lineno, line in enumerate(lines, start=1):
            m = exc_re.search(line)
            if m and lineno + 1 <= len(lines) and (q := qual_re.search(lines[lineno])):
                bindings.append(
                    {
                        "cpp_class": m.group(1),
                        "binding_name": m.group(1),
                        "line": lineno,
                        "file": path.name,
                        "wrapper_function": None,
                        "module": q.group(1),
                        "binding_kind": "exception_registration",
                    }
                )
    for b in bindings[n_before_exc:]:
        if b["module"]:
            by_key.setdefault((b["module"], b["binding_name"]), []).append(b)

    entries, missing, ambiguous = [], [], []
    for c in in_scope:
        hits = by_key.get((c["module"], c["class"]), [])
        # Preprocessor variants: same wrapper binding the same name under
        # #if/#else (e.g. PyGi.Polyline base differs per target). One entry.
        if len(hits) > 1 and len({(h["file"], h["wrapper_function"]) for h in hits}) == 1:
            hits = [hits[0] | {"variants": [h["line"] for h in hits[1:]]}]
        if not hits:
            missing.append({"module": c["module"], "class": c["class"], "pyi_line": c["line"]})
        elif len(hits) > 1:
            ambiguous.append(
                {"module": c["module"], "class": c["class"], "pyi_line": c["line"],
                 "candidates": [cand(h) for h in hits]}
            )
        else:
            h = hits[0]
            header_candidates = header_index.get(h["cpp_class"], [])
            header = None
            if header_candidates:
                stem = Path(h["file"]).stem
                header = next(
                    (x for x in header_candidates
                     if Path(x).stem in (stem, stem + "Impl")),
                    header_candidates[0],
                )
            entry = {
                "module": c["module"],
                "class": c["class"],
                "pyi_line": c["line"],
                "binding_file": f"PyRxCore/{h['file']}",
                "binding_line": h["line"],
                "wrapper_function": h["wrapper_function"],
                "header": f"PyRxCore/{header}" if header else None,
                "cpp_class": h["cpp_class"],
                "binding_name": h["binding_name"],
            }
            if "variants" in h:
                entry["variants"] = h["variants"]
            if "binding_kind" in h:
                entry["binding_kind"] = h["binding_kind"]
            entries.append(entry)

    scope_keys = {(c["module"], c["class"]) for c in in_scope}
    unregistered = [cand(b) | {"module": None} for b in bindings if not b["module"]]
    unregistered.sort(key=lambda e: (e["binding_file"], e["binding_line"]))
    extra = [cand(b) | {"module": b["module"]} for b in bindings
             if b["module"] and (b["module"], b["binding_name"]) not in scope_keys]
    extra.sort(key=lambda e: (e["module"], e["binding_name"], e["binding_file"], e["binding_line"]))
    entries.sort(key=lambda e: (e["module"], e["pyi_line"]))
    missing.sort(key=lambda e: (e["module"], e["pyi_line"]))
    ambiguous.sort(key=lambda e: (e["module"], e["pyi_line"]))

    payload = {
        "entries": entries,
        "missing": missing,
        "ambiguous": ambiguous,
        "unregistered_bindings": unregistered,
        "extra_bindings": extra,
        "summary": {
            "non_enum_classes": len(in_scope),
            "resolved": len(entries),
            "missing": len(missing),
            "ambiguous": len(ambiguous),
            "unregistered_bindings": len(unregistered),
            "total_bindings_scanned": len(bindings),
            "extra_bindings": len(extra),
            "enums_excluded": sum(1 for c in classes if c["is_enum"]),
        },
    }
    DATA_DIR.mkdir(parents=True, exist_ok=True)
    OUT_PATH.write_text(json.dumps(payload, indent=2) + "\n", encoding="utf-8")
    print(json.dumps(payload["summary"], indent=2))
    print(f"Wrote {OUT_PATH}")


if __name__ == "__main__":
    main()

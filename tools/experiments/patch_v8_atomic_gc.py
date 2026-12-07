#!/usr/bin/env python3
"""Vita GC lab: only the pinned Cobalt V8 startup flag list is changed."""
from pathlib import Path
import subprocess
import sys
import tempfile

REV = "762d9bfda894dd22cc5d47200f9994c3027514eb"
ANCHOR = '      "--novalidate_asm",\n  };'
FLAGS = ("--single-threaded-gc", "--noincremental_marking")
REL = Path("cobalt/script/v8c/isolate_fellowship.cc")
DEFS = Path("v8/src/flags/flag-definitions.h")
JIT = 'kV8CommandLineFlags.push_back("--jitless")'

def patch_text(code, definitions):
    for token in ("DEFINE_BOOL(single_threaded_gc,", "DEFINE_BOOL(incremental_marking,"):
        if token not in definitions:
            raise ValueError("missing V8 flag definition: " + token)
    if code.count(ANCHOR) != 1 or any('"' + f + '"' in code for f in FLAGS):
        raise ValueError("unrecognized or already patched flags")
    if JIT not in code:
        raise ValueError("JIT configuration anchor missing")
    replacement = '      "--novalidate_asm",\n' + "".join('      "' + f + '",\n' for f in FLAGS) + '  };'
    return code.replace(ANCHOR, replacement, 1)

def self_test():
    code = "prefix\n" + ANCHOR + "\n" + JIT + "\nsuffix\n"
    defs = "DEFINE_BOOL(single_threaded_gc, false, x)\nDEFINE_BOOL(incremental_marking, true, y)"
    changed = patch_text(code, defs)
    assert all(changed.count('"' + f + '"') == 1 for f in FLAGS)
    assert changed.replace('      "--single-threaded-gc",\n', '').replace('      "--noincremental_marking",\n', '') == code
    for bad_code, bad_defs in ((changed, defs), (code, ""), (code.replace(JIT, ""), defs), (code + ANCHOR, defs)):
        try:
            patch_text(bad_code, bad_defs)
        except ValueError:
            continue
        raise AssertionError("invalid source was accepted")
    print("PASS: GC flags only; refuses missing definitions, missing JIT, duplicate anchor and repeat patch")

def main():
    if sys.argv[1:] == ["--self-test"]:
        self_test()
        return
    if len(sys.argv) != 2:
        raise SystemExit("usage: patch_v8_atomic_gc.py COBALT_ROOT | --self-test")
    root = Path(sys.argv[1])
    actual = subprocess.check_output(["git", "-C", str(root), "rev-parse", "HEAD"], text=True).strip()
    if actual != REV:
        raise SystemExit("unexpected Cobalt revision: " + actual)
    path = root / REL
    code = path.read_text(encoding="utf-8")
    changed = patch_text(code, (root / DEFS).read_text(encoding="utf-8"))
    path.write_text(changed, encoding="utf-8")
    print("V8_ATOMIC_GC_LAB flags=" + " ".join(FLAGS))

if __name__ == "__main__":
    main()

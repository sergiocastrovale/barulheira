#!/usr/bin/env python3
"""Looks for new instructions in code that also runs on older processors.

    check_fast.py PROGRAM [PROGRAM...]

The circuits exist twice, and the version in the namespace barulheira_fast uses AVX2 (core/Fast.h). If any other
function did, the plugin would crash on a processor without it. JUCE has a few such functions too, with AVX2 in
their names, and knows when to call them. Needs objdump, and a program with its symbols.
"""
import re
import subprocess
import sys


def new_instructions(program):
    """Functions with AVX instructions, which all begin with a v, and how many functions there are of both kinds."""
    dump = subprocess.Popen(["objdump", "-d", "-C", "--no-show-raw-insn", program], stdout=subprocess.PIPE, text=True)
    name, guilty, fast, other = "", {}, 0, 0

    for line in dump.stdout:
        if start := re.match(r"^[0-9a-f]+ <(.*)>:$", line):
            name = start[1]
            if "barulheira_fast" in name:
                fast += 1
            else:
                other += 1
        elif "barulheira_fast" not in name and "AVX2" not in name and re.match(r"^\s+[0-9a-f]+:\s+v[a-z0-9]+\s.*%[xyz]mm", line):
            guilty.setdefault(name, line.split(":", 1)[1].strip())

    if dump.wait() != 0:
        sys.exit(f"cannot read {program}")
    return guilty, fast, other


failed = False
for program in sys.argv[1:]:
    guilty, fast, other = new_instructions(program)
    print(f"{program}: {fast} fast functions, {other} others, {len(guilty)} of those with new instructions")
    for name, instruction in list(guilty.items())[:20]:
        print(f"    {name[:150]}: {instruction}")
    failed |= bool(guilty) or fast == 0

sys.exit(failed or len(sys.argv) < 2)

# SPDX-License-Identifier: GPL-3.0-only
from pathlib import Path
import os
import subprocess
import tempfile
import unittest

ROOT = Path(__file__).resolve().parents[1]


class BreakTransport(unittest.TestCase):
    def test_clock_overlap_and_seek(self):
        with tempfile.TemporaryDirectory() as tmp:
            def run(*args):
                subprocess.run(args, cwd=ROOT, check=True)
            ref = Path(tmp) / "reference.o"
            dsp = Path(tmp) / "dsp.o"
            run(os.getenv("CC", "cc"), "-O1", "-c", "tests/break_reference.c", "-o", ref)
            cpp = [os.getenv("CXX", "c++"), "-std=c++17", "-O1", "-Isrc", "-Icore/src"]
            run(*cpp, "-c", "core/src/rhythmer/engine/break_manipulator.cpp", "-o", dsp)
            for test in ("break_bounds", "break_clock", "break_overlap", "break_hold", "break_seek_reference"):
                exe = Path(tmp) / test
                run(*cpp, "tests/" + test + ".cpp", dsp, ref, "-o", exe)
                if test == "break_seek_reference":
                    for tick in (0, 240, 960, 3840):
                        run(exe, str(tick))
                else:
                    run(exe)


if __name__ == "__main__":
    unittest.main()

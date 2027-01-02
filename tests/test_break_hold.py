import sys
import os, subprocess, unittest
from pathlib import Path
class BreakHoldTests(unittest.TestCase):
 def test_live_holds_and_recorded_gates(self):
  root=Path(__file__).resolve().parents[1]
  (root/'build').mkdir(exist_ok=True)
  subprocess.run(['c++','-std=c++17','-O1','-g','-fsanitize=address,undefined','-fno-omit-frame-pointer','-Iruntime/core/src','-Iruntime/src','-Iruntime/sdk/sample-plugin-sdk/host/include','tests/break_hold.cpp','runtime/core/src/rhythmer/engine/break_manipulator.cpp','-o','build/break-hold-test'],cwd=root,check=True)
  subprocess.run(['build/break-hold-test'],cwd=root,env=dict(os.environ,ASAN_OPTIONS=("halt_on_error=1" if sys.platform == "darwin" else "detect_leaks=1:halt_on_error=1"),UBSAN_OPTIONS='halt_on_error=1'),check=True,timeout=120)

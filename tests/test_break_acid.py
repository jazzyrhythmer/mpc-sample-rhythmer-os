import sys
import os,subprocess,unittest
from pathlib import Path
class BreakAcidTests(unittest.TestCase):
 def test_original_performance_and_acid(self):
  root=Path(__file__).resolve().parents[1]
  (root/'build').mkdir(exist_ok=True)
  flags=['-O1','-g','-fsanitize=address,undefined','-fno-omit-frame-pointer']
  subprocess.run(['cc',*flags,'-fno-sanitize=shift','-c','tests/break_reference.c','-o','build/break-reference.o'],cwd=root,check=True)
  subprocess.run(['cc',*flags,'-c','tests/acid_reference.c','-o','build/acid-reference.o'],cwd=root,check=True)
  subprocess.run(['c++','-std=c++17',*flags,'-Iruntime/core/src','-Iruntime/src','-Iruntime/sdk/sample-plugin-sdk/host/include','tests/break_acid.cpp','runtime/core/src/rhythmer/engine/break_manipulator.cpp','runtime/core/src/rhythmer/model/acid_gen.cpp','runtime/core/src/rhythmer/model/pattern.cpp','build/break-reference.o','build/acid-reference.o','-lm','-o','build/break-acid-test'],cwd=root,check=True)
  subprocess.run(['build/break-acid-test'],cwd=root,env=dict(os.environ,ASAN_OPTIONS=("halt_on_error=1" if sys.platform == "darwin" else "detect_leaks=1:halt_on_error=1"),UBSAN_OPTIONS='halt_on_error=1'),check=True,timeout=120)

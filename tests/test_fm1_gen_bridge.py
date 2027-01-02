import subprocess,unittest
from pathlib import Path
class Fm1OriginalGenTests(unittest.TestCase):
 def test_original_seed_streams_and_four_tracks(self):
  root=Path(__file__).resolve().parents[1]
  (root/'build').mkdir(exist_ok=True)
  subprocess.run(['cc','-O1','-w','-DFM1_HOST_TEST=1','-Iruntime/fm1-gen/generated','-Iruntime/fm1-gen/firmware/src','-Iruntime/fm1-gen/tests','-c','runtime/fm1-gen/bridge.c','-o','build/fm1-gen.o'],cwd=root,check=True)
  binary=root/'build/fm1-gen-check'
  subprocess.run(['cc','-O1','-Iruntime/fm1-gen','tests/fm1_gen_bridge_test.c','build/fm1-gen.o','-lm','-o',str(binary)],cwd=root,check=True)
  subprocess.run([str(binary)],cwd=root,check=True,timeout=120)

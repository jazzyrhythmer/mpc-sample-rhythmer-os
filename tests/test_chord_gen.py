import sys
import os
from pathlib import Path
import subprocess
import tempfile
import unittest
ROOT=Path(__file__).resolve().parents[1]
class ChordGenTests(unittest.TestCase):
    def test_harmony_context_and_files(self):
        with tempfile.TemporaryDirectory() as tmp:
            binary=str(Path(tmp)/"chord-test")
            sources=["tests/chord_gen.cpp","runtime/core/src/rhythmer/model/chord_gen.cpp",'runtime/core/src/rhythmer/model/project_file.cpp','runtime/core/src/rhythmer/model/project.cpp','runtime/core/src/rhythmer/model/kit_effects.cpp','runtime/core/src/rhythmer/model/note_fx.cpp','runtime/core/src/rhythmer/engine/effect_info.cpp',"runtime/core/src/rhythmer/model/pattern.cpp","runtime/core/src/rhythmer/engine/engine_info.cpp","runtime/core/src/rhythmer/model/print.cpp","runtime/core/src/rhythmer/model/gen8.cpp","runtime/core/src/rhythmer/model/break_gen.cpp"]
            subprocess.run([os.environ.get("CXX","c++"),"-std=c++17","-O1","-g1","-fsanitize=address,undefined","-fno-omit-frame-pointer","-Wall","-Wextra","-Werror",'-Iruntime/core/src','-Iruntime/src','-Iruntime/sdk/sample-plugin-sdk/host/include',"-Iruntime/base/src",*sources,"-o",binary],cwd=ROOT,check=True)
            subprocess.run([binary],cwd=ROOT,env=dict(os.environ,ASAN_OPTIONS=("halt_on_error=1" if sys.platform == "darwin" else "detect_leaks=1:halt_on_error=1"),UBSAN_OPTIONS="halt_on_error=1"),check=True,timeout=180)

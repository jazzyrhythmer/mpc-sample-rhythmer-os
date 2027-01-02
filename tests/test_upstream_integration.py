import sys
import os,subprocess,tempfile,unittest
from pathlib import Path
class UpstreamIntegrationTests(unittest.TestCase):
    def test_custom_and_upstream_state_and_control_ids(self):
        root=Path(__file__).resolve().parents[1]
        with tempfile.TemporaryDirectory() as directory:
            binary=Path(directory)/'integration'
            subprocess.run(['c++','-std=c++17','-O1','-g1','-fsanitize=address,undefined','-fno-omit-frame-pointer',
                            '-Wall','-Wextra','-Werror','-Iruntime/core/src','-Iruntime/src','-Iruntime/sdk/sample-plugin-sdk/host/include','-Iruntime/base/src','tests/upstream_integration.cpp',
                            'runtime/core/src/rhythmer/model/project_file.cpp','runtime/core/src/rhythmer/model/project.cpp','runtime/core/src/rhythmer/model/kit_effects.cpp','runtime/core/src/rhythmer/model/note_fx.cpp','runtime/core/src/rhythmer/engine/effect_info.cpp','runtime/core/src/rhythmer/model/pattern.cpp',
                            'runtime/core/src/rhythmer/engine/engine_info.cpp','runtime/core/src/rhythmer/model/print.cpp','-o',str(binary)],cwd=root,check=True)
            subprocess.run([str(binary)],cwd=root,check=True,timeout=60,
                           env=dict(os.environ,ASAN_OPTIONS=("halt_on_error=1" if sys.platform == "darwin" else "detect_leaks=1:halt_on_error=1"),UBSAN_OPTIONS='halt_on_error=1'))

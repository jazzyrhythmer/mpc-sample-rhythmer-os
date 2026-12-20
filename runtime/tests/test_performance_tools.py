"""Host regression tests for the private performance candidate, independent of JUCE."""
import os
from pathlib import Path
import subprocess
import tempfile
import unittest

ROOT = Path(__file__).resolve().parents[1]


class PerformanceTests(unittest.TestCase):
    def run_fixture(self, name, models, engines=()):
        with tempfile.TemporaryDirectory() as temp:
            exe = Path(temp) / name
            sources = [ROOT / 'tests' / (name + '.cpp')]
            for group, names in [('model', models), ('engine', engines)]:
                sources.extend(ROOT / 'core/src/rhythmer' / group / (unit + '.cpp') for unit in names)
            subprocess.run([os.environ.get('CXX', 'c++'), '-std=c++17', '-O0',
                            '-Isrc', '-Icore/src', '-Ibase/src', *sources, '-o', exe],
                           cwd=ROOT, check=True)
            subprocess.run([exe], cwd=temp, check=True, timeout=90)

    def test_lanes_capture_mix_and_song(self):
        self.run_fixture('performance_tools', ['pattern'])

    def test_manual_and_recovery_roundtrip(self):
        self.run_fixture('performance_project',
                         ['project_file', 'pattern', 'project', 'print', 'note_fx', 'kit_effects',
                          'gen8', 'break_gen', 'chord_gen'], ['engine_info', 'effect_info'])


if __name__ == '__main__':
    unittest.main()

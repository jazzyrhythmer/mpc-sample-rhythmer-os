# SPDX-License-Identifier: AGPL-3.0-only
# Copyright (C) 2026 Kerem Kilic (Ellic Studio)
"""Rhythmer's tests that need its shell (the core's own are core/tests), built for the host."""
from concurrent.futures import ThreadPoolExecutor
import os
from pathlib import Path
import subprocess
import sys
import tempfile
import unittest

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tests"))
from sources import source  # noqa: E402
SOURCES = ["src/rhythmer/engine/engine_info.cpp", "src/rhythmer/engine/engine_host.cpp", "src/rhythmer/engine/channel_strip.cpp", "src/rhythmer/engine/looper.cpp",
           "src/rhythmer/shell/bindings.cpp", "src/rhythmer/shell/spectrum_view.cpp", "src/rhythmer/shell/loop_sheet.cpp", "src/rhythmer/engine/effects.cpp", "src/rhythmer/engine/effects_extra.cpp", "src/rhythmer/engine/master_comp.cpp", "src/rhythmer/engine/effect_info.cpp", "src/rhythmer/engine/macros.cpp",
           "src/rhythmer/engine/sampler.cpp", "src/rhythmer/engine/sample_data.cpp", "src/rhythmer/engine/onsets.cpp", "src/rhythmer/engine/auto_chop.cpp", "src/rhythmer/engine/root_find.cpp", "src/rhythmer/engine/sfz.cpp", "src/rhythmer/engine/keygroup.cpp", "src/rhythmer/engine/exs.cpp", "src/rhythmer/engine/sf2.cpp", "src/rhythmer/engine/dspreset.cpp", "src/rhythmer/engine/stream_pager.cpp", "src/rhythmer/engine/render_pool.cpp", "src/rhythmer/shell/sample_cache.cpp",
           "src/rhythmer/model/project.cpp", "src/rhythmer/model/project_file.cpp", "src/rhythmer/model/kit_effects.cpp", "src/rhythmer/model/pattern.cpp", "src/rhythmer/model/note_edits.cpp", "src/rhythmer/model/note_fx.cpp", "src/rhythmer/model/smf.cpp", "src/rhythmer/model/generators.cpp", "src/rhythmer/engine/note_fx.cpp", "src/rhythmer/engine/punch.cpp", "src/rhythmer/engine/print_render.cpp", "src/rhythmer/engine/print_player.cpp", "src/rhythmer/engine/audio_player.cpp", "src/rhythmer/model/print.cpp", "src/rhythmer/engine/punch_mpc.cpp", "src/rhythmer/engine/pad_fx_info.cpp", "src/rhythmer/engine/flex_shapes.cpp", "src/rhythmer/engine/stock_pad.cpp", "src/rhythmer/engine/stock_comp.cpp", "src/rhythmer/engine/stock_vibrato.cpp", "src/rhythmer/engine/stock_pad_fx.cpp", "src/rhythmer/engine/stock_air.cpp", "src/rhythmer/engine/stock_spring_ir.cpp", "src/rhythmer/engine/stock_akai.cpp", "src/rhythmer/engine/stock_flavour.cpp", "src/rhythmer/engine/stock_granulator.cpp", "src/rhythmer/engine/stock_knob_fx.cpp", "src/rhythmer/shell/mpc_effect_state.cpp", "src/rhythmer/shell/stock_vst2.cpp", "src/rhythmer/shell/xpj_document.cpp", "src/rhythmer/model/sound_file.cpp",
           "src/rhythmer/shell/page_stack.cpp", "src/rhythmer/shell/button_jobs.cpp", "src/rhythmer/shell/roll.cpp",
           "src/rhythmer/shell/shift_pad_jobs.cpp", "src/rhythmer/shell/fader_job.cpp", "src/rhythmer/shell/midi_route.cpp", "src/rhythmer/shell/mtc_in.cpp",
           "src/rhythmer/shell/undo_scope.cpp", "src/rhythmer/shell/note_fx_jobs.cpp", "src/rhythmer/shell/project_kits.cpp", "src/rhythmer/shell/card_access.cpp", "src/rhythmer/shell/t9.cpp",
           "src/rhythmer/shell/pad_lights.cpp", "src/rhythmer/plugin/nam.cpp", "src/rhythmer/shell/xpm_write.cpp", "src/rhythmer/engine/loop_find.cpp",
           "src/rhythmer/engine/auto_probe.cpp", "src/rhythmer/engine/release_fit.cpp", "src/rhythmer/engine/external_notes.cpp",
           "src/rhythmer/shell/stock_settings.cpp"]


SOURCES += ["src/rhythmer/engine/break_manipulator.cpp", "src/rhythmer/model/chord_gen.cpp"]
# The stock app's code as ported (core/core.mk's CORE_STOCK_SOURCES), built with CORE_STOCK_FLAGS as the products build it.
STOCK_FLAGS = ["-ffp-contract=off"]


def stock(name):
    return "/engine/stock_" in name or name.endswith("/engine/flex_shapes.cpp")


class RhythmerTests(unittest.TestCase):
    def test_layouts_bindings_engine_and_sequencer(self):
        with tempfile.TemporaryDirectory() as temp:
            binary = Path(temp) / "rhythmer"
            compile = [os.environ.get("CXX", "c++"), "-std=c++17", "-O2", "-Wall", "-Wextra", "-Werror",
                       "-I" + str(ROOT / "src"), "-I" + str(ROOT / "core/src"), "-I" + str(ROOT / "base/src"),
                       "-I" + str(ROOT / "sdk/sample-plugin-sdk/include"), "-I" + str(ROOT / "sdk/sample-plugin-sdk/host/include")]
            # Each source to an object of its own, as many at once as there are cores, then one link.
            units = [(str(ROOT / "tests/rhythmer.cpp"), [])] + [(source(s), STOCK_FLAGS if stock(s) else []) for s in SOURCES]
            objects = [str(Path(temp) / (str(i) + "_" + Path(unit).stem + ".o")) for i, (unit, _) in enumerate(units)]
            with ThreadPoolExecutor(os.cpu_count() or 2) as pool:
                list(pool.map(lambda job: subprocess.run([*compile, *job[0][1], "-c", job[0][0], "-o", job[1]], check=True),
                              zip(units, objects)))
            subprocess.run([*compile, *objects, "-o", str(binary)], check=True)
            result = subprocess.run([str(binary)], capture_output=True, text=True, timeout=120)
            self.assertEqual(result.returncode, 0, result.stderr)
            self.assertIn("rhythmer ok", result.stdout)


if __name__ == "__main__":
    unittest.main()

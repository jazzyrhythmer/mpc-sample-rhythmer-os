// SPDX-License-Identifier: AGPL-3.0-only
// Copyright (C) 2026 Kerem Kilic (Ellic Studio)
// MIDI CONFIG (Shift + Pad 8, parity phase 9), the MPC's rows: the wheel runs
// down them, K1 sets the one under the cursor (its card), Minus / Plus step
// it. MIDI Port
// (External jacks or USB), In channel (All or 1-16: what plays the selected
// track), Out channel, Rhythmer's Track Channel (the selected track's own:
// notes on it play that track wherever you are, and its notes go out on it),
// Track MIDI In (where that channel is heard: Any port, External, USB), Pad MIDI In, Scale on white keys (on the
// Scale and Chords layouts a keyboard's white keys play the scale, shell/scale_keys.h), Pad MIDI Out (Never, Always,
// Empty), Sync In and Out (Off, MIDI Clock, MTC), Thru, Receive Program Change (Off, Sequence, Plug-in), the Remote
// rows (a channel, the CCs that select a track, launch a pattern or a scene by their value, and the preset knob with
// how it sends; Push on a CC row learns it from the control moved), CV/Sync Out with
// its Base and Division (pulses a quarter: base x division) and MIDI Panic (Push: every note off, everywhere). The
// takeover modes are Settings > KNOBS' and Reset factory settings Settings > SYSTEM's (step 8). B1 goes back. The pads
// play, so what they send can be tried; IN and OUT in the header light as MIDI passes.
#include "rhythmer/pages/common.h"
#include "rhythmer/ui/widgets.h"
#include "rhythmer/pages/pages.h"
#include "rhythmer/shell/ask.h"
#include "rhythmer/shell/midi_config_rows.h"
#include <algorithm>

namespace rhythmer {
namespace {
using namespace ui;

constexpr unsigned shown_rows = list_rows; // Settings' rows: the same height and type

void draw(Paint& p, const Snapshot& s) {
    auto c = colour_of(s);
    Header h = header_of(s);
    h.left.push_back(pill("MIDI CONFIG"));
    bool in = s.ui.midi_in_at && s.now - s.ui.midi_in_at < 150, out = s.ui.midi_out_at && s.now - s.ui.midi_out_at < 150;
    h.right.push_back(pill("IN", in ? colour::text : colour::dim));
    h.right.push_back(pill("OUT", out ? colour::text : colour::dim));
    h.right.push_back(tag_of(s, s.ui.track));
    frame(p, s, {{"BACK", "", ""}, -1, c, {KeyIcon::Back, KeyIcon::None, KeyIcon::None}}, h);

    constexpr float rh = list_row_h + list_row_gap;
    const unsigned cursor = midi_shown_index(s.ui.midi_cursor % MidiRows); // places in the list, not rows
    unsigned first = cursor < shown_rows / 2 ? 0 : std::min(cursor - shown_rows / 2 + 1, midi_rows_shown - shown_rows);
    float x = zone::pad, w = zone::width - 2 * zone::pad - 6, y = zone::picture_y + 1;
    const auto& track = s.track();
    for (unsigned n = first; n < first + shown_rows && n < midi_rows_shown; ++n, y += rh) {
        const unsigned row = midi_shown_row(n);
        ListRow r;
        r.current = n == cursor; r.accent = c;
        r.name = midi_row_name(row);
        juce::String value = midi_row_value(s.ui.settings, track, row);
        if (row == TrackChannelRow || row == TrackInRow) value = "T" + juce::String(s.ui.track + 1) + "  " + value;
        if (row == CvDivisionRow && s.ui.settings.midi.cv_out) value += "  (" + juce::String(s.ui.settings.midi.cv_ppqn()) + " PPQN)";
        if (row == PanicRow) value = r.current ? "PUSH" : "";
        if ((midi_row_learns(row) || midi_row_parameter_learns(row)) && s.ui.midi_learn_until && s.now < s.ui.midi_learn_until && s.ui.midi_learn_row == row) value = "Learning";
        if (midi_row_parameter_learns(row) && r.current && value == "Off") value = "Off / PUSH";
        r.value = value;
        list_row(p, x, y, w, r);
    }
    // Where the rows in view sit in the list.
    float bar_x = zone::width - zone::pad - 3, top = zone::picture_y + 1, height = shown_rows * rh - 2;
    p.fill(bar_x, top, 2, height, colour::quiet, 1);
    p.fill(bar_x, top + height * first / midi_rows_shown, 2, height * shown_rows / midi_rows_shown, colour::mid, 1);
}

void cancel_learning(Context& c) {
    if (c.midi_learning()) c.notice(ui::Icon::Din, "Learn off");
    c.ui.midi_learn_until = 0;
}
void wheel(Context& c, int delta) {
    const int n = std::clamp(int(midi_shown_index(c.ui.midi_cursor % MidiRows)) + delta, 0, int(midi_rows_shown) - 1);
    const unsigned row = midi_shown_row(unsigned(n));
    if (row != c.ui.midi_cursor) cancel_learning(c);
    c.ui.midi_cursor = uint8_t(row);
}
void push(Context& c) { // MIDI Panic, and Learn on the Remote CC rows; the others are K1's
    if (c.ui.midi_cursor == PanicRow) c.midi_panic();
    else if (c.ui.midi_cursor == ClearParameterLearnRow) {
        c.ui.midi_learn_until = 0; // no incoming CC can learn while the question is open
        ask(c, UiState::Ask::ClearParameterLearn, 0);
    }
    else if (midi_row_learns(c.ui.midi_cursor) || midi_row_parameter_learns(c.ui.midi_cursor)) c.midi_learn(c.ui.midi_cursor);
}
void nudge(Context& c, int way) { if (c.ui.midi_cursor < ClearParameterLearnRow) c.change_midi(c.ui.midi_cursor, way); }
void soft(Context& c, int key) {
    if (key == 0) { cancel_learning(c); c.back(); }
}
} // namespace

const PageSpec midi_config_page {draw, play_pad, wheel, push, soft, nudge};

} // namespace rhythmer

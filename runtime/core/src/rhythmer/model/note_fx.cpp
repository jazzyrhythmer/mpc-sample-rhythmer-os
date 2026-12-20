// SPDX-License-Identifier: MIT
// Copyright (C) 2026 Kerem Kilic (Ellic Studio)
#include "rhythmer/model/note_fx.h"
#include "rhythmer/engine/effect_info.h"
#include "rhythmer/model/limits.h"
#include "rhythmer/model/project.h"
#include "rhythmer/model/scales.h"
#include <algorithm>
#include <type_traits>

namespace rhythmer {
namespace {

constexpr NoteFxParam none {nullptr, 0, 0, 0};

constexpr int16_t scale_count = int16_t(std::tuple_size_v<std::decay_t<decltype(scales())>>);

// Built by the compiler: the audio thread reads it (NoteChain::set()).
constexpr std::array<NoteFxInfo, unsigned(NoteFxKind::Count)> table {{
    {"", {none, none, none, none, none, none}},
    {"STRUM", {{{"TIME", 0, 120, 18}, {"DIR", 0, 2, 0}, {"TILT", -100, 100, 0}, none, none, none}}},
    {"ECHO", {{{"TIME", 1, 13, 6}, {"REPEATS", 1, 8, 3}, {"DECAY", 0, 100, 30}, {"PITCH", -12, 12, 0}, {"GATE", 10, 100, 80}, none}}},
    {"SCALE", {{{"MODE", 0, int(ScaleMode::Count) - 1, 0}, {"KEY", 0, 12, 0}, {"SCALE", 0, scale_count, 0}, {"MOVE", -14, 14, 0}, {"HOME", -1, 7, 2}, none}}},
    {"RANDOM", {{{"VELOCITY", 0, 100, 20}, {"CHANCE", 0, 100, 100}, {"OCTAVE", 0, 100, 0}, {"RANGE", 1, 3, 1}, none, none}}},
    {"PLUG-IN", {none, none, none, none, none, none}}, // its entry in params[0], not a value to edit
}};

// A key and scale as a ladder: its notes numbered from the root, up and down.
struct Ladder {
    std::array<uint8_t, 12> steps {};
    int count, root;
    Ladder(unsigned root_, unsigned scale) : count(int(scale_degrees(scale, steps))), root(int(root_ % 12)) {}
    static int floored(int a, int b) { return a >= 0 ? a / b : -((b - 1 - a) / b); }
    int offset(int n) const { const int octave = floored(n, count); return 12 * octave + steps[size_t(n - octave * count)]; } // from the root
    int key(int n) const { return root + offset(n); }
    int below(int key) const { // the number of the key's note, or of the one under it
        const int octave = floored(key - root, 12), within = key - root - 12 * octave;
        int n = count - 1;
        while (steps[size_t(n)] > within) --n; // every scale has its root
        return octave * count + n;
    }
    bool has(int at) const { return key(below(at)) == at; }
};

// From the project's root to KEY, the nearest way: -5 to 6.
int key_shift(unsigned from, unsigned to) { const int up = int((to + 12 - from) % 12); return up > 6 ? up - 12 : up; }

std::string signed_text(int value) { return (value > 0 ? "+" : "") + std::to_string(value); }

} // namespace

const NoteFxInfo& note_fx_info(NoteFxKind kind) {
    return table[std::min<unsigned>(unsigned(kind), unsigned(NoteFxKind::Count) - 1)];
}

bool note_fx_has(NoteFxKind kind, unsigned param, bool kit) {
    const auto& params = note_fx_info(kind).params;
    if (param >= params.size() || !params[param].label) return false;
    if (!kit) return true;
    return kind == NoteFxKind::Strum || (kind == NoteFxKind::Echo && param != 3) || (kind == NoteFxKind::Random && param < 2);
}

std::string note_fx_value(NoteFxKind kind, unsigned param, int value, unsigned root) {
    static const char* const directions[] {"Up", "Down", "Alternate"};
    static const char* const modes[] {"Steps", "Convert", "Nearest", "Up", "Down", "Drop"};
    switch (kind) {
    case NoteFxKind::Strum:
        if (param == 0) return std::to_string(value) + " ms";
        if (param == 1) return directions[std::clamp(value, 0, 2)];
        if (param == 2) return std::to_string(value) + "%";
        break;
    case NoteFxKind::Echo:
        if (param == 0) return delay_sync_name(value);
        if (param == 1) return std::to_string(value);
        if (param == 2 || param == 4) return std::to_string(value) + "%";
        if (param == 3) return signed_text(value);
        break;
    case NoteFxKind::Scale:
        if (param == 0) return modes[std::clamp(value, 0, int(ScaleMode::Count) - 1)];
        if (param == 1) return value <= 0 ? "Project" : note_letter(unsigned(value - 1));
        if (param == 2) return value <= 0 ? "Project" : scales()[unsigned(value - 1) % scales().size()].name;
        if (param == 3) return signed_text(value);
        if (param == 4) return note_name(scale_home(value, root));
        break;
    case NoteFxKind::Random:
        if (param <= 2) return std::to_string(value) + "%";
        if (param == 3) return std::to_string(value);
        break;
    default: break;
    }
    return "";
}

NoteFxSlot new_note_fx(NoteFxKind kind) {
    NoteFxSlot slot;
    if (unsigned(kind) >= unsigned(NoteFxKind::Count)) return slot;
    slot.kind = kind;
    const auto& info = note_fx_info(kind);
    for (unsigned n = 0; n < slot.params.size(); ++n) slot.params[n] = info.params[n].initial;
    return slot;
}

void clamp_note_fx(NoteFxSlot& slot) {
    if (slot.kind == NoteFxKind::Plugin) {
        slot.params[0] = int16_t(std::clamp<int>(slot.params[0], 0, int(max_plugins) - 1));
        for (unsigned n = 1; n < slot.params.size(); ++n) slot.params[n] = 0;
        return;
    }
    const auto& info = note_fx_info(slot.kind);
    for (unsigned n = 0; n < slot.params.size(); ++n) {
        const auto& p = info.params[n];
        slot.params[n] = p.label ? int16_t(std::clamp<int>(slot.params[n], p.low, p.high)) : int16_t(0);
    }
}

int scale_home(int octave, unsigned root) { return 12 * (octave + 1) + int(root % 12); }

int scale_key(const NoteFxSlot& slot, int key, unsigned root, unsigned scale) {
    root %= 12;
    const auto& params = slot.params;
    const Ladder to(params[1] > 0 ? unsigned(params[1]) - 1 : root, params[2] > 0 ? unsigned(params[2]) - 1 : scale);
    auto mode = ScaleMode(params[0]);
    if (mode == ScaleMode::Steps) {
        const int home = scale_home(params[4], root);
        return home + key_shift(root, unsigned(to.root)) + to.offset(key - home + params[3]);
    }
    if (mode == ScaleMode::Convert) {
        const Ladder from(root, scale);
        const int n = from.below(key), shift = key_shift(root, unsigned(to.root));
        if (from.count == to.count) key = from.root + shift + to.offset(n) + key - from.key(n);
        else { key += shift; mode = ScaleMode::Nearest; }
    }
    if (mode != ScaleMode::Convert && !to.has(key)) {
        if (mode == ScaleMode::Drop) return scale_no_key;
        const int n = to.below(key), down = to.key(n), up = to.key(n + 1);
        key = mode == ScaleMode::Up || (mode == ScaleMode::Nearest && up - key < key - down) ? up : down; // a tie goes down
    }
    if (!params[3]) return key;
    const int n = to.below(key);
    return key + to.key(n + params[3]) - to.key(n);
}

bool scale_follows(const NoteFxSlot& slot, bool key) {
    if (slot.kind != NoteFxKind::Scale) return false;
    const auto mode = ScaleMode(slot.params[0]);
    return mode == ScaleMode::Convert || (key && mode == ScaleMode::Steps) || !slot.params[key ? 1 : 2];
}

bool scale_changes(const NoteFxSlot& slot, unsigned root, unsigned scale, unsigned new_root, unsigned new_scale) {
    if (slot.kind != NoteFxKind::Scale || (root == new_root && scale == new_scale)) return false;
    for (int key = 0; key < 128; ++key) {
        const int was = scale_key(slot, key, root, scale), now = scale_key(slot, key, new_root, new_scale);
        if (was != now && ((was >= 0 && was < 128) || (now >= 0 && now < 128))) return true; // outside: not played either way
    }
    return false;
}

bool note_fx_takes(EngineKind engine) {
    return engine == EngineKind::Plugin || engine == EngineKind::Keygroup || engine == EngineKind::Midi || engine == EngineKind::Sampler;
}

bool note_fx_kit(EngineKind engine) { return engine == EngineKind::Sampler; }

bool note_fx_does(NoteFxKind kind, bool pads) { return kind != NoteFxKind::None && (kind != NoteFxKind::Scale || !pads); }

} // namespace rhythmer

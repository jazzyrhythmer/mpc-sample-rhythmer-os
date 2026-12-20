// SPDX-License-Identifier: MIT
// Copyright (C) 2026 Kerem Kilic (Ellic Studio)
#pragma once
#include <array>
#include <cstdint>
#include <string>

// A track's MIDI FX: up to four effects that change or add the notes it plays, in order. They never change a clip.
// Kept in the project file's MIFX section (model/project_file.cpp).
namespace rhythmer {

enum class EngineKind : uint8_t; // model/project.h

constexpr unsigned note_fx_slots = 4;
// New kinds go on the end: project files keep the number.
enum class NoteFxKind : uint8_t { None, Strum, Echo, Scale, Random, Plugin, Count };

struct NoteFxSlot {
    NoteFxKind kind = NoteFxKind::None;
    bool bypass = false;
    std::array<int16_t, 6> params {}; // a Plugin slot keeps its entry of Project::plugins in params[0]
    bool used() const { return kind != NoteFxKind::None; }
};

struct NoteFxChain {
    std::array<NoteFxSlot, note_fx_slots> slots {};
    // The slots in use, counted to the first empty one.
    unsigned count() const {
        unsigned n = 0;
        while (n < note_fx_slots && slots[n].used()) ++n;
        return n;
    }
    // Whether it changes anything: one slot in use that is not bypassed.
    bool active() const {
        for (const auto& s : slots) if (s.used() && !s.bypass) return true;
        return false;
    }
};

struct NoteFxParam { const char* label; int16_t low, high, initial; }; // label null: the effect has none
struct NoteFxInfo { const char* name; std::array<NoteFxParam, 6> params; }; // 0-2 on K1-K3, 3-5 with Shift

const NoteFxInfo& note_fx_info(NoteFxKind kind);
// Whether the effect has that value on a track. A kit's chain has none that moves a note to another key, which is another
// pad there: no PITCH, OCTAVE or RANGE, and nothing of SCALE.
bool note_fx_has(NoteFxKind kind, unsigned param, bool kit);
// A value as the page shows it. root: the project's, which SCALE's HOME names.
std::string note_fx_value(NoteFxKind kind, unsigned param, int value, unsigned root);
// A slot of that kind with its initial values.
NoteFxSlot new_note_fx(NoteFxKind kind);
// A slot as a file may have it: every value inside its range, a parameter the effect does not have 0.
void clamp_note_fx(NoteFxSlot& slot);
// SCALE, its MODE in params[0], then KEY, SCALE (0: the project's), MOVE and HOME. The engine plays and the screen draws
// what these say.
enum class ScaleMode : uint8_t { Steps, Convert, Nearest, Up, Down, Drop, Count };
// The key HOME stands for: the project's root in that octave (C4 = 60).
int scale_home(int octave, unsigned root);
// The key it plays for `key` in a project of that root and scale: it may be outside 0-127. scale_no_key: left out (Drop).
constexpr int scale_no_key = INT32_MIN;
int scale_key(const NoteFxSlot& slot, int key, unsigned root, unsigned scale);
// Whether the project's root (`key`) or its scale changes what it plays: Steps counts from the root and Convert reads
// both, also where KEY and SCALE are set.
bool scale_follows(const NoteFxSlot& slot, bool key);
// Whether a project of another root and scale makes it play any key 0-127 otherwise, or not at all: what a frozen track
// asks about.
bool scale_changes(const NoteFxSlot& slot, unsigned root, unsigned scale, unsigned new_root, unsigned new_scale);
// The engines whose notes go through the chain (an audio track has none).
bool note_fx_takes(EngineKind engine);
// Whether the engine's chain is a kit's, the `kit` of note_fx_has(): its notes are pads.
bool note_fx_kit(EngineKind engine);
// Whether the effect changes anything where the notes are pads (`pads`: a kit, or the Drums layout): SCALE leaves them.
bool note_fx_does(NoteFxKind kind, bool pads);

} // namespace rhythmer

// SPDX-License-Identifier: AGPL-3.0-only
// Copyright (C) 2026 Kerem Kilic (Ellic Studio)
#pragma once
#include "rhythmer/model/sampler.h"
#include <cmath>
#include <cstdlib>

// The TUNE page's tuner: the note a hit of a kit pad plays, from its sample's found note and cents
// (SampleRef::root, SampleRef::cents) with the pad's Pitch and Fine over them, and the Fine that puts it in tune
// (Shift + B1 TUNE).
namespace rhythmer {

constexpr int pad_fine_most = 90; // K2 FINE, the stock app's range

struct PadTuning {
    bool known = false;  // a note found, and its cents
    int pitch_class = 0; // 0 C .. 11 B
    int cents = 0;       // -50 .. 50 off it
};

inline PadTuning pad_tuning(const SampleRef& ref, const PadSound& pad) {
    PadTuning out;
    if (ref.root < 0 || ref.root > 11 || ref.cents == cents_unread) return out;
    const int total = ref.cents + pad.fine + 100 * pad.pitch; // cents over the found note
    const int near = int(std::lround(total / 100.0));
    out.known = true;
    out.pitch_class = ((ref.root + near) % 12 + 12) % 12;
    out.cents = total - 100 * near;
    return out;
}

// The Fine that puts the note a hit plays on 0 cents: the note nearest the one it plays now that Fine can reach.
inline int tuned_fine(int sample_cents, int fine) {
    const int over = sample_cents + fine; // cents over the found note before Pitch
    int best = fine, best_move = 1 << 20;
    for (int notes = -1; notes <= 1; ++notes) {
        const int want = 100 * notes - sample_cents;
        if (std::abs(want) > pad_fine_most) continue;
        const int move = std::abs(100 * notes - over);
        if (move < best_move) { best_move = move; best = want; }
    }
    return best;
}

} // namespace rhythmer

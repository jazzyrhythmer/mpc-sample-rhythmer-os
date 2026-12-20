// SPDX-License-Identifier: MIT
// Copyright (C) 2026 Kerem Kilic (Ellic Studio)
#pragma once
#include "rhythmer/model/pattern.h"
#include "rhythmer/model/project.h"
#include <map>

// An MPC project's time signatures (issue 159). The MPC keeps one a sequence whatever its tempo mode; a Rhythmer pattern
// has its own only under BPM per pattern (issue 93).
namespace rhythmer {

// `signatures`: each sequence's number and its signature, an index into time_signatures, -1 one Rhythmer does not have.
// The project takes the first sequence's that has something in it (the first of all when none has), and a sequence with
// another one keeps it as its pattern's own. Where the project's tempo is global and sequences that have something in
// them differ, BPM per pattern goes on with every pattern at the global tempo, so it plays as it did. `stock` (Purist):
// the tempo mode stays the file's, and the project's signature is the first sequence's.
inline void take_signatures(Project& project, const PatternBank& patterns, const std::map<unsigned, int>& signatures, bool stock) {
    auto filled = [&](unsigned n) {
        for (unsigned t = 0; t < track_count; ++t) if (project.tracks[t].used() && !patterns.at[t][n].empty()) return true;
        return false;
    };
    int lead = -1;
    bool differ = false;
    if (!stock)
        for (const auto& [n, own] : signatures) {
            if (own < 0 || n >= pattern_count || !filled(n)) continue;
            if (lead < 0) lead = own;
            else differ |= own != lead;
        }
    if (lead < 0 && !signatures.empty()) lead = signatures.begin()->second;
    if (lead >= 0) project.signature = uint8_t(lead);
    if (differ && !project.seq_tempo) {
        project.seq_tempo = true;
        project.pattern_tempo.fill(project.tempo);
    }
    if (!project.seq_tempo) return;
    for (const auto& [n, own] : signatures)
        if (own >= 0 && n < pattern_count && own != int(project.signature)) project.pattern_signature[n] = uint8_t(own + 1);
}

} // namespace rhythmer

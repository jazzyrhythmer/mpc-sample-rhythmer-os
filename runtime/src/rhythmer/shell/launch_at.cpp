// SPDX-License-Identifier: AGPL-3.0-only
// Copyright (C) 2026 Kerem Kilic (Ellic Studio)
// Launch (Settings): while playing patterns, a pattern launched by hand takes over as the pattern playing on its
// track ends, and a sequence as the longest pattern playing on any track ends: on the first bar line at or after the
// end of that pass, as the stock app's sequences do (Pattern end, the default). Next bar: on the next bar, whatever
// plays. The audio thread works the bar out as the launch comes (EngineHost::launch_tick()); here the same sum from
// where the tracks are says it in a notice, starts a chain of sequences on it, puts a jam's marker on it, and while
// the song plays gives the bar Seq Record writes the launch's clip on. Chains and an edit's launch (an undo, a new
// take, a capture, a clip opened on Song) stay on the next bar.
#include "rhythmer/shell/context.h"
#include "rhythmer/engine/engine_host.h"
#include <algorithm>
#include <string>

namespace rhythmer {

namespace {
// A pattern's length as its track plays it (speed_pattern(), model/pattern.cpp).
uint32_t played_length(const Pattern& p, unsigned speed) {
    if (speed >= speed_count || speed == speed_normal) return std::max<uint32_t>(p.length, 1);
    const Speed s = speed_of(speed);
    return uint32_t(std::max<uint64_t>((uint64_t(p.length) * s.den + s.num / 2) / s.num, 1));
}
} // namespace

LaunchAt Context::hand_launch(bool sequence) const {
    if (!ui.settings.launch_at_end) return LaunchAt::NextBar;
    return sequence ? LaunchAt::SequenceEnd : LaunchAt::PatternEnd;
}

uint32_t Context::launch_tick(LaunchAt at, unsigned t) const {
    const uint32_t now = host.ticks();
    if (!host.playing()) return now;
    if (host.song_playing()) return song_launch_bar(at, t) * std::max(1u, project.bar_ticks());
    const uint32_t bar = std::max(1u, project.bar_ticks(ui.lead_pattern)); // the bars in play (issue 93)
    uint32_t longest = 0, end = 0;
    for (unsigned k = 0; k < track_count && at != LaunchAt::NextBar; ++k) {
        if (at == LaunchAt::PatternEnd && k != t % track_count) continue;
        if (host.position_of(k) < 0) continue; // it plays none
        const Pattern& pattern = patterns.at[k][host.pattern_of(k) % pattern_count];
        if (pattern.empty()) continue;
        const uint32_t length = played_length(pattern, project.tracks[k].speed);
        const uint32_t pass_end = pass_end_bar(now, host.start_of(k), length, bar);
        if (length > longest || (length == longest && pass_end > end)) { longest = length; end = pass_end; }
    }
    return end ? end : (now / bar + 1) * bar;
}

unsigned Context::song_launch_bar(LaunchAt at, unsigned t) const {
    const unsigned playing = host.song_bar();
    const uint32_t bar = std::max(1u, project.bar_ticks()), now = playing * bar + host.ticks() % bar;
    uint32_t longest = 0, end = 0;
    for (unsigned k = 0; k < track_count && at != LaunchAt::NextBar; ++k) {
        if (at == LaunchAt::PatternEnd && k != t % track_count) continue;
        const int index = project.song.clip_at(k, playing);
        if (index < 0) continue; // no clip there
        const Clip& clip = project.song.clips[size_t(index)];
        const Pattern& pattern = patterns.at[k][clip.pattern % pattern_count];
        if (pattern.empty()) continue;
        const uint32_t length = played_length(pattern, project.tracks[k].speed);
        const uint32_t pass_end = pass_end_bar(now, uint32_t(clip.bar) * bar, length, bar);
        if (length > longest || (length == longest && pass_end > end)) { longest = length; end = pass_end; }
    }
    return std::max(playing + 1, unsigned(end / bar));
}

std::string Context::launch_wait(LaunchAt at, unsigned t) const {
    if (!host.playing()) return "";
    const uint32_t bar = std::max(1u, host.song_playing() ? project.bar_ticks() : project.bar_ticks(ui.lead_pattern));
    const uint32_t bars = launch_tick(at, t) / bar - host.ticks() / bar; // bar lines from here to it
    return bars > 1 ? ", in " + std::to_string(bars) + " bars" : ", next bar";
}

} // namespace rhythmer

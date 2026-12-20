// SPDX-License-Identifier: AGPL-3.0-only
#pragma once
#include "rhythmer/model/project.h"
namespace rhythmer {
// Break control notes have already been timed by the musician. Swing only the slices.
inline Pattern track_playback(const Pattern& written,const Track& track){
    if(track.engine!=EngineKind::Sampler||!track.break_bars||written.feel.plain())
        return played_pattern(written,track.speed);
    Pattern slices=written;
    auto& notes=slices.events;
    notes.erase(std::remove_if(notes.begin(),notes.end(),[](auto e){return e.key<19;}),notes.end());
    auto timed=feel_pattern(slices);
    for(auto e:written.events)if(e.key<19)timed.add(e);
    Pattern out=speed_pattern(timed,track.speed);
    out.plan_ramps();
    return out;
}
}

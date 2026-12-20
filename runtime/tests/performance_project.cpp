// SPDX-License-Identifier: AGPL-3.0-only
#include "rhythmer/shell/performance_tools.h"
#include "rhythmer/shell/selected_track.h"
#include "rhythmer/shell/recovery_file.h"
#include "rhythmer/model/project_file.h"
#include <cassert>
#include <memory>
#include <cstdio>
using namespace rhythmer;
int main() {
    auto p=std::make_unique<Project>(), q=std::make_unique<Project>();
    auto bank=std::make_unique<PatternBank>(), out=std::make_unique<PatternBank>();
    PerfBank mixes, restored;
    auto& tr=p->tracks[3];
    tr.engine=EngineKind::Sampler;
    tr.pattern=7;
    tr.break_bars=1;
    tr.in_scene[5]=scene_value(7);
    p->scenes[5].set_name("DROP");
    assert(p->song.place({3,7,16,8}));
    Pattern base;
    base.add({0,240,36,101});
    PerfTake take;take.last=3840;take.note(100,3,true);take.note(512,3,false);take.note(518,17,true);
    auto& clip=bank->at[3][7];
    assert(take.render(base,clip,3840));
    auto& kit=p->tracks[2];
    kit.engine=EngineKind::Plugin;kit.plugin=0;kit.set_pad_muted(15,true);kit.set_pad_muted(63,true);
    std::strcpy(p->plugins[0].name,"Rhythmer Kit");
    std::strcpy(p->plugins[0].path,"kit");
    PerfControls u;u.pad=15;
    assert(makeLane(bank->at[2][0],u,51));
    auto old=save_project(*p,*bank);
    for(unsigned i=0;i<16;++i){
        auto& s=mixes.slots[i];s.mask=12;s.data[2]=LiveMix::get(kit);
        s.data[3]=LiveMix::get(tr);s.data[3].level=70+i;
    }
    for(bool recovery:{false,true}){
        auto bytes=old;mixes.write(bytes);write_selected_track(bytes,3,true);
        if(recovery){recovery_file::append_origin(bytes,"Set.mldp");recovery_file::append_text(bytes,"RCMP","A");}
        auto error=load_project(bytes,*q,*out);
        if(!error.empty()){std::fprintf(stderr,"%s\n",error.c_str());return 1;}
        assert(read_selected_track(bytes)==3 && read_seq_mode(bytes));
        assert(restored.read(bytes)==65535);
        assert(restored.slots[15].data[3].level==85 && restored.slots[0].data[2].pads==((1ULL<<63)|32768));
        assert(q->tracks[2].pad_muted(15)&&q->tracks[2].pad_muted(63));
        assert(q->song.clip_at(3,16)>=0 && scene_target(q->tracks[3],5)==7);
        assert(out->at[3][7]==clip && out->at[2][0]==bank->at[2][0]);
        if(recovery)assert(recovery_file::origin(bytes)=="Set.mldp");
        puts(recovery?"PASS recovery reload":"PASS manual reload");
    }
    assert(!restored.read(old)&&!restored.slots[15].mask);
    puts("PASS no stale snapshots");
}

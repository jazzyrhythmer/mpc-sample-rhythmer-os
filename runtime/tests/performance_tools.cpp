// SPDX-License-Identifier: AGPL-3.0-only
#include "rhythmer/shell/performance_tools.h"
#include "rhythmer/model/break_playback.h"
#include <cassert>
#include <cstdio>
using namespace rhythmer;
int main(){
    Pattern p; p.add({0,20,37,84});p.add({500,43,36,100});
    PerfControls u;
    for(unsigned pad=0;pad<16;++pad)for(unsigned role=0;role<6;++role){
        u.pad=pad;u.role=role;
        auto q=p;assert(makeLane(q,u,36+pad));
        for(auto& e:p.events)if(e.key!=36+pad)assert(std::find(q.events.begin(),q.events.end(),e)!=q.events.end());
        auto copy=q;assert(makeLane(q,u,36+pad)&&q==copy);
        u.locks=1u<<pad;assert(!makeLane(q,u,36+pad)&&q==copy);u.locks=0;
    }
    u.pad=0;u.density=0;auto q=p;assert(makeLane(q,u,36)&&q.events.size()==1);
    u.density=100;assert(makeLane(q,u,36)&&q.events.size()==17);
    PerfTake take;take.last=5000;take.note(50,17,true);take.note(100,3,true);take.note(2500,3,false);
    take.note(3000,16,true);take.note(4500,18,true);take.note(4800,7,true);
    assert(take.hits[0].start==240&&take.hits[2].start==3120);
    assert(take.render(p,q,3840));assert(q.length==3840);
    auto has=[&](unsigned key,unsigned at,unsigned length){
        for(auto e:q.events)if(e.key==key&&e.tick==at&&e.length==length)return true;
        return false;
    };
    assert(has(3,0,1340)&&has(17,0,1)&&has(7,3640,200)&&has(18,3340,1));
    assert(!take.render(p,q,7680));
    for(unsigned key:{16u,17u}){
        PerfTake live;live.last=3840;live.note(120,key,true);
        Pattern old;old.add({240,1,uint8_t(33-key),127});
        assert(live.render(old,q,3840)&&has(key,240,1)&&!has(33-key,240,1));
        live.last=4080;
        assert(live.render(old,q,3840)&&has(key,0,1)&&!has(33-key,0,1));
    }
    {
        Pattern src;
        src.write_motion({0,1,0,0,0,true});
        src.write_motion({960,1,0,100,0,true});
        src.write_motion({240,2,0,80,600});
        PerfTake part;part.last=960;part.note(600,7,true);
        assert(part.render(src,q,480)&&q.lane_value(0,1,0,0)==50);
        assert(q.lane_value(240,1,0,0)==75&&q.lock_at(0,2,0)&&q.lock_at(0,2,0)->hold==360);
        part.last=7680;
        assert(part.render(src,q,7680)&&q.lock_at(4080,2,0)&&q.lane_value(4320,1,0,0)==50);
        assert(src.motion.size()==3);
        PerfControls mix;mix.scope=2;mix.amount=95;perfChange(mix,Snaps,2,-1);assert(mix.amount==95);
    }
    take.overflow=true;assert(!take.render(p,q,3840));
    PerfBank b,loaded;std::vector<uint8_t> raw={'M','E','L','O','D','E','E','1'};
    b.write(raw);assert(raw.size()==8);
    for(unsigned i=0;i<16;++i){
        auto& slot=b.slots[i];slot.mask=0xffff;
        auto& x=slot.data[i];x.level=127;x.pan=100;x.pads=1u<<i;x.cutoff=i;x.resonance=100-i;x.bypass=5;x.kinds[5]=23;x.sends[3]=90;
    }
    b.write(raw);assert(loaded.read(raw)==65535);
    auto out=std::vector<uint8_t>(raw.begin(),raw.begin()+8);loaded.write(out);assert(out==raw);
    for(size_t i=0;i<raw.size();++i)assert(!loaded.read({raw.begin(),raw.begin()+i}));
    raw[17]=16;assert(!loaded.read(raw));
    // Legacy slots only describe A. Saving one again must preserve that scope.
    std::vector<uint8_t> legacy={'M','E','L','O','D','E','E','1','R','S','N','P',0,0,0,0,1,0,1,0};
    legacy.resize(20+(14+track_slots)*track_count);
    legacy[29]=2;
    for(unsigned j=0;j<4;++j)legacy[12+j]=uint8_t((legacy.size()-16)>>(8*j));
    assert(loaded.read(legacy)==1&&loaded.slots[0].banks==1&&loaded.slots[0].data[0].pads==2);
    loaded.slots[1].mask=1;
    loaded.slots[1].data[0].pads=(1ULL<<63)|(1ULL<<17)|2;
    legacy.resize(8);loaded.write(legacy);
    assert(b.read(legacy)==3&&b.slots[0].banks==1&&b.slots[1].banks==4);
    assert(b.slots[1].data[0].pads==loaded.slots[1].data[0].pads);
    legacy[20]=8;assert(!b.read(legacy));
    PerfTake trimmed;trimmed.last=3936;trimmed.note(3500,7,true);trimmed.note(3890,7,false);trimmed.note(3900,2,true);
    Pattern base;base.length=3840;base.feel.swing=65;base.add({0,240,36,100});base.add({240,120,37,100});
    assert(trimmed.render(base,q,3840,3840)&&has(7,3500,340)&&has(36,0,240)&&q.feel.swing==65);
    assert(!has(2,3900,36));
    Track tr;tr.engine=EngineKind::Sampler;tr.break_bars=1;
    q=track_playback(q,tr);assert(has(7,3500,340)&&has(37,312,120));
    tr.break_bars=0;assert(track_playback(base,tr)==played_pattern(base,tr.speed));
    assert(!trimmed.render(base,q,7680,3840));
    trimmed.last=3840;assert(trimmed.render(base,q,3840,3840));
    trimmed.last=3839;assert(!trimmed.render(base,q,3840,3840));
    trimmed.last=7800;trimmed.origin=240;assert(trimmed.boundary(3840)==7440);
    for(unsigned form=0;form<3;++form){
        unsigned bars=0;for(unsigned i=0;i<7;++i)bars+=partLength(form,i);
        assert(bars==(form==0?40u:form==1?16u:64u));
    }
    LiveMorph m;m.start=40;m.length=100;
    for(unsigned n=0;n<3;++n){m.curve=n;assert(m.weight(40)==0&&m.weight(140)==1);for(int t=41;t<140;++t)assert(m.weight(t)>m.weight(t-1));}
    m.amount=50;assert(m.weight(150)==.5f);
    m.manual=0;m.amount=100;
    for(unsigned curve=0;curve<3;++curve){
        m.curve=curve;m.manual=0;assert(m.weight(0)==0);
        float last=0;for(int i=1;i<=127;++i){m.manual=i;assert(m.weight(0)>last);last=m.weight(0);}
        assert(last==1);
    }
    Song song;unsigned bar=0;
    for(unsigned n=0;n<7;++n){
        for(unsigned j=0;j<4;++j)if(sectionMask[n]>>j&1)assert(song.place({uint8_t(j),1,uint16_t(bar),uint16_t(sectionBars[n])}));
        for(unsigned j=0;j<4;++j)assert((song.clip_at(j,bar)>=0)==bool(sectionMask[n]>>j&1));
        bar+=sectionBars[n];
    }
    assert(bar==40&&song.count==17);
    puts("PASS lanes, locks, capture, mix persistence, curves, arrangement");
}

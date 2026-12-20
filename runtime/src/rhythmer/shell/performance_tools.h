// SPDX-License-Identifier: AGPL-3.0-only
#pragma once
#include "rhythmer/model/rhythmer_kit.h"
#include "rhythmer/model/scene_links.h"
#include <cmath>

namespace rhythmer {
enum PerfPage { Arrange=6, Lane, Snaps, Keep };
struct PerfControls {
    unsigned pad=0, role=0, density=50, ghost=20, fill=25, seed=1, bars=1;
    unsigned duration=0, curve=0, amount=100, first=0;
    uint16_t slots=0, locks=0;
    int selected=-1, confirm=-1, destination=-1;
    bool listening=false,aligned=true,picked=false,tail=false;
    int left=-1,right=-1,extra=-1;
    unsigned blend=0,scope=0,progress=0,matches=0,sync=0,bank=0,clip=0,parts=40;
    unsigned startBar=0,form=0,style=0,available=0,offset=0,remaining=0;
    bool direct=false,overflow=false;
    unsigned returnPage=0;
    uint32_t confirmAt=0;
    unsigned revision=0;
};
inline constexpr const char* sections[]={"INTRO","GROOVE","BUILD","DROP","BREAKDOWN","VARIATION","OUTRO"};
inline constexpr unsigned sectionBars[]={4,8,4,8,4,8,4};
inline constexpr unsigned sectionMask[]={4,7,11,15,12,13,1};
inline unsigned partLength(unsigned form,unsigned i){
    constexpr unsigned compact[]={2,4,2,4,1,2,1},extended[]={8,16,4,12,8,12,4};
    return form==1?compact[i]:form==2?extended[i]:sectionBars[i];
}
inline unsigned partMask(unsigned style,unsigned i){
    constexpr unsigned jungle[]={4,5,11,15,4,11,1},techno[]={1,3,7,15,10,15,5};
    return style==1?jungle[i]:style==2?techno[i]:sectionMask[i];
}
inline constexpr const char* roles[]={"KICK","SNARE","HAT","PERC","TOM","CLAP"};
inline unsigned laneHit(const PerfControls& u,unsigned step,unsigned steps){
    constexpr unsigned accents[]={0x1111,0x1010,0x4444,0x2484,0x4200,0x1010};
    unsigned r=u.seed*2654435761u+step*2246822519u+u.pad*7919u;
    r=(r^(r>>16))*0x7feb352du; r^=r>>15;
    unsigned pos=step;
    if(u.sync && ((step^1u)<steps) && ((u.seed*73u+(step/2)*37u+u.pad*11u)%100)<u.sync)pos^=1;
    bool main=accents[u.role%6]&(1u<<(pos%16));
    unsigned chance=main?std::min(100u,u.density*2):u.density>50?(u.density-50)*2:0;
    if(step+4>=steps && u.density)chance+=u.fill/2;
    if(r%100<chance)return (main?108:77)+r/100%16;
    return u.density && !main && (r/2000)%200<u.ghost ? 36+r%19 : 0;
}
inline unsigned laneLength(const Pattern& p,unsigned key){
    return p.lane_length(key);
}
inline bool makeLane(Pattern& p,const PerfControls& u,unsigned key){
    if(!p.length || u.pad>=16 || (u.locks>>u.pad&1))return false;
    unsigned length=laneLength(p,key);
    for(auto e:p.euclids)if(e.key==key)return false;
    auto& v=p.events;
    v.erase(std::remove_if(v.begin(),v.end(),[&](const Event& e){return e.key==key && e.tick<length;}),v.end());
    unsigned steps=(length+sixteenth_ticks-1)/sixteenth_ticks;
    for(unsigned i=0;i<steps;++i)if(auto vel=laneHit(u,i,steps)){
        unsigned at=i*sixteenth_ticks;
        if(!p.add({at,std::min<unsigned>(sixteenth_ticks/2,length-at),uint8_t(key),uint8_t(vel)}))return false;
    }
    return true;
}

// Fixed control-side buffer. Keep closed and open intervals, including holds across the cut.
struct PerfTake {
    struct Hit { unsigned start=0,end=0,key=0; };
    std::array<Hit,512> hits{};
    bool stopped=false;
    unsigned count=0,track=track_count,clip=0,last=0,source=0,origin=0,bank=0;
    bool overflow=false;
    void note(unsigned at,unsigned k,bool on){
        for(unsigned i=count;i>0;--i)if(hits[i-1].key==k && !hits[i-1].end){
            hits[i-1].end=std::max(at,hits[i-1].start+1);break;
        }
        if(!on)return;
        if(k==16||k==17){
            at=((at+sixteenth_ticks-1)/sixteenth_ticks)*sixteenth_ticks;
            for(unsigned i=count;i>0;--i)if(hits[i-1].start==at && (hits[i-1].key==16||hits[i-1].key==17)){
                hits[i-1].key=k;return;
            }
        }
        if(count==hits.size()){
            unsigned n=0;
            unsigned cutoff=at>36*ticks_per_quarter?at-36*ticks_per_quarter:0;
            for(auto h:hits){
                if(!h.end || h.end>=cutoff)hits[n++]=h;
                else if(h.key==16||h.key==17)source=h.key-16;
            }
            count=n;
            if(count==hits.size()){overflow=true;return;}
        }
        hits[count++]={at,k>=16?at+1:0,k};
    }
    unsigned boundary(unsigned bar)const{
        unsigned tail=bar?(uint64_t(origin)+last)%bar:0;
        return last>tail?last-tail:0;
    }
    bool render(const Pattern& base,Pattern& dest,unsigned span,unsigned bar=0)const{
        if(!span||!base.length||overflow||!count)return false;
        unsigned end=boundary(bar),begin=end>span?end-span:0;
        if(end<span || span>max_pattern_ticks)return false;
        unsigned side=source;
        dest=Pattern{};dest.free=false;dest.length=span;dest.feel=base.feel;dest.division=base.division;
        for(auto e:base.events)if(e.tick<base.length){
            unsigned phase=(origin+begin)%base.length;
            unsigned gate=e.length;
            for(unsigned pos=(e.tick+base.length-phase)%base.length;pos<span;pos+=base.length){
                e.tick=pos;e.length=std::min(gate,span-pos);
                if(!dest.add(e))return false;
            }
        }
        // Crop each repetition independently. Carry a held lock over the cut
        // and interpolate ramps at both cut points without extending a lock.
        for(unsigned out=0;out<span&&!base.motion.empty();){
            const unsigned lo=(origin+begin+out)%base.length;
            const unsigned hi=lo+std::min(span-out,base.length-lo);
            for(size_t i=0;i<base.motion.size();++i){
                auto m=base.motion[i];
                if(!m.within(base.length)||m.tick>=hi)continue;
                if(m.lock()){
                    unsigned stop=std::min(hi,m.tick+m.hold);
                    if(stop<=lo)continue;
                    m.tick=std::max(lo,m.tick);m.hold=stop-m.tick;
                }else{
                    auto j=base.ramp_end(i);
                    if(m.tick<lo){
                        bool superseded=false;
                        for(size_t k=i+1;k<base.motion.size()&&base.motion[k].tick<=lo;++k)
                            if(!base.motion[k].lock()&&base.motion[k].on(m.param,m.pad)){superseded=true;break;}
                        if(superseded)continue;
                        m.value=base.lane_value(lo,m.param,m.pad,m.value);m.tick=lo;
                    }
                    if(m.ramp&&j<base.motion.size()&&base.motion[j].tick>=hi){
                        auto edge=m;
                        unsigned t=out+hi-lo==span?hi:hi-1;
                        edge.tick=out+t-lo;edge.value=Pattern::ramp_value(base.motion[i],base.motion[j],t);
                        if(!dest.write_motion(edge))return false;
                    }
                }
                m.tick=out+(m.tick-lo);
                if(!dest.write_motion(m))return false;
            }
            out+=hi-lo;
        }
        bool any=false;
        bool switchAtStart=false;
        for(unsigned i=0;i<count;++i){
            auto h=hits[i];if(h.start>=end)continue;unsigned stop=h.end?std::min(h.end,end):end;
            if(h.key==16||h.key==17){
                if(h.start<=begin){side=h.key-16;if(h.start==begin)switchAtStart=any=true;continue;}
                dest.remove(h.start-begin,h.key==16?17:16);
            }
            if(stop<=begin || h.start>=end)continue;
            unsigned start=std::max(h.start,begin);
            if(!dest.add({start-begin,stop-start,uint8_t(h.key),127}))return false;
            any=true;
        }
        if(!any)return false;
        if(switchAtStart)dest.remove(0,side==0?17:16);
        for(auto e:dest.events)if(!e.tick&&(e.key==16||e.key==17))return true;
        return dest.add({0,1,uint8_t(16+side),127});
    }
};
struct LiveMix {
    uint8_t level=0,pan=50,mute=0,kind=0,plugin=0;
    std::array<uint8_t,4> sends{};
    uint64_t pads=0;
    std::array<uint8_t,track_slots> kinds{};
    uint8_t bypass=0, cutoff=100, resonance=0;
    static LiveMix get(const Track& t){
        LiveMix x{t.mix.level,uint8_t(t.mix.pan+50),uint8_t(t.mix.mute),uint8_t(t.engine),t.plugin,t.mix.sends};
        for(unsigned i=0;i<64;++i)if(t.pad_muted(i))x.pads|=1ULL<<i;
        for(unsigned n=0;n<t.fx.count();++n){
            x.kinds[n]=t.fx.slots[n].kind;
            if(t.fx.slots[n].bypass)x.bypass|=1u<<n;
        }
        return x;
    }
};
struct LiveSlot {
    uint16_t mask=0;
    std::array<LiveMix,track_count> data{};
    uint8_t banks=4;
};
struct PerfBank {
    std::array<LiveSlot,16> slots{};
    void write(std::vector<uint8_t>& b)const{
        size_t at=b.size();
        b.insert(b.end(),{'R','S','N','P',0,0,0,0,2});
        for(unsigned i=0;i<16;++i)if(auto mask=slots[i].mask){
            b.insert(b.end(),{uint8_t(i),uint8_t(mask),uint8_t(mask>>8),slots[i].banks});
            for(auto& x:slots[i].data){
                b.insert(b.end(),{x.level,x.pan,x.mute,x.kind,x.plugin});
                b.insert(b.end(),x.sends.begin(),x.sends.end());
                b.insert(b.end(),{uint8_t(x.pads),uint8_t(x.pads>>8),x.bypass,x.cutoff,x.resonance});
                for(unsigned j=2;j<8;++j)b.push_back(uint8_t(x.pads>>(8*j)));
                b.insert(b.end(),x.kinds.begin(),x.kinds.end());
            }
        }
        if(b.size()==at+9){b.resize(at);return;}
        for(unsigned i=0;i<4;++i)b[at+4+i]=uint8_t((b.size()-at-8)>>(8*i));
    }
    uint16_t read(const std::vector<uint8_t>& b){
        *this={};PerfBank temp;uint16_t found=0;
        if(b.size()<8||memcmp(b.data(),"MELODEE1",8))return 0;
        for(size_t at=8;at+8<=b.size();){
            size_t n=0;for(unsigned i=0;i<4;++i)n|=size_t(b[at+4+i])<<(8*i);
            if(n>b.size()-at-8)return 0;
            bool ours=!memcmp(b.data()+at,"RSNP",4);at+=8;
            if(!ours){at+=n;continue;}
            if(!n || (b[at]!=1 && b[at]!=2))return 0;
            bool full=b[at]==2;
            if((n-1)%((full?4:3)+((full?20:14)+track_slots)*track_count))return 0;
            size_t end=at+n;
            for(++at;at<end;){
                unsigned i=b[at++];if(i>=16 || (found>>i&1))return 0;
                auto& s=temp.slots[i];s.mask=b[at]|(b[at+1]<<8);at+=2;
                s.banks=full?b[at++]:1;
                if(!s.mask||(s.banks!=1&&s.banks!=4))return 0;
                found|=1u<<i;
                for(auto& x:s.data){
                    x.level=b[at++];x.pan=b[at++];x.mute=b[at++];x.kind=b[at++];x.plugin=b[at++];
                    if(x.level>127||x.pan>100||x.mute>1)return 0;
                    for(auto& v:x.sends){v=b[at++];if(v>100)return 0;}
                    x.pads=b[at]|(b[at+1]<<8);at+=2;
                    x.bypass=b[at++];x.cutoff=b[at++];x.resonance=b[at++];
                    if(x.cutoff>100||x.resonance>100)return 0;
                    if(full)for(unsigned j=2;j<8;++j)x.pads|=uint64_t(b[at++])<<(8*j);
                    for(auto& k:x.kinds)k=b[at++];
                }
            }
            *this=temp;return found;
        }
        return 0;
    }
};
struct LiveMorph {
    LiveSlot from,to;
    unsigned start=0,length=0,amount=100,curve=0;
    unsigned scope=0; int manual=-1; int targetSlot=-1;
    float weight(unsigned tick)const{
        float a=manual>=0?manual/127.f:!length||tick<start?1.f:std::min(1.f,float(tick-start)/length);
        return (curve==1?a*a:curve==2?a*(2-a):a)*amount/100.f;
    }
};
}

namespace rhythmer {
inline void perfChange(PerfControls& u,unsigned mode,unsigned row,int delta){
    auto next=[&](unsigned& value,int count){value=((int(value)+delta)%count+count)%count;};
    auto percent=[&](unsigned& value){value=std::clamp(int(value)+5*delta,0,100);};
    u.confirm=-1;++u.revision;
    if(mode==Arrange && row==0)u.first=4*((int(u.first/4)+delta%4+4)%4);
    if(mode==Arrange){
        if(row==1)next(u.form,3);
        if(row==2)next(u.style,3);
        if(row==3)u.extra=((u.extra+1+delta%17+17)%17)-1;
        if(row==4)next(u.clip,pattern_count);
        if(row>=5&&row<12)u.parts^=1u<<(row-5);
    }
    if(mode==Keep){
        if(row==0)u.bars=delta>0?(u.bars==8?1:u.bars*2):(u.bars==1?8:u.bars/2);
        if(row==1)u.aligned=!u.aligned;
    }
    if(mode==Lane)u.tail=row==4;
    if(mode==Lane)switch(row){
        case 0: next(u.pad,16);break;
        case 1: next(u.role,6);break;
        case 2: percent(u.density);break;
        case 3: percent(u.ghost);break;
        case 4: percent(u.fill);break;
        case 5: next(u.seed,1000);break;
        case 6: percent(u.sync);break;
    }
    if(mode==Snaps)switch(row){
        case 0: next(u.duration,6);u.left=u.right=-1;u.picked=false;break;
        case 1: next(u.curve,3);break;
        case 2: if(u.duration!=5&&u.scope!=2)percent(u.amount);break;
        case 3: next(u.scope,5);break;
    }
}
}

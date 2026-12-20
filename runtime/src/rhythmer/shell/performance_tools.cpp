// SPDX-License-Identifier: AGPL-3.0-only
#include "rhythmer/model/break_playback.h"
#include "rhythmer/shell/context.h"
#include "rhythmer/shell/mute_mode.h"
#include "rhythmer/engine/engine_host.h"
#include "rhythmer/model/gen8.h"
#include "rhythmer/engine/sampler.h"

namespace rhythmer {
static unsigned songEnd(const Song& song){
    unsigned bar=0;
    for(unsigned n=0;n<song.count;++n)bar=std::max<unsigned>(bar,song.clips[n].end());
    for(unsigned n=0;n<song.marker_count;++n)bar=std::max<unsigned>(bar,song.markers[n].bar+1);
    for(unsigned n=0;n<song.punch_count;++n)bar=std::max<unsigned>(bar,song.punches[n].bar+1+song.punches[n].length);
    return bar;
}
void Context::perf_role(){
    auto& u=ui.perf;
    u.bank=drum_bank(track());u.locks=uint16_t(laneLocks[ui.track]>>(16*u.bank));
    auto name=ui.drum_voices.at(drum_first_key+16*u.bank+u.pad);
    std::string a=name?name:"";
    for(auto& c:a)if(c>='A'&&c<='Z')c+='a'-'A';
    auto has=[&](const char* word){return a.find(word)!=std::string::npos;};
    u.role=has("kick")||has("bd ")?0:has("snare")||has("snr")?1:has("hat")||has("hh")?2:has("tom")?4:has("clap")?5:3;
}
void Context::perf_change(unsigned row,int delta){
    auto& u=ui.perf;
    if(ui.gen8_mode==Arrange&&row>=4&&u.extra<0){notice("Choose BREAK TRACK first");return;}
    perfChange(u,ui.gen8_mode,row,delta);
    if(ui.gen8_mode==Lane&&row==0){perf_cancel();perf_role();}
    if(ui.gen8_mode==Snaps&&(row==0||row==3)){
        morph.to.mask=0;
        u.picked=false;u.matches=0;u.remaining=0;
    }
    if(ui.gen8_mode==Arrange&&row==4&&u.extra>=0){
        for(unsigned i=1;i<pattern_count&&patterns.at[u.extra][u.clip].empty();++i)
            perfChange(u,Arrange,row,delta>0?1:-1);
    }
    if(ui.gen8_mode==Arrange&&row==3){
        for(int j=0;u.extra>=0&&j<17;++j){
            auto& tr=project.tracks[u.extra];
            if(tr.engine==EngineKind::Sampler&&tr.break_bars&&
               !(unsigned(u.extra)>=u.first&&unsigned(u.extra)<u.first+4)){
                u.clip=tr.pattern%pattern_count;break;
            }
            perfChange(u,Arrange,row,delta>0?1:-1);
        }
        if(u.extra<0&&delta>0)notice("Break off");
    }
}
void Context::perf_open(unsigned mode){
    auto& u=ui.perf;
    u.direct=false;u.left=u.right=-1;u.picked=false;u.tail=false;
    u.startBar=songEnd(project.song);u.matches=0;u.remaining=0;
    ui.gen8_mode=mode;ui.sheet_row=0;u.confirm=-1;
    u.first=gen_song_first(project.gen8);
    if(mode==Keep){
        u.available=u.offset=0;u.overflow=false;
        u.destination=perf_destination();
        if(perfTake.track==ui.track&&host.playing()&&!perfTake.stopped)perfTake.last=unsigned(written_ticks(host.ticks(),track().speed));
    }
    if(mode==Lane){
        u.pad=track().last_note>=drum_first_key?(track().last_note-drum_first_key)%16:0;
        perf_role();
    }
}
void Context::perf_pad(unsigned pad){
    auto& u=ui.perf; pad%=16;
    if(ui.gen8_mode==Arrange){
        if(pad>12){notice("Choose first track 1-13");return;}
        u.first=pad;u.confirm=-1;ui.sheet_row=0;return;
    }
    if(ui.gen8_mode==Lane){
        perf_cancel();++u.revision;u.confirm=-1;u.pad=pad;perf_role();
        if(ui.shift){ui.shift_used=true;u.locks^=1u<<pad;laneLocks[ui.track]^=1ULL<<(pad+16*u.bank);}
        return;
    }
    if(ui.gen8_mode!=Snaps)return;
    bool erase=ui.erase,store=ui.shift;
    if(erase)ui.erase_used=true;
    if(store)ui.shift_used=true;
    if(host_recording()||ui.recording||(erase&&store)){notice("Finish recording or release keys");return;}
    auto& slot=perfBank.slots[pad];
    int op=int(pad)+(erase?16:0);
    if((erase||store)&&slot.mask&&(u.confirm!=op||now-u.confirmAt>4000)){
        u.confirm=op;u.confirmAt=now;notice(erase?"Repeat ERASE + pad to clear":"Repeat SHIFT + pad to replace");return;
    }
    u.confirm=-1;
    if((store||erase)&&(u.left==int(pad)||u.right==int(pad))){u.left=u.right=-1;u.picked=false;u.matches=0;}
    auto cancelTarget=[&]{
        if(morph.targetSlot==int(pad)){morph.to.mask=0;u.remaining=0;u.matches=0;}
    };
    if(erase){cancelTarget();if(u.selected==int(pad))u.selected=-1;slot={};u.slots&=~(1u<<pad);dirty=true;notice("Snapshot cleared");return;}
    LiveSlot live;
    for(unsigned t=0;t<track_count;++t)if(project.tracks[t].used()&&!frozen(t)){
        live.mask|=1u<<t;live.data[t]=LiveMix::get(project.tracks[t]);
        if(project.tracks[t].engine==EngineKind::Sampler){
            auto& params=project.tracks[t].params;
            live.data[t].cutoff=std::clamp<int>(params[sampler::Filter],0,100);
            live.data[t].resonance=std::clamp<int>(params[sampler::Resonance],0,100);
        }
    }
    if(!live.mask){notice("No live tracks");return;}
    if(store){
        cancelTarget();slot=live;u.slots|=1u<<pad;dirty=true;notice("Mix "+std::to_string(pad+1)+" / Save project to keep");
    }else{
        if(!slot.mask){notice("SHIFT + pad to save mix");return;}
        if(u.duration==5){
            morph.to.mask=0;u.picked=false;u.matches=0;
            if(u.left<0||u.right>=0){u.left=int(pad);u.right=-1;notice("Choose B slot");}
            else if(u.left!=int(pad)){u.right=int(pad);notice("Move fader to bottom");}
            else notice("Choose another slot");
            u.selected=int(pad);return;
        }
        unsigned durations[]={0,project.beat_ticks(ui.lead_pattern),project.bar_ticks(ui.lead_pattern),2*project.bar_ticks(ui.lead_pattern),4*project.bar_ticks(ui.lead_pattern)};
        morph={live,slot,host.playing()?host.ticks():0,host.playing()?durations[u.duration%5]:0,u.amount,u.curve};
        morph.scope=u.scope;
        morph.targetSlot=int(pad);
        if(u.scope==2)morph.amount=100;
        morph.to.mask&=live.mask;
        for(unsigned i=0;i<track_count;++i){
            const auto& x=live.data[i];const auto& y=slot.data[i];
            if(x.kind!=y.kind||x.plugin!=y.plugin||(u.scope==4&&project.tracks[i].engine!=EngineKind::Sampler))morph.to.mask&=~(1u<<i);
        }
        if(!morph.to.mask){u.matches=0;u.remaining=0;notice("No matching live tracks");return;}
        perf_tick();
    }
    u.selected=int(pad);
}
void Context::perf_fader(int value){
    auto& u=ui.perf;
    if(host_recording()||ui.recording){u.picked=false;return;}
    if(u.left<0||u.right<0)return;
    if(!u.picked&&value>2)return;
    u.picked=true;u.blend=value<=2?0:value>=125?127:value;
    morph={perfBank.slots[u.left],perfBank.slots[u.right],0,0,100,u.curve,u.scope,int(u.blend)};
    morph.to.mask&=morph.from.mask;u.matches=0;
    perf_tick();
    if(!u.matches){u.picked=false;notice("No matching live tracks");}
}
void Context::perf_tick(){
    auto& u=ui.perf;
    if(ui.page==PageId::Patterns&&ui.sheet_open&&ui.gen8_mode==Snaps&&(ui.menu||ui.history||ui.exit_open||host_recording()||ui.recording||ui.ask!=UiState::Ask::None))u.picked=false;
    if(ui.page==PageId::Patterns&&ui.sheet_open&&ui.gen8_mode==Lane&&u.bank!=drum_bank(track())){
        perf_cancel();perf_role();
    }
    if(ui.page==PageId::Patterns&&ui.sheet_open&&ui.gen8_mode==Keep){
        unsigned bar=project.bar_ticks(track().pattern%pattern_count);
        bool valid=perfTake.track==ui.track&&perfTake.clip==track().pattern&&perfTake.bank==track().bank;
        u.overflow=valid&&perfTake.overflow;u.available=valid&&bar?perfTake.boundary(bar)/bar:0;
        u.offset=valid&&bar?perfTake.last-perfTake.boundary(bar):0;
    }
    bool awaitingStart=auditionTrack<track_count&&auditionSlot==~0u&&!host.playing()&&now-auditionGrid<250;
    if(auditionTrack<track_count && (ui.menu||ui.history||ui.exit_open||ui.ask!=UiState::Ask::None||
       !ui.perf.listening||(!host.playing()&&!awaitingStart)||host.song_playing()||
       ui.recording||host_recording()||ui.page!=PageId::Patterns||!ui.sheet_open||
       (ui.gen8_mode!=Lane&&ui.gen8_mode!=Keep)||ui.track!=auditionTrack||
       (ui.gen8_mode==Keep&&u.revision!=auditionRevision)||
       (ui.gen8_mode==Lane&&(auditionSlot!=mute_pad_slot(project,ui,u.pad)||(u.locks>>u.pad&1)))||
       (!awaitingStart&&host.pattern_of(auditionTrack)!=auditionClip)||track().pattern!=auditionClip))perf_cancel();
    unsigned at=host.ticks();
    if(auditionTrack<track_count&&u.listening&&ui.gen8_mode==Lane&&u.revision!=auditionRevision&&at/sixteenth_ticks!=auditionGrid){
        Pattern next=patterns.at[auditionTrack][auditionClip];
        if(!makeLane(next,u,drum_first_key+auditionSlot)||!perf_listen(auditionTrack,auditionClip,next))perf_cancel();
        else {auditionRevision=u.revision;auditionGrid=at/sixteenth_ticks;}
    }
    if(!host.playing()&&perfTake.track<track_count)perfTake.stopped=true;
    if(host.playing()&&!host.count_in()&&!perfTake.stopped&&perfTake.track<track_count && !(ui.page==PageId::Patterns&&ui.sheet_open&&ui.gen8_mode==Keep)){
        unsigned written=unsigned(written_ticks(at,project.tracks[perfTake.track].speed));
        if(host.song_playing()||written<perfTake.last||host.pattern_of(perfTake.track)!=perfTake.clip)perfTake={};
        else perfTake.last=written;
    }
    if(!morph.to.mask)return;
    if(host_recording()||ui.recording){morph.to.mask=0;u.remaining=0;return;}
    if(morph.length&&(!host.playing()||at<morph.start)){morph.to.mask=0;u.remaining=0;return;}
    u.matches=0;
    u.remaining=morph.length>at-morph.start?morph.length-(at-morph.start):0;
    bool done=at<morph.start||at-morph.start>=morph.length;
    float a=morph.weight(at);
    u.progress=unsigned(std::lround(a*100));
    using Cmd=Command::Type;
    for(unsigned t=0;t<track_count;++t)if(morph.to.mask>>t&1){
        auto& tr=project.tracks[t];auto& m=tr.mix;
        auto& x=morph.from.data[t];auto& y=morph.to.data[t];
        if(!tr.used()||frozen(t)||y.kind!=uint8_t(tr.engine)||y.plugin!=tr.plugin||x.kind!=y.kind||x.plugin!=y.plugin)continue;
        if(morph.scope==4&&tr.engine!=EngineKind::Sampler)continue;
        ++u.matches;
        auto set=[&](auto& v,int from,int to,Cmd type,unsigned index=0){
            int value=std::lround(from+a*(to-from));
            if(v!=value){v=value;send({type,uint8_t(t),0,uint16_t(index),int16_t(value)});dirty=true;}
        };
        if(morph.scope<=1){
            set(m.level,x.level,y.level,Cmd::Level);
            set(m.pan,x.pan-50,y.pan-50,Cmd::Pan);
        }
        if(!morph.scope||morph.scope==3)for(unsigned b=0;b<4;++b)set(m.sends[b],x.sends[b],y.sends[b],Cmd::Send,b);
        if((!morph.scope||morph.scope==4)&&tr.engine==EngineKind::Sampler){
            set(tr.params[sampler::Filter],x.cutoff,y.cutoff,Cmd::Param,sampler::Filter);
            set(tr.params[sampler::Resonance],x.resonance,y.resonance,Cmd::Param,sampler::Resonance);
        }
        if(done&&morph.amount==100&&(!morph.scope||morph.scope==2)&&(morph.manual<=0||morph.manual==127)){
            const auto& target=morph.manual==0?morph.from:morph.to;
            const auto& finalMix=target.data[t];
            set(m.mute,finalMix.mute,finalMix.mute,Cmd::Mute);
            for(unsigned n=0;n<tr.fx.count();++n){
                auto& fx=tr.fx.slots[n];
                if(!morph.scope && fx.kind!=plugin_effect_kind && fx.kind==finalMix.kinds[n] && fx.bypass!=bool(finalMix.bypass>>n&1)){toggle_bypass(t,n);dirty=true;}
            }
            if(rhythmer_kit_track(project,tr))for(unsigned i=0;i<16u*target.banks;++i){
                bool on=finalMix.pads>>i&1;
                if(on!=tr.pad_muted(i)){set_pad_mute(*this,t,i,on);dirty=true;}
            }
        }
    }
    if(done)morph.to.mask=0;
}
void Context::perf_note(unsigned t,unsigned k,bool down){
    if(!host.playing()||host.count_in()||host.song_playing()||t>=track_count||k>=19)return;
    auto& tr=project.tracks[t];auto& take=perfTake;
    unsigned nowTick=unsigned(written_ticks(host.ticks(),tr.speed)),clip=host.pattern_of(t);
    if(clip>=pattern_count)return;
    if(take.stopped||take.track!=t||take.clip!=clip||nowTick<take.last||take.bank!=tr.bank){
        take={};take.track=t;take.clip=clip;take.bank=tr.bank;take.source=host.break_source_of(t);
        unsigned len=patterns.at[t][clip].length;
        if(len)take.origin=(unsigned(std::max(0,host.position_of(t)))+len-nowTick%len)%len;
    }
    take.last=nowTick;take.note(nowTick,k,down);
}
int Context::perf_destination() const{
    unsigned t=ui.track;
    if(t>=track_count)return -1;
    auto& tr=project.tracks[t];
    if(tr.pattern>=pattern_count)return -1;
    for(unsigned k=1;k<pattern_count;++k){
        unsigned n=(tr.pattern+k)%pattern_count;
        if(patterns.at[t][n]!=Pattern{}||project.pattern_tempo[n]||project.pattern_signature[n])continue;
        // Tempo and meter are shared by every track in the column.
        const bool timing=project.seq_tempo&&(project.pattern_tempo[tr.pattern]||project.pattern_signature[tr.pattern]);
        bool linked=false;
        if(timing&&host.playing())for(unsigned j=0;j<track_count;++j)
            if(project.tracks[j].used()&&host.pattern_of(j)==n)linked=true;
        if(timing)for(unsigned j=0;j<track_count&&!linked;++j)if(j!=t){
            linked=patterns.at[j][n]!=Pattern{};
            for(auto v:project.tracks[j].in_scene)linked|=v==scene_value(n);
        }
        for(auto v:tr.in_scene)linked|=v==scene_value(n);
        for(unsigned j=0;j<project.song.count;++j){auto& a=project.song.clips[j];linked|=(timing||a.track==t)&&a.pattern==n;}
        for(unsigned j=0;j<track_count;++j)if(j!=t&&project.tracks[j].used()&&project.tracks[j].pattern==n&&project.seq_tempo)linked=true;
        if(!linked)return int(n);
    }
    return -1;
}
bool Context::perf_listen(unsigned t,unsigned clip,const Pattern& p){
    free_retired();
    Command cmd{Command::Type::PatternData,uint8_t(t),uint8_t(clip)};
    cmd.data=new Pattern(track_playback(p,project.tracks[t]));
    if(host.send(cmd))return true;
    delete cmd.data;return false;
}
void Context::perf_cancel(){
    if(auditionTrack<track_count&&auditionSlot==~0u&&ui.perf.listening&&(host.playing()||now-auditionGrid<250))stop();
    ui.perf.listening=false;
    if(auditionTrack<track_count && perf_listen(auditionTrack,auditionClip,patterns.at[auditionTrack][auditionClip]))
        auditionTrack=track_count;
}
void Context::perf_apply(bool preview){
    if(auditionTrack<track_count){
        if(!preview&&ui.gen8_mode==Lane&&ui.perf.listening&&ui.perf.revision!=auditionRevision){notice("Wait for preview step");return;}
        perf_cancel();if(preview||auditionTrack<track_count)return;}
    auto& u=ui.perf;
    if(ui.gen8_mode==Snaps){back();return;}
    if(host_recording()||ui.recording||host.song_playing()){notice("Stop recording or Song first");return;}
    if(ui.gen8_mode==Arrange){
        unsigned first=u.first;
        if(first+4>track_count)return;
        if(host.playing()&&project.song.loop_end>project.song.loop_start){notice("Stop before appending to loop");return;}
        for(unsigned t=first;t<first+4;++t){
            auto& tr=project.tracks[t];
            if(frozen_edit(t))return;
            if(!tr.used()||tr.pattern>=pattern_count||patterns.at[t][tr.pattern].empty()||patterns.at[t][tr.pattern].audio.used()){
                notice("Need MIDI on T"+std::to_string(t+1));return;
            }
        }
        auto& song=project.song;
        unsigned bar=songEnd(song),length=u.form==1?16:u.form==2?64:40;
        bool extra=u.extra>=0&&u.parts;
        if(extra){
            if(unsigned(u.extra)>=track_count){notice("Choose a Break track");return;}
            auto& tr=project.tracks[u.extra];
            if((unsigned(u.extra)>=first&&unsigned(u.extra)<first+4)||tr.engine!=EngineKind::Sampler||!tr.break_bars||
               frozen(u.extra)||u.clip>=pattern_count||patterns.at[u.extra][u.clip].empty()){
                notice("Choose a separate Break clip");return;
            }
        }
        uint64_t signature=1;
        for(unsigned i=first;i<first+4;++i)signature=signature*131+project.tracks[i].pattern;
        signature=(((signature*16+first)*3+u.form)*3+u.style)*17+(extra?u.extra+1:0);
        if(extra)signature=(signature*pattern_count+u.clip)*128+u.parts;
        signature*=song_bars+1;
        if(bar&&lastArrangement==signature+bar&&(u.confirm!=48||now-u.confirmAt>4000)){
            u.confirm=48;u.confirmAt=now;notice("Same arrangement / APPEND again");return;
        }
        if(bar+length>song_bars||unsigned(song.marker_count)+7u>song.markers.size()){notice("Song or markers full");return;}
        auto made=std::make_unique<Song>(song);
        Edit edit=begin_edit("Arrange",first,-1,true);
        for(unsigned n=0;n<pattern_count&&edit.arranged_after.size()<7;++n){
            if(n==project.scene||!project.scenes[n].plain())continue;
            bool used=false;
            for(auto& tr:project.tracks)used|=tr.in_scene[n]!=0||scene_muted(tr,n);
            if(used)continue;
            SceneState s{};s.index=uint8_t(n);edit.arranged_before.push_back(s);
            unsigned i=edit.arranged_after.size();s.scene.set_name(sections[i]);
            auto& marker=made->markers[made->marker_count++];marker.bar=bar;
            std::snprintf(marker.name,sizeof(marker.name),"%s",sections[i]);
            for(unsigned j=0;j<(extra?5u:4u);++j){
                unsigned t=j==4?unsigned(u.extra):first+j;
                unsigned p=j==4?u.clip:project.tracks[t].pattern;
                bool play=j==4?(u.parts>>i&1):(partMask(u.style,i)>>j&1);
                s.kept[t]=play?scene_value(p):scene_off;
                if(play&&!made->place({uint8_t(t),uint8_t(p),uint16_t(bar),uint16_t(partLength(u.form,i)),false})){notice("Song clips full");return;}
            }
            edit.arranged_after.push_back(s);bar+=partLength(u.form,i);
        }
        if(edit.arranged_after.size()!=7){notice("Need seven free scenes");return;}
        auto scenes=edit.arranged_after;
        edit.song_after=std::make_unique<Song>(*made);
        if(!edits.push(std::move(edit)))return;
        for(auto& s:scenes)restore_arranged(s);
        lastArrangement=signature+bar;restore_song(*made);dirty=true;back();notice("Added "+std::to_string(length)+" bars");return;
    }
    unsigned t=ui.track,p=track().pattern;
    if(frozen_edit(t)||p>=pattern_count)return;
    Pattern made;
    if(ui.gen8_mode==Lane){
        if(u.locks>>u.pad&1){notice("SHIFT + pad to unlock");return;}
        unsigned slot=mute_pad_slot(project,ui,u.pad);
        if(!rhythmer_kit_track(project,track())||!mute_pad_used(project,ui,slot)){notice("Choose a loaded kit pad");return;}
        made=patterns.at[t][p];
        if(!makeLane(made,u,drum_first_key+slot)){notice("Locked, Euclid or full");return;}
        if(!preview){
            unsigned key=drum_first_key+slot, length=laneLength(made,key);
            bool any=false;
            for(auto& e:made.events)if(e.key==key&&e.tick<length){any=true;break;}
            if(!any&&(u.confirm!=32+int(slot)||now-u.confirmAt>4000)){
                u.confirm=32+int(slot);u.confirmAt=now;
                notice("Empty lane: APPLY again to clear");return;
            }
        }
        u.confirm=-1;
    }else if(ui.gen8_mode==Keep){
        if(track().engine!=EngineKind::Sampler||!track().break_bars||perfTake.track!=t||perfTake.clip!=p||perfTake.bank!=track().bank||!perfTake.count){notice("Play Break FX then stop");return;}
        if(perfTake.overflow){notice("Capture full / replay FX");return;}
        unsigned bar=project.bar_ticks(p);
        if(!u.aligned&&perfTake.last<bar*u.bars){notice("Play longer or reduce bars");return;}
        if(u.aligned&&perfTake.boundary(bar)<bar*u.bars){notice("Not enough complete bars");return;}
        if(!perfTake.render(patterns.at[t][p],made,u.bars*bar,u.aligned?bar:0)){notice("No FX in range or clip full");return;}
        if(preview){
            if(host.playing()||ui.rec_armed){notice("Stop and disarm first");return;}
            if(!perf_listen(t,p,made)){notice("Busy, retry");return;}
            auditionTrack=t;auditionClip=p;auditionRevision=u.revision;u.listening=true;
            auditionSlot=~0u;auditionGrid=now;play();return;
        }
        int target=perf_destination();
        if(target<0){
            notice(project.seq_tempo&&(project.pattern_tempo[p]||project.pattern_signature[p])
                ?"Need a free clip column":"No unused clip");
            return;
        }
        if(target!=u.destination){u.destination=target;notice("Check new clip number");return;}
        p=unsigned(target);
    }else return;
    if(preview){
        if(ui.gen8_mode!=Lane||!host.playing()||host.count_in()||host.pattern_of(t)!=p){notice("Play this clip first");return;}
        if(!perf_listen(t,p,made)){notice("Busy, retry");return;}
        auditionSlot=mute_pad_slot(project,ui,u.pad);auditionGrid=host.ticks()/sixteenth_ticks;
        auditionTrack=t;auditionClip=p;auditionRevision=u.revision;u.listening=true;return;
    }
    if(ui.gen8_mode==Keep){
        const auto source=project.tracks[t].pattern;
        Edit edit=begin_edit("Keep performance",t,int(p),false);
        if(project.seq_tempo){
            edit.kept_tempo=project.pattern_tempo[source];
            edit.kept_signature=project.pattern_signature[source];
        }
        const auto bpm=edit.kept_tempo;
        const auto meter=edit.kept_signature;
        edit.pattern_after=std::make_unique<Pattern>(made);
        if(!edits.push(std::move(edit))){notice("Undo full / clip not saved");return;}
        patterns.at[t][p]=std::move(made);
        if(bpm){project.pattern_tempo[p]=bpm;send({Command::Type::PatternTempo,0,0,uint16_t(p),int16_t(bpm)});}
        if(meter){project.pattern_signature[p]=meter;send({Command::Type::PatternSignature,0,0,uint16_t(p),int16_t(meter)});}
    }else if(!edit_pattern(t,p,"Performance",[&]{patterns.at[t][p]=std::move(made);} ))return;
    sync_pattern(t,p);dirty=true;
    if(ui.gen8_mode==Keep){perfTake={};back();notice("Saved clip "+std::string(1,char(65+p/16))+std::to_string(p%16+1));}
    else notice("Updated pad "+std::to_string(u.pad+1));
}
void Context::restore_arranged(const SceneState& s){
    project.scenes[s.index]=s.scene;
    for(unsigned t=0;t<track_count;++t){
        project.tracks[t].in_scene[s.index]=s.kept[t];
        set_scene_muted(project.tracks[t],s.index,s.muted>>t&1);
    }
}
}

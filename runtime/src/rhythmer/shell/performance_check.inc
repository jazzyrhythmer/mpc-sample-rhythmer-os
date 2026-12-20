// SPDX-License-Identifier: AGPL-3.0-only
// Included from gen8_check.h in namespace rhythmer.
inline int performance_shell_check(){
    auto engine=std::make_unique<EngineHost>();
    auto surface=std::make_unique<Shell>(*engine);
    auto& c=surface->context();
    c.ui.page=PageId::Patterns;c.ui.sheet_open=true;c.ui.gen8_mode=0;c.ui.track=0;
    c.project.song={};c.project.gen8.group=0;
    for(unsigned t=0;t<4;++t){
        c.project.tracks[t].engine=EngineKind::Sampler;c.project.tracks[t].pattern=0;
        c.patterns.at[t][0].add({0,240,36,108});
    }
    auto press=[&](SurfaceButton b,bool down){
        SurfaceEvent e;e.input.kind=SurfaceInput::Kind::Button;e.input.index=uint8_t(b);
        e.input.pressed=down;surface->surface(e,2000);
    };
    for(unsigned mode:{unsigned(Arrange),unsigned(Lane),unsigned(Keep),unsigned(Snaps)}){
        c.perf_open(mode);
        press(SurfaceButton::Erase,true);press(SurfaceButton::Erase,false);
        if(c.ui.ask!=UiState::Ask::None||!c.ui.sheet_open||c.ui.gen8_mode!=mode)return 816;
        press(SurfaceButton::Shift,true);press(SurfaceButton::WheelPush,true);
        press(SurfaceButton::WheelPush,false);press(SurfaceButton::Shift,false);
        if(!c.ui.sheet_open||c.ui.gen8_mode!=(mode==Keep?2:0))return 817;
    }
    c.ui.sheet_row=6;patterns_page.push(c);
    if(c.ui.gen8_mode!=Arrange)return 801;
    c.perf_pad(1);if(c.ui.perf.first!=1)return 821;
    c.perf_pad(13);if(c.ui.perf.first!=1)return 822;
    c.ui.sheet_row=4;patterns_page.push(c);if(c.ui.perf.first!=1)return 823;
    c.perf_pad(12);patterns_page.push(c);if(c.ui.perf.first!=0)return 824;
    c.perf_pad(1);patterns_page.soft(c,2);
    if(c.project.song.count||c.ui.gen8_mode!=Arrange)return 825;
    c.perf_pad(0);
    patterns_page.soft(c,2);
    if(c.project.song.count!=17||c.project.song.marker_count!=7||c.ui.gen8_mode!=0)return 802;
    auto retained=[&]{
        unsigned n=0;
        for(auto& scene:c.project.scenes)if(!scene.plain())++n;
        return n;
    };
    auto count=retained();c.undo();
    if(c.project.song.count||retained()+7!=count)return 803;
    c.redo();if(c.project.song.count!=17||retained()!=count)return 804;
    c.ui.page=PageId::Patterns;c.ui.sheet_open=true;c.ui.gen8_mode=0;c.ui.sheet_row=7;
    patterns_page.push(c);if(c.ui.gen8_mode!=Snaps)return 805;
    c.track().mix.level=85;c.ui.shift=true;c.perf_pad(15);c.ui.shift=false;
    c.track().mix.level=25;c.perf_pad(15);
    if(c.track().mix.level!=85||c.ui.perf.slots!=32768)return 806;
    c.ui.erase=true;c.perf_pad(15);if(!c.perfBank.slots[15].mask)return 807;
    c.now+=4001;c.perf_pad(15);if(!c.perfBank.slots[15].mask)return 826;
    c.perf_pad(15);c.ui.erase=false;if(c.perfBank.slots[15].mask)return 808;
    patterns_page.soft(c,0);if(c.ui.gen8_mode||c.ui.sheet_row!=7)return 809;
    c.track().break_bars=1;c.ui.gen8_mode=2;c.ui.sheet_row=7;
    patterns_page.push(c);
    int target=c.ui.perf.destination;
    if(c.ui.gen8_mode!=Keep||target<=0||target>=int(pattern_count))return 810;
    auto original=c.pattern();
    c.perfTake.track=0;c.perfTake.bank=c.track().bank;c.perfTake.last=3840;
    c.perfTake.note(480,5,true);c.perfTake.note(1200,5,false);
    patterns_page.soft(c,2);
    if(c.pattern()!=original||c.patterns.at[0][target].empty()||c.ui.gen8_mode!=2)return 811;
    c.undo();if(!c.patterns.at[0][target].empty())return 812;
    c.ui.page=PageId::Patterns;c.ui.sheet_open=true;c.ui.gen8_mode=0;
    c.track().engine=EngineKind::Plugin;c.track().plugin=0;
    std::strcpy(c.project.plugins[0].name,"Rhythmer Kit");std::strcpy(c.project.plugins[0].path,"kit");
    c.ui.sheet_row=8;patterns_page.push(c);
    if(c.ui.gen8_mode!=Lane)return 813;
    c.ui.shift=true;c.perf_pad(1);c.ui.shift=false;patterns_page.soft(c,2);
    if(c.pattern()!=original||c.ui.perf.locks!=2)return 814;
    c.select_track(1);
    return c.ui.sheet_open||c.ui.gen8_mode?815:0;
}

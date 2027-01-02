// SPDX-License-Identifier: AGPL-3.0-only
// Focused tests for the CC mapping store and fixed-target resolution.
#include "rhythmer/shell/parameter_cc_binding.h"
#include "rhythmer/shell/midi_config_rows.h"
#include <cassert>
#include <cstring>
#include <iostream>
#include <memory>

using namespace rhythmer;

int main() {
    Settings settings;
    auto& m = settings.parameter_cc;
    assert(m.learn(0, 1, 70) && m.learn(1, 2, 70));
    assert(m.find(1, 70)==0 && m.find(2, 70)==1 && m.find(3, 70)==-1);
    for (unsigned cc : {0, 1, 4, 6, 32, 38, 64, 96, 97, 98, 99, 100, 101, 120, 123, 127})
        assert(!m.learn(2, 1, cc));
    assert(m.learn(2, 1, 70) && m.find(1, 70)==2 && !m.keys[0]);
    assert(m.learn(7, 16, 77));
    assert(!m.learn(8, 1, 72) && !m.learn(3, 0, 73) && !m.learn(3, 17, 74));
    auto p = std::make_unique<Project>();
    p->tracks[0].engine = EngineKind::Sampler;
    p->tracks[1].engine = EngineKind::Sampler;
    assert(midi_row_choices(ParameterK1Row)==0 && midi_row_choices(FixedParameterLearnRow)==0);
    assert(midi_row_value(settings, p->tracks[0], ParameterK3Row) == "Ch 1 CC 70");
    const auto t = fixed_cc_builtin_target(*p, 0, {Binding::Kind::Param, 1, 0, 100, 50});
    assert(t.valid() && t.kind==FixedCcKind::Engine);
    assert(fixed_cc_builtin_binding(*p, 1, t).kind==Binding::Kind::Param);
    p->tracks[1].engine = EngineKind::Midi;
    assert(!fixed_cc_builtin_binding(*p, 1, t).bound());
    // Invalid settings cannot index beyond the actual engine's parameter array.
    const FixedCcTarget bad {FixedCcKind::Engine, 0, 95, unsigned(EngineKind::Sampler), 0};
    assert(!fixed_cc_builtin_binding(*p, 0, bad).bound());
    auto& fx=p->tracks[0].fx.slots[0];
    fx.kind=uint8_t(EffectKind::Filter);
    const auto f=fixed_cc_builtin_target(*p, 0, {Binding::Kind::FxParam, 0, 0, 100, 50});
    assert(f.valid() && fixed_cc_builtin_binding(*p, 0, f).kind==Binding::Kind::FxParam);
    fx.kind=uint8_t(EffectKind::Room);
    assert(!fixed_cc_builtin_binding(*p, 0, f).bound());
    fx.kind=plugin_effect_kind; fx.params[0]=0;
    std::strcpy(p->plugins[0].path, "Rhythmer/Plugins/Filter.so");
    p->plugins[0].id=373;
    const auto plugin=fixed_cc_plugin_target(*p, 0, 0, 5, parameter_cc_hash("Cutoff"));
    assert(plugin.valid() && plugin.kind==FixedCcKind::EffectPlugin);
    assert(fixed_cc_plugin_entry(*p, 0, plugin)==0);
    p->plugins[0].id=374;
    assert(fixed_cc_plugin_entry(*p, 0, plugin)==-1);
    assert(m.learn_fixed(1,70,plugin) && m.find(1,70)==-1 && m.find_fixed(1,70)==0);
    assert(m.fixed_count()==1);
    Settings restored; restored.read(settings.text());
    assert(restored.parameter_cc.keys==m.keys);
    assert(restored.parameter_cc.fixed_count()==1);
    const auto& loaded=restored.parameter_cc.fixed[0].target;
    assert(loaded.identity==plugin.identity && loaded.name==plugin.name && loaded.parameter==plugin.parameter);
    midi_row_step(restored,p->tracks[0],ParameterK2Row,-1);
    assert(restored.parameter_cc.find(2,70)==-1 && restored.parameter_cc.find_fixed(1,70)==0);
    assert(restored.parameter_cc.learn(1,1,70) && restored.parameter_cc.find_fixed(1,70)==-1);
    assert(restored.parameter_cc.learn_fixed(1,70,t) && restored.parameter_cc.find(1,70)==-1);
    restored.parameter_cc.forget_key(128+70);
    assert(restored.parameter_cc.fixed_count()==0);
    restored.read("parameter_cc0=99999\nparameter_cc1=129\nparameter_cc2=abc\nfixed_parameter_cc=198,99,0,1,6,0\nfixed_parameter_cc=198,2,255,1,42,0\n");
    assert(restored.parameter_cc.keys[0]==0 && restored.parameter_cc.keys[1]==0 && restored.parameter_cc.keys[2]==0);
    assert(restored.parameter_cc.fixed_count()==0);
    for (unsigned i=0; i<16; ++i) assert(restored.parameter_cc.learn_fixed(1,70+i,t));
    assert(!restored.parameter_cc.learn_fixed(1,90,t));
    assert(restored.parameter_cc.learn_fixed(1,85,plugin) && restored.parameter_cc.fixed_count()==16);
    restored.midi.remote_channel=5; restored.midi.play_cc=99; restored.midi.sync_in=MidiSync::Clock;
    assert(restored.parameter_cc.learn(0, 3, 92) && restored.parameter_cc.count()==17);
    restored.parameter_cc.clear();
    assert(restored.parameter_cc.count()==0 && restored.parameter_cc.fixed_count()==0);
    Settings cleared; cleared.read(restored.text());
    assert(cleared.parameter_cc.count()==0 && cleared.midi.remote_channel==5 &&
           cleared.midi.play_cc==99 && cleared.midi.sync_in==MidiSync::Clock);
    assert(midi_row_shown(ClearParameterLearnRow) && midi_row_choices(ClearParameterLearnRow)==0 &&
           std::string(midi_row_name(ClearParameterLearnRow))=="Clear all MIDI Learn");
    restored.reset_factory(); assert(restored.parameter_cc.fixed_count()==0);
    UiState ui; ui.page=PageId::Stage;
    assert(parameter_cc_page(ui));
    ui.page=PageId::Patterns;
    assert(fixed_parameter_cc_page(ui) && !parameter_cc_page(ui));
    ui.page=PageId::MidiConfig; assert(!fixed_parameter_cc_page(ui));
    ui.page=PageId::Stage; ui.menu=1; assert(!fixed_parameter_cc_page(ui));
    ui.menu=0; ui.card.state=1; assert(!fixed_parameter_cc_page(ui));
    assert(parameter_cc_sound({Binding::Kind::FxParam, 0, 0, 100, 50},p->tracks[0]));
    assert(!parameter_cc_sound({Binding::Kind::MidiRow, 0, 0, 127, 50},p->tracks[0]));
    Binding pan {Binding::Kind::Pan,0,-50,50,0}; assert(pan.at(0)==-50 && pan.at(64)==0 && pan.at(127)==50);
    // V2: unchanged storage layout and selected-relative values; absolute locked targets coexist.
    static_assert(sizeof(FixedCcTarget)==24 && sizeof(FixedCcMapping)==32 && sizeof(ParameterCcMap)==528,
                  "v2 must preserve v1 storage layout on ARM64 and x86_64");
    static_assert(unsigned(FixedCcKind::Engine)==1 && unsigned(FixedCcKind::EffectPlugin)==4);
    p->tracks[0].engine = EngineKind::Sampler;
    p->tracks[1].engine = EngineKind::Sampler;
    p->tracks[0].params[1] = 37;
    p->tracks[1].params[1] = 91;
    const auto locked_engine = locked_cc_builtin_target(*p, 0, {Binding::Kind::Param, 1, 0, 100, 37});
    assert(locked_engine.locked() && locked_cc_track(locked_engine)==0);
    assert(locked_cc_builtin_binding(*p, locked_engine).value==37);
    assert(relative_cc_target(locked_engine).kind==FixedCcKind::Engine);
    assert(fixed_cc_builtin_binding(*p, 1, relative_cc_target(locked_engine)).value==91);
    p->tracks[0].engine = EngineKind::Midi;
    assert(!locked_cc_builtin_binding(*p, locked_engine).bound());
    p->tracks[0].engine = EngineKind::Sampler;
    p->chain(0).slots[0] = {uint8_t(EffectKind::Filter), false, {33, 44, 0, 0, 0, 0}};
    p->chain(1).slots[0] = {uint8_t(EffectKind::Filter), false, {91, 20, 0, 0, 0, 0}};
    const auto locked_fx = locked_cc_builtin_target(*p, 0, {Binding::Kind::FxParam, 0, 0, 100, 33});
    assert(locked_fx.kind==FixedCcKind::LockedEffect && locked_cc_track(locked_fx)==0);
    assert(locked_cc_builtin_binding(*p,locked_fx).id==0 && locked_cc_builtin_binding(*p,locked_fx).value==33);
    assert(fixed_cc_builtin_binding(*p,1,relative_cc_target(locked_fx)).value==91);
    p->chain(master_chain).slots[0] = {uint8_t(EffectKind::Filter), false, {41, 12, 0, 0, 0, 0}};
    p->chain(bus_chain(0)).slots[0] = {uint8_t(EffectKind::Filter), false, {59, 12, 0, 0, 0, 0}};
    const auto locked_master = locked_cc_builtin_target(*p, 0, {Binding::Kind::FxParam, int32_t(master_chain*64), 0, 100, 41});
    const auto locked_bus = locked_cc_builtin_target(*p, 1, {Binding::Kind::FxParam, int32_t(bus_chain(0)*64), 0, 100, 59});
    assert(locked_master.valid() && locked_master.locked() && locked_cc_track(locked_master)<0);
    assert(!relative_cc_target(locked_master).valid());
    assert(locked_cc_builtin_binding(*p,locked_master).value==41 && locked_cc_builtin_binding(*p,locked_bus).value==59);
    p->chain(master_chain).slots[0].kind=uint8_t(EffectKind::Room);
    assert(!locked_cc_builtin_binding(*p,locked_master).bound());
    assert(!locked_cc_builtin_target(*p,0,{Binding::Kind::FxParam,int32_t(loop_chain(0)*64),0,100,50}).valid());
    const FixedCcTarget malformed {FixedCcKind::LockedEffect, uint8_t(locked_cc_slot(locked_parameter_chains,0)), 0, unsigned(EffectKind::Filter), 0};
    assert(!malformed.valid() && !locked_cc_builtin_binding(*p,malformed).bound());
    p->chain(master_chain).slots[0]={plugin_effect_kind,false,{0,0,0,0,0,0}};
    p->plugins[0].id=373;
    const FixedCcTarget locked_plugin {FixedCcKind::LockedEffectPlugin,uint8_t(locked_cc_slot(master_chain,0)),5,plugin.identity,plugin.name};
    assert(locked_plugin.valid() && locked_cc_plugin_entry(*p,locked_plugin)==0);
    p->plugins[0].id=374;
    assert(locked_cc_plugin_entry(*p,locked_plugin)<0);
    const auto locked_level=locked_cc_builtin_target(*p,0,{Binding::Kind::Level,0,0,127,p->tracks[0].mix.level});
    assert(locked_cc_track(locked_level)==0 && locked_cc_builtin_binding(*p,locked_level).kind==Binding::Kind::Level);
    assert(restored.parameter_cc.learn_fixed(1,70,t) && restored.parameter_cc.learn_fixed(1,71,locked_master) &&
           restored.parameter_cc.learn_fixed(2,70,locked_plugin));
    Settings mixed; mixed.read(restored.text());
    assert(mixed.parameter_cc.fixed_count()==3 && mixed.parameter_cc.fixed[0].target.kind==FixedCcKind::Engine);
    assert(mixed.parameter_cc.fixed[1].target.kind==FixedCcKind::LockedEffect && mixed.parameter_cc.fixed[1].target.slot==locked_master.slot);
    assert(mixed.parameter_cc.fixed[2].target.kind==FixedCcKind::LockedEffectPlugin && mixed.parameter_cc.fixed[2].target.identity==plugin.identity);
    assert(midi_row_choices(GlobalParameterLearnRow)==0 && midi_row_parameter_learns(GlobalParameterLearnRow));
    UiState global_ui; global_ui.page=PageId::Motion;
    assert(locked_parameter_cc_page(global_ui) && !fixed_parameter_cc_page(global_ui));
    global_ui.page=PageId::Project; assert(!locked_parameter_cc_page(global_ui));
    global_ui.page=PageId::Stage; global_ui.options=UiState::Options::Track; assert(!locked_parameter_cc_page(global_ui));
    // Momentary pad bypass is persisted in the existing locked FX descriptor, not a new layout.
    const auto effect_pad = locked_cc_bypass_capture(*p,0,0);
    assert(effect_pad.valid() && locked_cc_is_bypass(effect_pad) && locked_cc_track(effect_pad)==0);
    assert(!relative_cc_target(effect_pad).valid() && !locked_cc_builtin_binding(*p,effect_pad).bound());
    p->chain(0).slots[0].kind=uint8_t(EffectKind::Room);
    assert(!locked_cc_bypass_from(*p,effect_pad).valid());
    p->plugins[0].id=373;
    const auto plugin_pad = locked_cc_bypass_capture(*p,master_chain,0);
    assert(plugin_pad.valid() && locked_cc_is_bypass(plugin_pad) && plugin_pad.kind==FixedCcKind::LockedEffectPlugin);
    assert(!relative_cc_target(plugin_pad).valid() && locked_cc_bypass_from(*p,plugin_pad).valid());
    p->plugins[0].id=374;
    assert(!locked_cc_bypass_from(*p,plugin_pad).valid());
    assert(mixed.parameter_cc.learn_fixed(10,83,effect_pad) && mixed.parameter_cc.learn_fixed(10,84,plugin_pad));
    Settings pad_settings; pad_settings.read(mixed.text());
    assert(pad_settings.parameter_cc.fixed_count()==5);
    assert(locked_cc_is_bypass(pad_settings.parameter_cc.fixed[unsigned(pad_settings.parameter_cc.find_fixed(10,83))].target));
    assert(locked_cc_is_bypass(pad_settings.parameter_cc.fixed[unsigned(pad_settings.parameter_cc.find_fixed(10,84))].target));
    assert(midi_row_choices(FxBypassLearnRow)==0 && midi_row_parameter_learns(FxBypassLearnRow));
    std::cout << "parameter CC global and FX pad mappings ok\n";
}

// SPDX-License-Identifier: AGPL-3.0-only
#pragma once
#include "rhythmer/shell/bindings.h"
#include "rhythmer/shell/parameter_cc.h"
#include "rhythmer/engine/effect_info.h"
#include <cstring>

namespace rhythmer {

// Do not turn browser, settings, sequencer, edit-sheet or transport/navigation controls from mapped CCs.
// Contextual K cards are evaluated when the message comes, just as on the panel; they never move the cursor.
inline bool parameter_cc_unblocked(const UiState& ui) {
    return !(ui.card.state || ui.menu || ui.history || ui.exit_open || ui.ask != UiState::Ask::None ||
        ui.move_open || ui.map_open || ui.loop_sheet || (ui.page == PageId::Song && (ui.jam_sheet || ui.song_export)) ||
        ui.name.open() || ui.lesson || ui.picker_open || ui.sheet_open || ui.seq_held ||
        ui.erase || ui.held_step >= 0 || ui.options != UiState::Options::None || ui.levels_sheet || ui.colour_sheet ||
        ui.copying != UiState::Copying::Off);
}
inline bool parameter_cc_page(const UiState& ui) {
    if (!parameter_cc_unblocked(ui)) return false;
    switch (ui.page) {
    case PageId::Stage: case PageId::Edit: case PageId::Keys: case PageId::Pads:
    case PageId::PadPage: case PageId::PlayPage: case PageId::EnvelopePage: case PageId::FilterPage:
    case PageId::PadMix: case PageId::PadFilterPage: case PageId::FilterEnvPage: case PageId::CloudPage:
    case PageId::Rack: case PageId::PadFx: case PageId::KnobFx:
    case PageId::Mixer: case PageId::Sends: case PageId::Bus: case PageId::Master: case PageId::Compressor:
        return true;
    default: return false;
    }
}
inline bool fixed_parameter_cc_page(const UiState& ui) {
    if (parameter_cc_page(ui)) return true;
    return parameter_cc_unblocked(ui) && (ui.page == PageId::Patterns || ui.page == PageId::Song || ui.page == PageId::Roll);
}
inline uint64_t fixed_cc_plugin_identity(const PluginRef& ref) {
    if (!ref.used()) return 0;
    const auto path = std::string_view(ref.path, strnlen(ref.path, sizeof(ref.path)));
    return parameter_cc_hash(std::to_string(ref.id), parameter_cc_hash(path));
}
inline FixedCcTarget fixed_cc_builtin_target(const Project& p, unsigned track, const Binding& b) {
    if (track >= track_count || !b.bound()) return {};
    const auto& t = p.tracks[track];
    using K = Binding::Kind;
    if (b.kind == K::Param && t.engine != EngineKind::None && t.engine != EngineKind::Midi && t.engine != EngineKind::Plugin &&
        b.id >= 0 && unsigned(b.id) < engine_info(t.engine).param_count && engine_info(t.engine).params[b.id].label)
        return {FixedCcKind::Engine, 0, uint16_t(b.id), unsigned(t.engine), 0};
    if (b.kind == K::FxParam && b.id >= 0 && unsigned(b.id) / 64 == track) {
        const unsigned slot = unsigned(b.id) / 8 % 8, parameter = unsigned(b.id) % 8;
        if (slot < max_slots && parameter < effect_params) {
            const auto& fx = p.chain(track).slots[slot];
            if (fx.kind && fx.kind < plugin_effect_kind && effect_info(EffectKind(fx.kind)).params[parameter].label)
                return {FixedCcKind::Effect, uint8_t(slot), uint16_t(parameter), fx.kind, 0};
        }
    }
    return {};
}
inline Binding fixed_cc_builtin_binding(const Project& p, unsigned track, const FixedCcTarget& target) {
    if (track >= track_count || !target.valid()) return {};
    const auto& t = p.tracks[track];
    using K = Binding::Kind;
    const auto parameter = target.parameter;
    if (target.kind == FixedCcKind::Engine && unsigned(t.engine) == target.identity &&
        t.engine != EngineKind::None && t.engine != EngineKind::Midi && t.engine != EngineKind::Plugin && parameter < engine_info(t.engine).param_count) {
        const auto& info = engine_info(t.engine).params[parameter];
        if (info.label) return {K::Param, parameter, info.min, info.max, t.params[parameter]};
    }
    if (target.kind == FixedCcKind::Effect && target.slot < max_slots && parameter < effect_params) {
        const auto& fx = p.chain(track).slots[target.slot];
        if (fx.kind == target.identity && fx.kind && fx.kind < plugin_effect_kind) {
            const auto& info = effect_info(EffectKind(fx.kind)).params[parameter];
            if (info.label) return {K::FxParam, int32_t(track * 64 + target.slot * 8 + parameter), info.min, info.max, fx.params[parameter]};
        }
    }
    return {};
}
inline FixedCcTarget fixed_cc_plugin_target(const Project& p, unsigned track, unsigned entry, unsigned parameter, uint64_t name) {
    if (track >= track_count || entry >= max_plugins || parameter >= 0x4000 || !name) return {};
    const auto identity = fixed_cc_plugin_identity(p.plugins[entry]);
    if (!identity) return {};
    const auto& t = p.tracks[track];
    if (t.engine == EngineKind::Plugin && t.plugin == entry)
        return {FixedCcKind::InstrumentPlugin, 0, uint16_t(parameter), identity, name};
    const auto& chain = p.chain(track);
    for (unsigned slot = 0; slot < chain.count(); ++slot) {
        const auto& fx = chain.slots[slot];
        if (fx.kind == plugin_effect_kind && unsigned(fx.params[0]) == entry)
            return {FixedCcKind::EffectPlugin, uint8_t(slot), uint16_t(parameter), identity, name};
    }
    return {};
}
inline int fixed_cc_plugin_entry(const Project& p, unsigned track, const FixedCcTarget& target) {
    if (track >= track_count || !target.valid()) return -1;
    const auto& t = p.tracks[track];
    unsigned entry = max_plugins;
    if (target.kind == FixedCcKind::InstrumentPlugin && t.engine == EngineKind::Plugin) entry = t.plugin;
    else if (target.kind == FixedCcKind::EffectPlugin && target.slot < p.chain(track).count()) {
        const auto& fx = p.chain(track).slots[target.slot];
        if (fx.kind == plugin_effect_kind) entry = unsigned(fx.params[0]);
    }
    return entry < max_plugins && fixed_cc_plugin_identity(p.plugins[entry]) == target.identity ? int(entry) : -1;
}
// A bypass assignment is a separate Global job encoded inside the existing locked FX descriptor.
// Built-in FX name=0 was unused; plugin targets require both this reserved name and max parameter sentinel.
// The Settings/Context layouts and on-disk fields remain unchanged.
constexpr uint64_t locked_cc_bypass_name = 0x4658425950415353ull; // FXBYPASS
inline bool locked_cc_is_bypass(const FixedCcTarget& target) {
    return target.name == locked_cc_bypass_name &&
        ((target.kind == FixedCcKind::LockedEffect && target.parameter == 0) ||
         (target.kind == FixedCcKind::LockedEffectPlugin && target.parameter == 0x3fff));
}
inline FixedCcTarget locked_cc_bypass_capture(const Project& p, unsigned chain, unsigned slot) {
    if (chain >= locked_parameter_chains || slot >= p.chain(chain).count()) return {};
    const auto& fx = p.chain(chain).slots[slot];
    const uint8_t address = uint8_t(locked_cc_slot(chain, slot));
    if (fx.kind == plugin_effect_kind) {
        const unsigned entry = unsigned(fx.params[0]);
        if (entry >= max_plugins) return {};
        const auto identity = fixed_cc_plugin_identity(p.plugins[entry]);
        if (!identity) return {};
        return {FixedCcKind::LockedEffectPlugin, address, 0x3fff, identity, locked_cc_bypass_name};
    }
    if (fx.kind && fx.kind < plugin_effect_kind)
        return {FixedCcKind::LockedEffect, address, 0, fx.kind, locked_cc_bypass_name};
    return {};
}
inline FixedCcTarget locked_cc_bypass_from(const Project& p, const FixedCcTarget& target) {
    if (!target.valid() || (target.kind != FixedCcKind::LockedEffect && target.kind != FixedCcKind::LockedEffectPlugin)) return {};
    const auto bypass = locked_cc_bypass_capture(p, locked_cc_chain(target.slot), locked_cc_effect_slot(target.slot));
    return bypass.valid() && bypass.kind == target.kind && bypass.identity == target.identity ? bypass : FixedCcTarget {};
}
// Fixed Global targets continue to work after both the page and track change.
// Keep browser/record/trim/chop, system settings and all open modal sheets outside this path.
inline bool locked_parameter_cc_page(const UiState& ui) {
    if (!parameter_cc_unblocked(ui)) return false;
    if (parameter_cc_page(ui)) return true;
    switch (ui.page) {
    case PageId::Patterns: case PageId::Song: case PageId::Roll: case PageId::StepEdit:
    case PageId::Motion: case PageId::Scenes: case PageId::Looper: case PageId::FaderPage:
    case PageId::FlexBeat: case PageId::Tempo: case PageId::ModPage: case PageId::FollowPage:
    case PageId::Punch: case PageId::TimeCorrect: return true;
    default: return false;
    }
}
// The physical knob's identity is captured as absolute. The original Learn parameter CC row converts
// track targets back to the original relative form; the Global row keeps them exactly as captured.
inline FixedCcTarget relative_cc_target(FixedCcTarget target) {
    if (locked_cc_is_bypass(target)) return {}; // never turn a bypass job into a continuous knob
    if (!target.locked()) return target; // also accept old transient/loaded descriptors
    switch (target.kind) {
    case FixedCcKind::LockedEngine: target.kind = FixedCcKind::Engine; target.slot = 0; break;
    case FixedCcKind::LockedInstrumentPlugin: target.kind = FixedCcKind::InstrumentPlugin; target.slot = 0; break;
    case FixedCcKind::LockedEffect: case FixedCcKind::LockedEffectPlugin:
        if (locked_cc_chain(target.slot) >= track_count) return {}; // master/bus never follow selected track
        target.kind = target.kind == FixedCcKind::LockedEffect ? FixedCcKind::Effect : FixedCcKind::EffectPlugin;
        target.slot = uint8_t(locked_cc_effect_slot(target.slot));
        break;
    default: return {}; // these global-only controls have no v1 relative named kind
    }
    return target.valid() ? target : FixedCcTarget {};
}
inline FixedCcTarget locked_cc_builtin_target(const Project& p, unsigned track, const Binding& b) {
    if (track >= track_count || !b.bound()) return {};
    using K = Binding::Kind;
    const auto relative = fixed_cc_builtin_target(p, track, b);
    if (relative.kind == FixedCcKind::Engine)
        return {FixedCcKind::LockedEngine, uint8_t(track), relative.parameter, relative.identity, 0};
    if (b.kind == K::FxParam && b.id >= 0) {
        const unsigned chain = unsigned(b.id) / 64, slot = unsigned(b.id) / 8 % 8, parameter = unsigned(b.id) % 8;
        if (chain < locked_parameter_chains && slot < p.chain(chain).count() && parameter < effect_params) {
            const auto& fx = p.chain(chain).slots[slot];
            if (fx.kind && fx.kind < plugin_effect_kind && effect_info(EffectKind(fx.kind)).params[parameter].label)
                return {FixedCcKind::LockedEffect, uint8_t(locked_cc_slot(chain, slot)), uint16_t(parameter), fx.kind, 0};
        }
    }
    if (b.kind == K::Level) return {FixedCcKind::LockedLevel, uint8_t(track)};
    if (b.kind == K::Pan) return {FixedCcKind::LockedPan, uint8_t(track)};
    if (b.kind == K::Send && b.id >= 0 && unsigned(b.id) < bus_count)
        return {FixedCcKind::LockedSend, uint8_t(track), uint16_t(b.id)};
    if (b.kind == K::BusReturn && b.id >= 0 && unsigned(b.id) < bus_count)
        return {FixedCcKind::LockedBusReturn, uint8_t(b.id)};
    if (b.kind == K::CompAttack || b.kind == K::CompRelease || b.kind == K::CompAmount || b.kind == K::CompBoost)
        return {FixedCcKind::LockedCompressor, 0, uint16_t(b.kind == K::CompAttack ? 0 : b.kind == K::CompRelease ? 1 : b.kind == K::CompAmount ? 2 : 3)};
    return {};
}
inline int locked_cc_track(const FixedCcTarget& target) {
    if (!target.valid()) return -1;
    switch (target.kind) {
    case FixedCcKind::LockedEngine: case FixedCcKind::LockedInstrumentPlugin:
    case FixedCcKind::LockedLevel: case FixedCcKind::LockedPan: case FixedCcKind::LockedSend: return int(target.slot);
    case FixedCcKind::LockedEffect: case FixedCcKind::LockedEffectPlugin: {
        const unsigned chain = locked_cc_chain(target.slot);
        return chain < track_count ? int(chain) : -1;
    }
    default: return -1;
    }
}
inline Binding locked_cc_builtin_binding(const Project& p, const FixedCcTarget& target) {
    if (!target.valid() || !target.locked() || locked_cc_is_bypass(target)) return {};
    using K = Binding::Kind;
    switch (target.kind) {
    case FixedCcKind::LockedEngine:
        return fixed_cc_builtin_binding(p, target.slot, relative_cc_target(target));
    case FixedCcKind::LockedEffect: {
        const unsigned chain = locked_cc_chain(target.slot), slot = locked_cc_effect_slot(target.slot), parameter = target.parameter;
        const auto& fx = p.chain(chain).slots[slot];
        if (slot >= p.chain(chain).count() || fx.kind != target.identity || !fx.kind || fx.kind >= plugin_effect_kind) return {};
        const auto& info = effect_info(EffectKind(fx.kind)).params[parameter];
        return info.label ? Binding {K::FxParam, int32_t(chain * 64 + slot * 8 + parameter), info.min, info.max, fx.params[parameter]} : Binding {};
    }
    case FixedCcKind::LockedLevel:
        return p.tracks[target.slot].used() ? Binding {K::Level, 0, 0, 127, p.tracks[target.slot].mix.level} : Binding {};
    case FixedCcKind::LockedPan:
        return p.tracks[target.slot].used() ? Binding {K::Pan, 0, -50, 50, p.tracks[target.slot].mix.pan} : Binding {};
    case FixedCcKind::LockedSend:
        return p.tracks[target.slot].used() ? Binding {K::Send, target.parameter, 0, 100, p.tracks[target.slot].mix.sends[target.parameter]} : Binding {};
    case FixedCcKind::LockedBusReturn: return {K::BusReturn, target.slot, 0, 100, p.buses[target.slot].level};
    case FixedCcKind::LockedCompressor: {
        const auto& comp = p.compressor;
        switch (target.parameter) {
        case 0: return {K::CompAttack, 0, 0, 100, comp.attack};
        case 1: return {K::CompRelease, 0, 0, 100, comp.release};
        case 2: return {K::CompAmount, 0, 0, 100, comp.amount};
        case 3: return {K::CompBoost, 0, 0, 24, comp.boost};
        default: return {};
        }
    }
    default: return {};
    }
}
inline FixedCcTarget locked_cc_plugin_target(const Project& p, const UiState& ui, unsigned entry, unsigned parameter, uint64_t name) {
    if (ui.track >= track_count || entry >= max_plugins || parameter >= 0x4000 || !name) return {};
    const auto identity = fixed_cc_plugin_identity(p.plugins[entry]);
    if (!identity) return {};
    const int chain = fx_door_chain(p, ui);
    if (chain >= 0) {
        if (unsigned(chain) >= locked_parameter_chains) return {}; // no pad, loop, input or submix FX in v2
        const unsigned cursor = ui.fx_cursor[UiState::cursor_of(unsigned(chain))];
        if (cursor >= p.chain(unsigned(chain)).count()) return {};
        const auto& effect = p.chain(unsigned(chain)).slots[cursor];
        if (effect.kind != plugin_effect_kind || unsigned(effect.params[0]) != entry) return {};
        return {FixedCcKind::LockedEffectPlugin, uint8_t(locked_cc_slot(unsigned(chain), cursor)), uint16_t(parameter), identity, name};
    }
    const auto& track = p.tracks[ui.track];
    if (track.engine == EngineKind::Plugin && track.plugin == entry)
        return {FixedCcKind::LockedInstrumentPlugin, ui.track, uint16_t(parameter), identity, name};
    return {};
}
inline int locked_cc_plugin_entry(const Project& p, const FixedCcTarget& target) {
    if (!target.valid()) return -1;
    unsigned entry = max_plugins;
    if (target.kind == FixedCcKind::LockedInstrumentPlugin) {
        const auto& track = p.tracks[target.slot];
        if (track.engine == EngineKind::Plugin) entry = track.plugin;
    } else if (target.kind == FixedCcKind::LockedEffectPlugin) {
        const unsigned chain = locked_cc_chain(target.slot), slot = locked_cc_effect_slot(target.slot);
        if (slot < p.chain(chain).count()) {
            const auto& fx = p.chain(chain).slots[slot];
            if (fx.kind == plugin_effect_kind) entry = unsigned(fx.params[0]);
        }
    }
    return entry < max_plugins && fixed_cc_plugin_identity(p.plugins[entry]) == target.identity ? int(entry) : -1;
}
inline bool parameter_cc_sound(const Binding& b, const Track& t) {
    if (!b.bound()) return false;
    using K = Binding::Kind;
    switch (b.kind) {
    case K::Param: return t.engine != EngineKind::Midi && b.id >=0 && unsigned(b.id) < max_params;
    case K::PluginParam: case K::FxParam: case K::KnobParam: case K::PadFxParam:
    case K::Level: case K::Pan: case K::Send: case K::PadSend: case K::BusReturn:
    case K::Strip: case K::SubMix:
    case K::PadPitch: case K::PadFine: case K::PadLevel: case K::PadPan:
    case K::PadAttack: case K::PadDecay: case K::PadRelease: case K::PadSustain:
    case K::PadFilterType: case K::PadCutoff: case K::PadResonance:
    case K::PadFAttack: case K::PadFDecay: case K::PadFSustain: case K::PadFRelease: case K::PadFAmount:
    case K::CompAttack: case K::CompRelease: case K::CompAmount: case K::CompBoost:
    case K::PadCloud: case K::MacroValue: return true;
    default: return false;
    }
}
inline Binding parameter_cc_binding(const Project& p, const UiState& ui, const Pattern& pattern, unsigned slot) {
    if (!parameter_cc_page(ui) || slot >= parameter_cc_count || ui.track >= track_count) return {};
    const auto& t = p.tracks[ui.track];
    using K = Binding::Kind;
    if (slot == 6) return {K::Level, 0, 0, 127, t.mix.level};
    if (slot == 7) return {K::Pan, 0, -50, 50, t.mix.pan};
    const auto b = page_bindings(p, ui, pattern, slot >= 3)[slot % 3];
    return parameter_cc_sound(b, t) ? b : Binding {};
}
} // namespace rhythmer

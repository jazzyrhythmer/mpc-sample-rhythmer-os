// SPDX-License-Identifier: AGPL-3.0-only
// Copyright (C) 2026 Kerem Kilic (Ellic Studio)
#include "rhythmer/shell/mute_mode.h"
#include "rhythmer/shell/bindings.h"
#include "rhythmer/shell/parameter_cc_binding.h"
#include "rhythmer/shell/mixer_channels.h"
#include "rhythmer/shell/looper_jobs.h"
#include "rhythmer/shell/note_fx_view.h"
#include "rhythmer/shell/context.h"
#include "rhythmer/engine/engine_host.h"
#include "rhythmer/engine/effect_info.h"

namespace rhythmer {

void mute_button(Context& c, bool pressed) {
    auto& ui = c.ui;
    if (pressed) {
        if (ui.sample_held && !ui.shift) { // Sample + Mute: the light show on or off; Mute's release does nothing
            ui.sample_used = true;
            ui.light_show = !ui.light_show;
            c.notice(ui::Icon::Bulb, ui.light_show ? "Light show on" : "Light show off");
            return;
        }
        if (ui.shift) { ui.shift_used = true; unmute_all(c); return; } // its release changes nothing: Mute was not held
        ui.mute = true; ui.mute_down = c.now; ui.mute_used = false;
        return;
    }
    if (!ui.mute) return;
    ui.mute = false;
    // A tap turns the latch on or off; a hold (or one that muted something) leaves it as it was. On a door to a chain
    // (the mixer's FX block, a chain page, Stage's FX: shell/bindings.h fx_door_chain) or on Stage's MIDI FX, with no latch to undo, a tap
    // switches the effect in hand off or on instead (held, it still mutes); on a plug-in's own page that takes Mute
    // (sample_screen.h keys()), the tap is the plug-in's.
    if (!ui.mute_used && c.now - ui.mute_down <= mute_hold_ms) {
        if (!ui.mute_latch && (mute_effect(c) || mute_note_fx(c) || c.plugin_screen_key(ScreenKey::Mute))) return;
        ui.mute_latch = !ui.mute_latch;
    }
}

bool mute_effect(Context& c) {
    if (c.ui.fx_panel) return false; // a plug-in's full page: Mute is its own, where it takes it
    const int chain = fx_door_chain(c.project, c.ui); // the mixer's FX block, a chain page, Stage's FX ((b) step 6)
    if (chain < 0) return false;
    const auto& fx = c.project.chain(unsigned(chain));
    const unsigned slot = c.ui.fx_cursor[UiState::cursor_of(unsigned(chain))];
    if (slot >= fx.count()) return false; // the plus: the latch, as anywhere
    // A physical FX MUTE tap also selects that exact slot for the dedicated MIDI pad bypass learner.
    // Incoming learned pad messages use toggle_bypass directly and never overwrite this physical target.
    c.last_parameter_cc_target = locked_cc_bypass_capture(c.project, unsigned(chain), slot);
    c.toggle_bypass(unsigned(chain), slot);
    const auto& s = fx.slots[slot];
    c.notice(ui::Icon::Power, notice_name(effect_info(EffectKind(s.kind)).name) + (s.bypass ? " off" : " on"));
    return true;
}

bool mute_note_fx(Context& c) {
    const int slot = note_fx_hand(c.project, c.ui);
    if (slot < 0) return false; // the plus: the latch, as anywhere
    if (note_fx_full(c.project, c.ui) && note_fx_entry(c.project, c.ui) >= 0 && c.plugin_screen_key(ScreenKey::Mute)) return true; // a plug-in's page that takes it
    const auto& s = c.track().note_fx.slots[size_t(slot)];
    const bool was = s.bypass;
    c.toggle_note_fx(unsigned(slot));
    if (s.bypass != was) c.notice(ui::Icon::Power, note_fx_name(c.project, s) + (s.bypass ? " off" : " on")); // a frozen track asks instead
    return true;
}

bool pad_muted_now(const Context& c, unsigned t, unsigned kit) {
    t %= track_count;
    int position = c.host.playing() ? c.host.position_of(t) : -1;
    return pad_muted_now(c.project.tracks[t], c.patterns.at[t][c.host.pattern_of(t) % pattern_count], position, kit);
}

// The mute as set, and as heard now (a mute lane may have moved it, issue 32). With Seq Record on, the selected
// track's pattern keeps it on the pad's mute lane, where it plays.
void set_pad_mute(Context& c, unsigned t, unsigned kit, bool on) {
    t %= track_count; kit %= sampler_pads;
    auto& track = c.project.tracks[t];
    if (track.pad_muted(kit) == on && pad_muted_now(c, t, kit) == on) return;
    track.set_pad_muted(kit, on);
    Command cmd {Command::Type::PadMute, uint8_t(t), 0, uint16_t(kit), int16_t(on)};
    cmd.position = c.mute_grid(t); // issue 40: on the next step of Q while Mute quantize is on
    c.send(cmd);
    if (t == c.ui.track % track_count) // on the lane where it is heard: the next step of Q (written ticks)
        c.record_motion(motion_lane(motion_pad_mute, kit), on, cmd.position ? c.patterns.at[t][c.host.pattern_of(t) % pattern_count].q() : 0);
}

void mute_pad(Context& c, unsigned pad, bool kit_pads, bool key_pads) {
    if (c.ui.page == PageId::Looper) { loop_mute_pad(c, pad); return; } // the loop tracks, a column each
    auto& ui = c.ui;
    ui.mute_used = true;
    pad %= 16;
    if (mute_on_others(ui)) { // the mixer's second row: a submix mutes and solos, a bus mutes; the input and master neither
        const int n = pad_other(ui, pad);
        if (n < 0) return;
        const auto kind = channel_kind(unsigned(n));
        if (ui.shift) {
            ui.shift_used = true;
            if (kind == ChannelKind::Submix) c.set_channel_solo(unsigned(n), !c.project.subs[channel_sub(unsigned(n))].mix.solo);
            return;
        }
        if (kind == ChannelKind::Submix) c.set_channel_mute(unsigned(n), !c.project.subs[channel_sub(unsigned(n))].mix.mute);
        else if (kind == ChannelKind::Bus) c.set_channel_mute(unsigned(n), !c.project.buses[channel_bus(unsigned(n))].mute);
        return;
    }
    if (!mute_on_kit(ui, kit_pads || rhythmer_kit_mute(c.project,ui,key_pads))) { // the tracks
        const auto& track = c.project.tracks[pad];
        const auto& mix = track.mix;
        if (ui.shift) {
            ui.shift_used = true;
            // An empty track is not soloed (the engine counts no solo on it); one an older project kept soloed goes off.
            if (!track.used() && !mix.solo) { c.notice(ui::Icon::Ban, "Track " + std::to_string(pad + 1) + " empty"); return; }
            c.set_solo(pad, !mix.solo);
        }
        else c.set_mute(pad, !c.track_muted(pad));
        return;
    }
    auto& t = c.track();
    if(rhythmer_kit_track(c.project,t) && c.frozen_edit(ui.track))return; // a printed mix cannot isolate its pads
    if(rhythmer_kit_track(c.project,t) && ui.drum_voices.entry!=t.plugin){c.notice("Kit loading");return;}
    unsigned kit = mute_pad_slot(c.project,ui,pad);
    if (!mute_pad_used(c.project,ui,kit)) { c.notice(pad_text("Empty", kit)); return; }
    if (!ui.shift) { const bool on=!pad_muted_now(c,ui.track,kit);set_pad_mute(c,ui.track,kit,on);c.notice(pad_text(on?"Muted":"Unmuted",kit));return; }
    // Shift: solo the pad (every other used pad muted); on the soloed pad, the kit back.
    ui.shift_used = true;
    bool alone = mute_pad_soloed(c.project,ui,kit);
    for (unsigned n = 0; n < sampler_pads; ++n)
        if (mute_pad_used(c.project,ui,n)) set_pad_mute(c, ui.track, n, alone ? false : n != kit);
    c.notice(alone ? std::string("Solo off") : pad_text("Solo", kit));
}

void unmute_all(Context& c) {
    // A frozen kit's mute decisions are baked into its stereo print. Keep the
    // state honest until the user accepts the existing unfreeze confirmation.
    for(unsigned t=0;t<track_count;++t)
        if(rhythmer_kit_track(c.project,c.project.tracks[t]) && c.project.tracks[t].any_pad_muted() && c.frozen_edit(t))return;
    for (unsigned t = 0; t < track_count; ++t) {
        auto& track = c.project.tracks[t];
        if (track.mix.mute || c.track_muted(t)) c.set_mute(t, false); // set, or put there by its Motion (issue 179)
        if (track.mix.solo) c.set_solo(t, false);
        if (track.any_pad_muted() || track.sampled()) { // a kit's: a mute lane may have muted a pad (issue 32)
            if (t == c.ui.track % track_count) // Seq Record keeps the unmutes on the selected kit's lanes
                for (unsigned pad = 0; pad < sampler_pads; ++pad) if (pad_muted_now(c, t, pad)) c.record_motion(motion_lane(motion_pad_mute, pad), 0);
            track.pad_mutes = {};
            Command all {Command::Type::PadMute, uint8_t(t), 0, 0xffff, 0};
            all.position = c.mute_grid(t); // issue 40, as one pad's
            c.send(all);
        }
    }
    for (unsigned sub = 0; sub < sub_count; ++sub) { // the mixer's submixes and buses
        if (c.project.subs[sub].mix.mute) c.set_channel_mute(strip_sub(sub), false);
        if (c.project.subs[sub].mix.solo) c.set_channel_solo(strip_sub(sub), false);
    }
    for (unsigned b = 0; b < bus_count; ++b) if (c.project.buses[b].mute) c.set_channel_mute(bus_chain(b), false);
    c.notice(ui::Icon::Speaker, "Unmute all");
}

} // namespace rhythmer

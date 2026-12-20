// SPDX-License-Identifier: MIT
// Copyright (C) 2026 Kerem Kilic (Ellic Studio)
#include "rhythmer/engine/note_fx.h"
#include "rhythmer/engine/effect_info.h"
#include "rhythmer/model/limits.h"
#include "rhythmer/model/sampler.h"
#include "rhythmer/model/step_order.h"
#include <algorithm>
#include <cmath>
#include <limits>
#include <numeric>

namespace rhythmer {
namespace {

using Kind = NoteEvent::Kind;

// The order at one frame: by kind, but a kit's slide among its ons, as the clip has them: one may choke or cut another.
int rank(const NoteEvent& e) { return int(e.pad >= 0 && e.kind == Kind::Slide ? Kind::On : e.kind); }
bool before(const NoteEvent& a, const NoteEvent& b) { return a.at != b.at ? a.at < b.at : rank(a) < rank(b); }
bool midi_key(int key) { return key >= 0 && key < 128; }
// A slide of a note that does not play, left out or ended before its off: the note starts there.
void start_again(NoteEvent& slide) { slide.kind = Kind::On; slide.from = slide.pad_from = -1; slide.glide = false; }

// ECHO: a repeat softer by DECAY and moved by PITCH from the one before. False: not played, and none after it.
bool repeated(NoteEvent& note, int decay, int pitch) {
    const int velocity = note.velocity * (100 - decay) / 100, key = note.key + pitch;
    if (velocity < 1 || !midi_key(key)) return false;
    note.velocity = uint8_t(velocity);
    note.key = int16_t(key);
    return true;
}

// ECHO: the place of a repeat, for a draw of its own after it (RANDOM): the same each pass, 0 by hand as its note's.
// The slot is in it, so that two ECHOs' repeats differ too.
uint32_t repeat_place(uint32_t place, unsigned number, unsigned slot) {
    return place ? std::max(step_hash(place ^ step_hash(number * note_fx_slots + slot + 0x51ed270bu)), 1u) : 0;
}

// STRUM's order: by key, a kit's by pad and then by pitch.
int strum_place(const NoteEvent& note) { return note.key * 256 + int8_t(note.pad >> 8) + 128; }

// STRUM: how far from a chord's first note another one still joins it (before it too: DELAY turned, a jump).
int32_t chord_frames(const NoteContext& context) { return int32_t(std::lround(context.frame_rate * 0.030)); }

int32_t in_block(int32_t at, unsigned frames) { return std::max(std::min(at, int32_t(frames) - 1), 0); }

} // namespace

bool NoteRunnerRoom::claim(PluginRunner* runner, const void* by) {
    Ran* place = nullptr;
    for (auto& r : ran) {
        if (r.runner == runner) {
            if (r.now) return false;
            if (r.by != by) runner->silence();
            place = &r;
            break;
        }
        if (!r.now && (!place || !r.runner)) place = &r;
    }
    if (!place) return false;
    *place = {runner, by, true};
    return true;
}

void NoteRunnerRoom::control(const Control& control) {
    for (unsigned n = control_count; n-- > 0;) {
        auto& c = controls[n];
        if (c.track != control.track || c.status != control.status || (c.status == 0xb0 && c.data1 != control.data1)) continue;
        if (c.at != control.at && control_count < controls.size()) break;
        c.data1 = control.data1; c.data2 = control.data2;
        return;
    }
    if (control_count == controls.size()) return;
    unsigned n = control_count++;
    for (; n > 0 && (controls[n - 1].track != control.track || controls[n - 1].at > control.at); --n) controls[n] = controls[n - 1];
    controls[n] = control;
}

void NoteRunnerRoom::shift(unsigned track, int32_t by) {
    for (unsigned n = 0; n < control_count; ++n)
        if (auto& c = controls[n]; c.track == track && c.at >= int32_t(frames)) c.at = std::max(c.at + by, int32_t(frames));
}

void NoteRunnerRoom::next_block() {
    unsigned kept = 0;
    for (unsigned n = 0; n < control_count; ++n) {
        if (controls[n].at < int32_t(frames)) continue;
        controls[kept] = controls[n];
        controls[kept++].at -= int32_t(frames);
    }
    control_count = kept;
}

bool NoteList::push(const NoteEvent& event) {
    if (count < room) { events[count++] = event; return true; }
    if (event.kind != Kind::Off) return false;
    for (unsigned n = count; n-- > 0;)
        if (events[n].kind != Kind::Off) { events[n] = event; return true; }
    return false;
}

void NoteList::sort() { // by insertion: it comes nearly in order, and std::stable_sort allocates
    for (unsigned n = 1; n < count; ++n) {
        if (!before(events[n], events[n - 1])) continue;
        const NoteEvent event = events[n];
        unsigned k = n;
        for (; k > 0 && before(event, events[k - 1]); --k) events[k] = events[k - 1];
        events[k] = event;
    }
}

NoteChain::Started* NoteChain::Table::find(uint32_t source) {
    for (unsigned n = 0; n < count; ++n) if (notes[n].source == source) return &notes[n];
    return nullptr;
}

NoteChain::Waits::Waits() { std::iota(order.begin(), order.end(), uint8_t(0)); }

void NoteChain::Waits::push(const Waiting& waiting) { // the caller has seen that it fits
    const uint8_t place = order[count];
    notes[place] = waiting;
    unsigned n = count++;
    for (; n > 0 && before(waiting.event, notes[order[n - 1]].event); --n) order[n] = order[n - 1];
    order[n] = place;
}

NoteChain::Waiting NoteChain::Waits::pop(unsigned n) {
    const uint8_t place = order[n];
    std::copy(order.begin() + n + 1, order.begin() + count, order.begin() + n);
    order[--count] = place;
    return notes[place];
}

void NoteChain::set(const NoteFxChain& chain) {
    for (unsigned n = 0; n < note_fx_slots; ++n) {
        const auto &a = fx.slots[n], &b = chain.slots[n];
        if (a.kind != b.kind || a.bypass != b.bypass) {
            restart();
            plugs[n].hit_count = 0; // their frames are counted only while it is called
        }
        if (b.kind == NoteFxKind::Plugin && a.params[0] != b.params[0]) restart(); // another plug-in
        if (b.bypass && !a.bypass && plugs[n].ran) { plugs[n].runner->silence(); plugs[n].ran = false; } // not called until it is on again
    }
    fx = chain;
    for (auto& slot : fx.slots) clamp_note_fx(slot);
}

void NoteChain::set_value(unsigned slot, unsigned param, int value) {
    if (slot >= note_fx_slots || param >= fx.slots[slot].params.size()) return;
    NoteFxChain next = fx;
    using Limits = std::numeric_limits<int16_t>;
    next.slots[slot].params[param] = int16_t(std::clamp<int>(value, Limits::min(), Limits::max()));
    set(next);
}

void NoteChain::run(NoteList& list, unsigned frames, const NoteContext& context) {
    if (drop) { // but a note whose on or off was in it has begun or ended
        for (const auto& event : held) if (event.kind == Kind::On || event.kind == Kind::Off) arrives(event);
        held.clear();
    }
    if (silent) for (unsigned n = 0; n < arrived.count; ++n) arrived.notes[n].key = silenced_key;
    for (const auto& event : list) if (event.kind != Kind::Off) held.push(event);
    for (NoteEvent off : list) {
        if (off.kind != Kind::Off) continue;
        // A note that starts and ends on one frame (a tap inside a block): its off a frame later, as offs go first.
        // Its on may be one kept from before.
        for (const auto& on : held)
            if (on.kind == Kind::On && on.id == off.id) { off.at = std::max(off.at, on.at + 1); break; }
        if (held.push(off)) continue;
        if (Started* note = arrived.find(off.id)) note->ended = true; // nothing but offs there: it ends now
    }
    held.sort();
    list.clear();
    if (silent) {
        while (pad_count) {
            NoteEvent off;
            off.kind = Kind::Off;
            off.id = pads[0].id;
            finish_pad(off, list);
        }
        for (unsigned key = 0; key < 128; ++key) end_key(key, true, true, 0, list);
        for (auto& table : tables) table.count = 0;
        for (auto& plug : plugs) {
            for (unsigned key = 0; key < 128; ++key) if (plug.down[key].id) plug.release.set(key);
            plug.lift();
            plug.made.fill(0);
            plug.loud.reset();
            plug.place = plug.drawn = 0;
            plug.now = plug.after();
            plug.cut = never;
            if (drop) plug.hit_count = 0;
        }
        chords = {};
        waits.count = owed = 0;
        silent = drop = false;
    }
    auto* room = context.runners;
    unsigned lists = 0; // used of the room's two, in turn
    auto next_stage = [&](unsigned slot) -> NoteList& {
        stage_end = next_plugin(slot, context);
        if (stage_end == note_fx_slots) return list;
        NoteList& next = room->lists[lists++ % 2];
        next.clear();
        return next;
    };
    NoteList* out = &next_stage(0);
    for (unsigned n = arrived.count; n-- > 0;) {
        if (!arrived.notes[n].ended) continue;
        NoteEvent off;
        off.kind = Kind::Off;
        off.id = arrived.notes[n].source;
        if (arrives(off)) enter(off, 0, *out, context);
    }
    NoteEvent *rest = held.begin(), *const last = held.end();
    while (rest != last && rest->at < int32_t(frames)) ++rest;
    play(held.begin(), rest, -1, frames, *out, context);
    while (stage_end < note_fx_slots) {
        const unsigned slot = stage_end;
        NoteList& in = *out;
        auto& plug = plugs[slot];
        const bool gave = plug.gives;
        run_plugin(slot, in, frames, context);
        out = &next_stage(slot + 1);
        // It gives notes from now on: those it let through end.
        auto& table = tables[slot];
        for (unsigned n = table.count; !gave && plug.gives && n-- > 0;) {
            if (table.notes[n].past) continue;
            NoteEvent off;
            off.kind = Kind::Off;
            off.id = table.notes[n].id;
            table.remove(&table.notes[n]);
            enter(off, slot + 1, *out, context);
        }
        play(in.begin(), in.end(), int(slot), frames, *out, context);
        plug.now = plug.after();
        if (plug.cut != never) plug.cut -= int32_t(frames);
        const int32_t late = plug.hit_count ? int32_t(plug.runner->latency()) : 0;
        for (unsigned n = plug.hit_count; n-- > 0;) if ((plug.hits[n].at -= int32_t(frames)) + late < 0) plug.drop_hit(n);
    }
    stage_end = note_fx_slots;
    for (unsigned n = 0; n < waits.count; ++n) waits[n].event.at -= int32_t(frames);
    for (auto& chord : chords) {
        if (!chord.open) continue;
        chord.first -= int32_t(frames);
        chord.open = -chord.first <= chord_frames(context);
    }
    held.clear();
    for (NoteEvent* event = rest; event != last; ++event) { // down to the front of the same list
        NoteEvent later = *event;
        later.at -= int32_t(frames);
        held.push(later);
    }
}

void NoteChain::play(NoteEvent* event, const NoteEvent* end, int from, unsigned frames, NoteList& out, const NoteContext& context) {
    const NoteEvent* const first = event;
    const unsigned slot = unsigned(from + 1);
    // What comes in and what waits, by frame. At one frame and kind what waits goes first: a key is the new note's.
    for (;;) {
        const NoteEvent* in = event != end ? event : nullptr;
        unsigned wait = 0; // the first for a slot of this part: what waits for a later one is for after its plug-in
        while (wait < waits.count && waits[wait].slot > stage_end) ++wait;
        const NoteEvent* late = wait < waits.count && waits[wait].event.at < int32_t(frames) ? &waits[wait].event : nullptr;
        const NoteEvent* next = late && (!in || !before(*in, *late)) ? late : in;
        NoteEvent made;
        if (from >= 0 && next_made(unsigned(from), made, context) && (!next || before(made, *next))) next = &made;
        if (gathered_count && (!next || rank(*next) != int(Kind::On) || next->at != gathered[0].event.at)) {
            for (unsigned k = slot; k < stage_end; ++k) strum_chord(k, out, context); // may gather for a later one
            gathered_count = 0;
            continue;
        }
        if (!next) break;
        if (next == &made) {
            take_made(unsigned(from), made, context);
            enter(made, slot, out, context);
        } else if (next == late) {
            const Waiting waiting = next_waiting(wait);
            enter(waiting.event, waiting.slot, out, context);
        } else {
            if (from < 0 ? arrives(*event) : goes_past(unsigned(from), *event, context.runners->fed[size_t(event - first)])) enter(*event, slot, out, context);
            ++event;
        }
    }
}

// --- A plug-in in a slot ---

NoteRunnerRoom::After NoteChain::Plug::after() const {
    return {uint8_t((hands ? Hand : 0) | (pads ? Pad : 0) | (privates || last_private ? Private : 0) | (quiets ? Quiet : 0)), place};
}

void NoteChain::set_runner(unsigned slot, PluginRunner* runner) {
    if (slot >= note_fx_slots || plugs[slot].runner == runner) return;
    auto& plug = plugs[slot];
    if (plug.ran) plug.runner->silence(); // it may go on elsewhere
    const auto made = plug.made;
    const auto loud = plug.loud, by_hand = plug.by_hand;
    const bool gives = plug.gives;
    plug = {};
    plug.runner = runner;
    plug.made = made; plug.loud = loud; plug.by_hand = by_hand; plug.gives = gives;
    plug.cut = 0;
}

void NoteChain::end_made(int32_t at) { for (auto& plug : plugs) plug.cut = std::min(plug.cut, std::max(at, 0)); }

bool NoteChain::runs_plugins() const {
    for (unsigned n = 0; n < note_fx_slots; ++n) if (fx.slots[n].kind == NoteFxKind::Plugin && !fx.slots[n].bypass && plugs[n].runner) return true;
    return false;
}

unsigned NoteChain::latency() const {
    unsigned frames = 0;
    for (unsigned n = 0; n < note_fx_slots; ++n) if (fx.slots[n].kind == NoteFxKind::Plugin && !fx.slots[n].bypass && plugs[n].runner) frames += plugs[n].runner->latency();
    return frames;
}

unsigned NoteChain::next_plugin(unsigned slot, const NoteContext& context) const {
    if (!context.runners) return note_fx_slots;
    while (slot < note_fx_slots && (fx.slots[slot].kind != NoteFxKind::Plugin || fx.slots[slot].bypass)) ++slot;
    return slot;
}

void NoteChain::run_plugin(unsigned slot, const NoteList& list, unsigned frames, const NoteContext& context) {
    auto& plug = plugs[slot];
    auto& room = *context.runners;
    room.in_count = room.out_count = room.in_read = room.out_read = room.flags = 0;
    room.fed.set(); // not run: what goes by it is the plug-in's all the same, and ends when it gives notes
    room.frozen_at = context.frozen < int32_t(frames) ? std::max(context.frozen, 0) : never;
    room.end_at = never;
    int count = -1;
    if (plug.runner && room.claim(plug.runner, &plug)) {
        feed(slot, list, frames, context);
        plug.ran = true;
        count = plug.runner->render_notes(room.in.data(), room.in_count, room.out.data(), NoteRunnerRoom::most, frames);
    } else { // another place has it now, and claim() has silenced what this one left in it
        plug.lift();
        plug.hit_count = 0;
        plug.release.reset();
        plug.ran = false;
    }
    if (plug.gives && count < 0) plug.cut = 0; // what it plays ends, the notes go by it from here on
    plug.gives = count >= 0;
    room.out_count = std::min(unsigned(std::max(count, 0)), NoteRunnerRoom::most);
    int32_t last = 0;
    for (unsigned n = 0; n < room.out_count; ++n) room.out[n].at = uint16_t(last = std::max(last, in_block(room.out[n].at, frames)));
}

// The plug-in's keys hold one note each, as a keyboard's do: another on it ends the one before. Room is kept for the
// off of every key that is down.
void NoteChain::feed(unsigned slot, const NoteList& list, unsigned frames, const NoteContext& context) {
    auto& plug = plugs[slot];
    auto& room = *context.runners;
    int32_t last = 0; // a full list has offs in places of earlier events (NoteList::push()): the frames still go forward
    auto add = [&](int32_t at, uint8_t status, unsigned a, unsigned b) { room.in[room.in_count++] = {uint16_t(last = std::max(last, in_block(at, frames))), status, uint8_t(a), uint8_t(b)}; };
    auto up = [&](unsigned key, int32_t at) {
        auto& down = plug.down[key];
        plug.hands -= down.flags & Plug::Hand ? 1 : 0; plug.pads -= down.flags & Plug::Pad ? 1 : 0; plug.privates -= down.flags & Plug::Private ? 1 : 0;
        plug.quiets -= down.flags & Plug::Quiet ? 1 : 0;
        --plug.held;
        down = {};
        add(at, 0x80, key, 0);
    };
    auto start = [&](const NoteEvent& event) {
        const unsigned key = unsigned(event.key);
        if (!midi_key(event.key) || room.in_count + plug.held + 2 > NoteRunnerRoom::in_room) return;
        if (plug.down[key].id) up(key, event.at);
        const uint8_t flags = uint8_t((event.hand ? Plug::Hand : 0) | (event.place ? 0 : Plug::Pad) | (event.midi ? 0 : Plug::Private));
        plug.down[key] = {event.id, flags, pad_voice(event.pad)};
        room.flags |= flags;
        plug.hands += event.hand; plug.pads += !event.place; plug.privates += !event.midi;
        ++plug.held;
        plug.last_private = !event.midi;
        if (event.place) plug.place = event.place;
        const float gain = event.accent < 0 ? 1.0f : event.accent; // the accent is in its velocity
        add(event.at, 0x90, key, unsigned(std::clamp<long>(std::lround(float(event.velocity) * gain), 1, 127)));
        if (context.kit && plug.hit_count < plug.hits.size()) plug.hits[plug.hit_count++] = {last, event.key, event.pad, event.step};
    };
    for (unsigned key = 0; key < 128; ++key) if (plug.release[key]) add(0, 0x80, key, 0);
    plug.release.reset();
    const auto now = plug.after();
    for (unsigned n = 0; n < room.in_count; ++n) room.after[n] = now;
    // What is held now. That only the last one in was private, or pressed and not sent, ends with the next (Plug::now).
    room.flags = uint8_t((now.flags & (Plug::Hand | Plug::Pad)) | (plug.privates ? Plug::Private : 0));
    unsigned control = 0, index = 0;
    auto controls = [&](int32_t until) {
        for (; control < room.control_count; ++control) {
            const auto& c = room.controls[control];
            if (c.track != context.track) continue;
            if (c.at > until) break;
            if (room.in_count + plug.held + 1 > NoteRunnerRoom::in_room) continue;
            room.after[room.in_count] = plug.after();
            add(c.at, c.status, c.data1, c.data2);
        }
    };
    for (const auto& event : list) {
        controls(event.at); // before the notes of their frame
        const unsigned first = room.in_count;
        unsigned key = 128;
        if (event.kind != Kind::On) for (key = 0; key < 128 && plug.down[key].id != event.id; ++key) {}
        const bool has = key < 128;
        bool fed = has;
        switch (event.kind) {
        case Kind::Off: if (has) up(key, event.at); break;
        case Kind::Pressure: {
            if (!has || room.in_count + plug.held + 1 > NoteRunnerRoom::in_room) break;
            auto& flags = plug.down[key].flags;
            plug.quiets += !event.midi; plug.quiets -= flags & Plug::Quiet ? 1 : 0;
            flags = uint8_t((flags & ~Plug::Quiet) | (event.midi ? 0 : Plug::Quiet));
            room.flags |= flags & Plug::Quiet;
            add(event.at, 0xa0, key, event.velocity);
            break;
        }
        case Kind::On: case Kind::Slide:
            // Frozen: a plug-in does not say which note came of which. So the clip alone goes in when it goes out by MIDI,
            // and the pads go by; else the pads alone.
            if (!has) fed = (event.kind == Kind::On || !tables[slot].find(event.id)) && (event.at < context.frozen || (event.place != 0) == context.clip_out);
            if (!fed || (has && event.key == int(key) && pad_voice(event.pad) == plug.down[key].voice)) break; // a tie goes on
            start(event); // over the one it slides from, which a mono synth plays legato; another pitch of a pad: its key again
            if (has && event.key != int(key) && plug.down[key].id == event.id) up(key, event.at);
            break;
        }
        room.fed[index++] = fed;
        const auto after = plug.after();
        for (unsigned n = first; n < room.in_count; ++n) room.after[n] = after;
    }
    controls(int32_t(frames) - 1);
}

// Whether an event goes on by itself: the plug-in lets it through, or has not had it.
bool NoteChain::goes_past(unsigned slot, NoteEvent& event, bool fed) {
    auto& table = tables[slot];
    Started* note = event.kind == Kind::On ? nullptr : table.find(event.id);
    if (!note) {
        if ((event.kind != Kind::On && event.kind != Kind::Slide) || (fed && plugs[slot].gives) || table.count == Table::room) return false;
        if (event.kind == Kind::Slide) start_again(event);
        Started started {event.id, event.id, event.key};
        started.past = !fed;
        table.notes[table.count++] = started;
        return true;
    }
    if (event.kind == Kind::Slide) note->key = event.key;
    if (event.kind == Kind::Off) table.remove(note);
    return true;
}

// The next of what the plug-in plays: what it sent, with what was held into it by then, and the ends it owes: a cut, a
// note on a key that has one, and on a frozen track all that sounds once no pad is held, as the print plays there.
bool NoteChain::next_made(unsigned slot, NoteEvent& event, const NoteContext& context) {
    auto& plug = plugs[slot];
    auto& room = *context.runners;
    auto ends = [&](unsigned key, int32_t at) {
        event = {};
        event.kind = Kind::Off; event.id = plug.made[key]; event.key = int16_t(key); event.at = at;
        return true;
    };
    for (;;) {
        if (room.end_at != never) {
            for (unsigned key = 0; key < 128; ++key) if (plug.made[key] && (room.end_all || plug.loud[key])) return ends(key, room.end_at);
            room.end_at = never;
        }
        const int32_t in_at = room.in_read < room.in_count ? room.in[room.in_read].at : never;
        const int32_t out_at = room.out_read < room.out_count ? room.out[room.out_read].at : never;
        const int32_t cut = plug.cut < int32_t(room.frames) ? plug.cut : never;
        const int32_t at = std::min({in_at, cut, room.frozen_at});
        if (at != never && at <= out_at) {
            if (room.end_all = cut == at; room.end_all) plug.cut = never;
            const bool starts = room.frozen_at == at, pad = plug.now.flags & Plug::Pad;
            if (starts) room.frozen_at = never;
            for (; room.in_read < room.in_count && room.in[room.in_read].at == at; ++room.in_read) {
                if (room.after[room.in_read].place != plug.now.place) plug.drawn = 0;
                plug.now = room.after[room.in_read];
            }
            // The last pad up, not any frame without one: it may have played already what a pad further on is for.
            if (room.end_all || (at >= context.frozen && (starts || pad) && !(plug.now.flags & Plug::Pad))) room.end_at = at;
            continue;
        }
        if (out_at == never) return false;
        const RunnerNote& note = room.out[room.out_read];
        const unsigned status = note.status & 0xf0, key = note.data1;
        const bool on = status == 0x90 && note.data2, off = status == 0x80 || (status == 0x90 && !note.data2);
        const uint8_t flags = plug.now.flags | room.flags;
        const bool sound = (flags & Plug::Pad) || out_at < context.frozen;
        const bool no_pad = context.kit && key < sampler_first_note; // below A01
        if (key > 127 || (on && no_pad) || !(on ? sound || context.clip_out : (off || status == 0xa0) && plug.made[key])) { ++room.out_read; continue; }
        if (off || (on && plug.made[key])) return ends(key, out_at);
        event = {};
        event.at = out_at; event.key = int16_t(key); event.velocity = uint8_t(std::min<unsigned>(note.data2, 127));
        event.midi = !(flags & (on ? Plug::Private : Plug::Private | Plug::Quiet)); // what came in by MIDI must not go round
        if (!on) { event.kind = Kind::Pressure; event.id = plug.made[key]; event.hand = plug.by_hand[key]; return true; } // timed as its note
        event.hand = flags & Plug::Hand;
        event.sound = sound;
        return true;
    }
}

// Its id, and as a clip's note its place: the same each time from the top. On a kit its pad note: of the hit it sends on,
// which went in on that key and frame, else its key's pad as it is set.
void NoteChain::take_made(unsigned slot, NoteEvent& event, const NoteContext& context) {
    auto& room = *context.runners;
    auto& plug = plugs[slot];
    const unsigned key = unsigned(event.key);
    if (event.kind == Kind::Off) { plug.made[key] = 0; plug.loud.reset(key); return; } // sent: its key has none now, and it is passed over
    ++room.out_read;
    if (event.kind != Kind::On) return;
    event.id = plug.made[key] = next_id();
    plug.loud[key] = event.sound; plug.by_hand[key] = event.hand;
    if (!((plug.now.flags | room.flags) & Plug::Pad)) event.place = std::max(step_hash(plug.now.place ^ step_hash(++plug.drawn << 10 | key << 2 | slot)), 1u);
    if (!context.kit) return;
    event.pad = event.key;
    const int32_t late = plug.hit_count ? int32_t(plug.runner->latency()) : 0;
    for (unsigned n = 0; n < plug.hit_count; ++n) {
        const auto hit = plug.hits[n];
        if (hit.key != event.key || hit.at + late != event.at) continue;
        event.pad = hit.pad; event.step = hit.step;
        plug.drop_hit(n);
        break;
    }
}

void NoteChain::shift(int32_t by) {
    for (auto& event : held) if (!event.hand) event.at += by; // run() sorts it
    for (unsigned n = 0; n < waits.count; ++n) {
        const uint8_t place = waits.order[n];
        auto& event = waits.notes[place].event;
        if (!event.hand) event.at += by;
        unsigned k = n;
        for (; k > 0 && before(event, waits[k - 1].event); --k) waits.order[k] = waits.order[k - 1];
        waits.order[k] = place;
    }
    for (auto& chord : chords) chord.first += by;
}

void NoteChain::leave(NoteList& list, const NoteContext& context) {
    const NoteFxChain kept = fx;
    fx = {};
    restart();
    run(list, 1u << 30, context);
    fx = kept;
}

bool NoteChain::arrives(const NoteEvent& event) {
    Started* note = arrived.find(event.id);
    if (event.kind == Kind::On) {
        if (!note && arrived.count < Table::room) note = &arrived.notes[arrived.count++];
        for (unsigned n = 0; !note && n < arrived.count; ++n) if (arrived.notes[n].key == silenced_key) note = &arrived.notes[n];
        if (note) *note = {event.id, event.id, std::max<int16_t>(event.key, 0)}; // never silenced_key
    } else if (note && event.kind == Kind::Off) {
        arrived.remove(note);
    } else if (note && event.kind == Kind::Slide) {
        note->key = std::max<int16_t>(event.key, 0);
    }
    return note != nullptr;
}

void NoteChain::enter(NoteEvent event, unsigned slot, NoteList& out, const NoteContext& context) {
    for (; slot < stage_end; ++slot) if (!pass(slot, event, context)) return;
    if (stage_end < note_fx_slots) { out.push(event); return; }
    if (event.kind == Kind::On && event.place && event.at >= clip_silent) event.sound = false;
    finish(event, out, context);
}

bool NoteChain::pass(unsigned slot, NoteEvent& event, const NoteContext& context) {
    const auto& effect = fx.slots[slot];
    if (effect.bypass) return true;
    if (effect.kind == NoteFxKind::Strum) return strum(slot, event);
    if (effect.kind == NoteFxKind::Echo) { echo(slot, event, context); return true; }
    if (effect.kind == NoteFxKind::Plugin) return goes_past(slot, event, true); // not run now (NoteContext::runners)
    if (effect.kind != NoteFxKind::Scale && effect.kind != NoteFxKind::Random) return true;
    auto& table = tables[slot];
    Started* note = event.kind == Kind::On ? nullptr : table.find(event.id);
    if (!note && event.kind == Kind::Slide) start_again(event);
    if (event.kind == Kind::On) {
        const uint32_t source = event.id;
        if (table.count == Table::room || !change(slot, event, context)) return false; // its off is not known here then
        table.notes[table.count++] = {source, event.id, event.key};
        return true;
    }
    if (!note) return false;
    event.id = note->id;
    if (event.kind == Kind::Slide) {
        event.from = note->key;
        if (change(slot, event, context)) { note->key = event.key; return true; }
        event.kind = Kind::Off; // the note it goes to is left out: the one before it ends here, the next starts again
        event.from = -1;
    }
    event.key = note->key;
    if (event.kind == Kind::Off) table.remove(note);
    return true;
}

bool NoteChain::strum(unsigned slot, NoteEvent& event) {
    auto& table = tables[slot];
    Started* note = event.kind == Kind::On ? nullptr : table.find(event.id);
    for (unsigned n = 0; event.kind == Kind::Slide && n < gathered_count; ++n) { // a kit's, of one of the chord: it starts there
        auto& on = gathered[n];
        if (on.slot != slot || on.event.id != event.id) continue;
        on.event.key = event.key; on.event.pad = event.pad;
        return false;
    }
    if (!note && event.kind == Kind::Slide) start_again(event);
    if (event.kind == Kind::On) {
        if (gathered_count < gathered.size()) gathered[gathered_count++] = {event, uint8_t(slot)};
        return false;
    }
    if (!note) return false;
    event.id = note->id;
    Waiting* on = nullptr; // its on, when that still waits
    for (unsigned n = 0; note->delay && !on && n < waits.count; ++n)
        if (waits[n].event.id == note->id && waits[n].event.kind == Kind::On && waits[n].slot == slot + 1) on = &waits[n];
    if (event.kind == Kind::Off) {
        const int32_t delay = note->delay;
        table.remove(note);
        if (!delay) return true;
        event.at += delay;
        if (on) event.at = std::max(event.at, on->event.at + 1); // an effect before this one may end it where it starts
        --owed;
        Waiting off;
        off.event = event;
        off.slot = uint8_t(slot + 1);
        waits.push(off);
        return false;
    }
    if (on && event.kind == Kind::Slide) { on->event.key = event.key; on->event.pad = event.pad; } // it starts on the new key
    return !on;
}

void NoteChain::strum_chord(unsigned slot, NoteList& out, const NoteContext& context) {
    const auto& params = fx.slots[slot].params;
    std::array<uint8_t, 256> order; // of the notes in `gathered`
    static_assert(std::tuple_size_v<decltype(gathered)> == std::tuple_size_v<decltype(order)>);
    auto& chord = chords[slot];
    unsigned count = 0;
    for (unsigned n = 0; n < gathered_count; ++n) {
        if (gathered[n].slot != slot) continue;
        const NoteEvent& note = gathered[n].event;
        if (!count && (!chord.open || std::abs(note.at - chord.first) > chord_frames(context))) {
            const bool down = params[1] == 1 || (params[1] == 2 && chord.next_down);
            chord = {true, down, !down, note.at, 0};
        }
        unsigned k = count++;
        for (; k > 0; --k) { // stable: one key twice stays as it came
            const int other = strum_place(gathered[order[k - 1]].event), place = strum_place(note);
            if (chord.down ? other >= place : other <= place) break;
            order[k] = order[k - 1];
        }
        order[k] = uint8_t(n);
    }
    if (!count) return;
    const int32_t apart = int32_t(std::lround(params[0] * context.frame_rate / 1000));
    const unsigned last = chord.count + count - 1; // the chord's last note so far
    for (unsigned k = 0; k < count; ++k) {
        NoteEvent note = gathered[order[k]].event;
        const unsigned place = chord.count + k;
        const int32_t at = std::max(note.at, chord.first + int32_t(place) * apart), delay = at - note.at;
        auto& table = tables[slot];
        if (table.count == Table::room || (delay && !fits())) continue; // left out, and its off is not known here then
        if (last) note.velocity = uint8_t(std::clamp(int(std::lround(note.velocity * (1 + params[2] / 100.0 * place / last))), 1, 127));
        // A late one is a note of its own: it may start again (a slide) while its off from before still waits.
        const uint32_t source = note.id;
        if (delay) note.id = next_id();
        Started started {source, note.id, note.key};
        started.delay = delay;
        table.notes[table.count++] = started;
        if (!delay) { enter(note, slot + 1, out, context); continue; }
        note.at = at;
        ++owed;
        Waiting on;
        on.event = note;
        on.slot = uint8_t(slot + 1);
        waits.push(on);
    }
    chord.count += count;
}

// The event itself passes. An on or slide leaves its first repeat waiting; the end of it, an off or the next slide,
// makes that shorter when it comes before it.
void NoteChain::echo(unsigned slot, const NoteEvent& event, const NoteContext& context) {
    if (event.kind == Kind::Pressure) return;
    for (unsigned n = 0; event.kind != Kind::On && n < waits.count; ++n) {
        Waiting& first = waits[n];
        if (first.source != event.id || first.slot != slot + 1) continue;
        first.length = std::clamp(event.at - (first.event.at - first.step), 1, first.length);
        first.source = 0;
        break;
    }
    if (event.kind == Kind::Off || !fits()) return;
    const auto& params = fx.slots[slot].params;
    const int pitch = context.kit ? 0 : params[3]; // another key is another pad
    Waiting repeat;
    repeat.event = event;
    start_again(repeat.event);
    if (!repeated(repeat.event, params[2], pitch)) return;
    const double time = delay_sync_quarters(params[0]) * ticks_per_quarter * context.tick_frames;
    repeat.step = int32_t(std::lround(std::clamp(time, 1.0, 1e8)));
    repeat.length = std::max(int32_t(int64_t(repeat.step) * params[4] / 100), 1);
    repeat.event.at += repeat.step;
    repeat.event.id = next_id();
    repeat.event.place = repeat_place(event.place, 1, slot + 1);
    repeat.slot = uint8_t(slot + 1);
    repeat.left = uint8_t(params[1] - 1);
    repeat.decay = uint8_t(params[2]);
    repeat.pitch = int8_t(pitch);
    repeat.source = event.id;
    repeat.place = event.place;
    ++owed;
    waits.push(repeat);
}

// A repeat that starts puts its off and the next repeat in its own two places, so they always fit.
NoteChain::Waiting NoteChain::next_waiting(unsigned n) {
    const Waiting waiting = waits.pop(n);
    if (waiting.more) ++owed;
    if (!waiting.step) return waiting;
    Waiting next = waiting, off;
    next.event.at += next.step;
    next.event.id = next_id();
    next.event.place = repeat_place(next.place, ++next.number, next.slot);
    next.source = 0;
    off.more = next.left && repeated(next.event, next.decay, next.pitch);
    off.event = waiting.event;
    off.event.kind = Kind::Off;
    off.event.at += waiting.length;
    off.slot = waiting.slot;
    --owed;
    waits.push(off);
    if (off.more) { --next.left; waits.push(next); }
    return waiting;
}

bool NoteChain::change(unsigned slot, NoteEvent& event, const NoteContext& context) {
    const auto& params = fx.slots[slot].params;
    int key = event.key;
    if (fx.slots[slot].kind == NoteFxKind::Scale) {
        if (!note_fx_does(NoteFxKind::Scale, context.drums || context.kit)) return true;
        key = scale_key(fx.slots[slot], key, context.root, context.scale);
    } else {
        // A clip's note draws from where it is, so a song plays the same each time from the top; one by hand from a count.
        const uint32_t from = event.place ? event.place : step_hash(++draws ^ direction_seed(context.track, 0));
        const uint32_t seed = step_hash(from ^ step_hash(slot + 0x632be5abu));
        auto draw = [&](uint32_t n) { return step_hash(seed + n * 0x9e3779b9u); };
        if (event.kind == Kind::On) { // a slide changes its velocity only
            if (int(draw(1) % 100) >= params[1]) return false;
            if (!context.kit && int(draw(2) % 100) < params[2]) {
                const int octaves = 1 + int(draw(3) % uint32_t(std::max<int>(params[3], 1)));
                key += draw(4) & 1 ? 12 * octaves : -12 * octaves;
            }
        }
        // Up or down by as much as VELOCITY percent of the whole range.
        const double way = double(draw(5)) / double(std::numeric_limits<uint32_t>::max()) * 2 - 1;
        if (params[0]) event.velocity = uint8_t(std::clamp(event.velocity + int(std::lround(way * 127 * params[0] / 100)), 1, 127));
    }
    if (!midi_key(key)) return false;
    event.key = int16_t(key);
    return true;
}

// The list keeps room for the off of each note that sounds, so an off always fits: what starts a note is left out first.
void NoteChain::finish(const NoteEvent& event, NoteList& out, const NoteContext& context) {
    if (context.kit) { finish_pad(event, out); return; }
    if (event.kind == Kind::On) {
        if (!midi_key(event.key) || !(event.sound || event.midi)) return;
        const unsigned key = unsigned(event.key);
        if (out.size() + sounding + 2 + splits(key, event.sound, event.midi) > NoteList::room) return;
        end_key(key, event.sound, event.midi, event.at, out);
        if (event.sound) keys[0][key] = {true, event};
        if (event.midi) keys[1][key] = {true, event};
        ++sounding;
        out.push(event);
        return;
    }
    auto plays = [&](unsigned half, unsigned key) { return keys[half][key].on && keys[half][key].note.id == event.id; };
    unsigned key = 0;
    while (key < 128 && !plays(0, key) && !plays(1, key)) ++key;
    if (key == 128) { // it does not sound: another note took its key, or it was left out
        if (event.kind != Kind::Slide) return;
        NoteEvent again = event;
        start_again(again);
        return finish(again, out, context);
    }
    const bool sound = plays(0, key), midi = plays(1, key); // what it still has: another note may have taken one
    if (event.kind == Kind::Off || (event.kind == Kind::Slide && !midi_key(event.key))) { end_key(key, sound, midi, event.at, out); return; }
    NoteEvent played = event;
    played.sound = sound; played.midi = midi;
    if (event.kind == Kind::Pressure) {
        if (out.size() + sounding + 1 > NoteList::room) return;
        played.key = int16_t(key);
        played.sound &= event.sound; played.midi &= event.midi;
        if (played.sound || played.midi) out.push(played);
        return;
    }
    NoteEvent note = keys[sound ? 0 : 1][key].note;
    played.from = int16_t(key); // where it sounds, also after RANDOM moved it
    played.hand = note.hand;
    NoteEvent again = event; // what another note took starts again, as a whole note would
    start_again(again);
    again.sound = note.sound && !sound; again.midi = note.midi && !midi; again.hand = note.hand;
    const bool lost = again.sound || again.midi;
    const unsigned to = unsigned(event.key);
    const bool ends_sound = again.sound || (sound && to != key), ends_midi = again.midi || (midi && to != key);
    if (out.size() + sounding + 1 + lost + splits(to, ends_sound, ends_midi) > NoteList::room) return;
    end_key(to, ends_sound, ends_midi, event.at, out);
    note.key = event.key;
    if (sound) keys[0][key].on = false;
    if (midi) keys[1][key].on = false;
    if (note.sound) keys[0][to] = {true, note};
    if (note.midi) keys[1][to] = {true, note};
    out.push(played);
    if (lost) out.push(again);
}

// A hit sounds over the one before it on its pad and pitch, whose own end is none any more: the sampler lets go of all of
// them at once, so that is at the newest one's end. By MIDI it is one note a key, as in finish().
void NoteChain::finish_pad(const NoteEvent& event, NoteList& out) {
    auto hold_key = [&](const NoteEvent& note) {
        end_key(unsigned(note.key), false, true, event.at, out);
        keys[1][size_t(note.key)] = {true, note};
        ++sounding;
    };
    // What an on or a slide needs at most: it and two ends, or it, the on of what it lost and that one's end.
    const bool room_left = out.size() + sounding + 3 <= NoteList::room;
    if (event.kind == Kind::On) {
        if (!midi_key(event.key) || !(event.sound || event.midi) || !room_left) return;
        if (event.sound && !hold_pad(event)) return;
        if (event.midi) hold_key(event);
        out.push(event);
        return;
    }
    PadSounding* const last = pads.data() + pad_count;
    PadSounding* pad = std::find_if(pads.data(), last, [&](const PadSounding& p) { return p.id == event.id; });
    unsigned key = 0;
    while (key < 128 && !(keys[1][key].on && keys[1][key].note.id == event.id)) ++key;
    const bool sound = pad != last, midi = key < 128; // what it still has
    if (!sound && !midi) {
        if (event.kind != Kind::Slide) return;
        NoteEvent again = event;
        start_again(again);
        return finish_pad(again, out);
    }
    NoteEvent note = sound ? pad->note : keys[1][key].note;
    const bool ends = event.kind == Kind::Off || (event.kind == Kind::Slide && !midi_key(event.key));
    NoteEvent played = ends ? note : event;
    played.sound = sound; played.midi = midi;
    if (event.kind == Kind::Pressure) {
        if (out.size() + sounding + 1 > NoteList::room) return;
        played.key = note.key; played.pad = note.pad;
        played.sound &= event.sound; played.midi &= event.midi;
        if (played.sound || played.midi) out.push(played);
        return;
    }
    if (!ends && !room_left) return;
    if (sound) drop_pad(pad);
    if (midi) { keys[1][key].on = false; --sounding; }
    if (ends) {
        played.kind = Kind::Off;
        played.at = event.at; played.tail = event.tail;
        out.push(played);
        return;
    }
    played.from = note.key; played.pad_from = note.pad;
    played.hand = note.hand;
    NoteEvent again = event; // what another hit took starts again
    start_again(again);
    again.hand = note.hand;
    note.key = event.key; note.pad = event.pad;
    again.sound = note.sound && hold_pad(note) && !sound;
    again.midi = note.midi && !midi;
    if (note.midi) hold_key(note);
    out.push(played);
    if (again.sound || again.midi) out.push(again);
}

bool NoteChain::hold_pad(const NoteEvent& note) {
    const int voice = pad_voice(note.pad);
    PadSounding* const last = pads.data() + pad_count;
    PadSounding* pad = std::find_if(pads.data(), last, [&](const PadSounding& p) { return p.voice == voice; });
    if (pad == last) {
        if (pad_count == pads.size()) return false;
        ++pad_count;
        ++sounding;
    }
    *pad = {voice, note.id, note};
    return true;
}

bool NoteChain::splits(unsigned key, bool sound, bool midi) const {
    return sound != midi && keys[0][key].on && keys[1][key].on && keys[0][key].note.id == keys[1][key].note.id;
}

void NoteChain::end_key(unsigned key, bool sound, bool midi, int32_t at, NoteList& out) {
    const bool one = keys[0][key].on && keys[1][key].on && keys[0][key].note.id == keys[1][key].note.id;
    const bool ends[] {sound, midi};
    for (unsigned half : {0u, 1u}) {
        if (!ends[half] || !keys[half][key].on) continue;
        NoteEvent off = keys[half][key].note;
        off.kind = Kind::Off;
        off.at = at;
        off.sound = half == 0 || (one && sound); off.midi = half == 1 || (one && midi);
        keys[half][key].on = false;
        if (one && sound && midi) keys[1][key].on = false; // one off for both
        if (!one || (sound && midi)) --sounding;
        out.push(off);
    }
}

} // namespace rhythmer

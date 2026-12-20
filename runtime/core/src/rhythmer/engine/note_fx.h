// SPDX-License-Identifier: MIT
// Copyright (C) 2026 Kerem Kilic (Ellic Studio)
#pragma once
#include "rhythmer/model/limits.h"
#include "rhythmer/model/note_fx.h"
#include "rhythmer/plugin/plugin_runner.h"
#include <algorithm>
#include <array>
#include <bitset>
#include <cstdint>

// A track's MIDI FX as they play: a list of the notes of one window, changed in place by the chain (model/note_fx.h).
// It knows nothing of EngineHost. Audio thread only; no allocation.
namespace rhythmer {

// A sequenced note's own sound (step SOUND and PLAY): the sample slot it plays in place of its pad's (-1 the pad's),
// the way it plays (StepPlay: Forward or Reverse, Random already turned into one of them) and the slice a SLICE RND
// takes (a draw, modulo the chop's slices).
struct StepSound { int32_t sample = -1; uint8_t play = 0; uint16_t pick = 0; bool own() const { return sample < 0 && !play; } };

// The pad and semitones of a kit's pad note (NoteEvent::pad): what a release of the sampler's matches.
constexpr int pad_voice(int pad) { return pad & 0xffff; }

// A slide carries the same sound, midi, hand, accent and step as its on: a note may start again from it.
struct NoteEvent {
    enum class Kind : uint8_t { Off, On, Slide, Pressure }; // at one frame in this order, a kit's slides among its ons
    Kind kind = Kind::On;
    bool sound = true, midi = true, hand = false, glide = false;
    int32_t at = 0;          // frames from the window's first
    uint32_t id = 0;         // of the note: an off, slide or pressure carries its on's
    int16_t key = 0, from = -1; // from: a slide's old key
    // A kit's hit: the sampler's packed pad note (pad_note(), model/sampler.h), `key` its low 7 bits; -1 on other tracks.
    int32_t pad = -1, pad_from = -1; // pad_from: a slide's old one
    int32_t tail = 0;        // a slide: the old key goes on by MIDI that many frames over the new one; a kit's off: its MIDI note too
    uint8_t velocity = 100;  // On, Slide; Pressure: its value
    float accent = -1;       // as engine_note_on()'s
    StepSound step;
    uint32_t place = 0;      // a clip note's draw: its tick, key, pass and track mixed (step_hash()); 0 by hand. ECHO gives each repeat its own
};

class NoteList {
public:
    static constexpr unsigned room = 1024;
    // False when full: the event is left out. An off still goes in then, in place of the last event that is not one:
    // a note that never starts is better than one that never ends.
    bool push(const NoteEvent& event);
    void sort(); // stable: at, then kind (NoteEvent::Kind)
    void clear() { count = 0; }
    NoteEvent* begin() { return events.data(); }
    NoteEvent* end() { return events.data() + count; }
    const NoteEvent* begin() const { return events.data(); }
    const NoteEvent* end() const { return events.data() + count; }
    unsigned size() const { return count; }
private:
    std::array<NoteEvent, room> events {};
    unsigned count = 0;
};

// What the chains' plug-in slots work in, one block at a time: an engine host has one for all its tracks.
struct NoteRunnerRoom {
    static constexpr unsigned most = 512, in_room = 1024; // what a plug-in may send a block, and what it may get
    static constexpr int32_t never = INT32_MAX;

    // At the block's start, before the first chain.
    void start(unsigned block_frames) { frames = block_frames; for (auto& r : ran) r.now = false; }
    // A plug-in is run once a block, whatever asks for it. False: it has been. `by`: the place that asks, a slot's Plug
    // (nullptr: an instrument, which plays after this). What another place left sounding in it is silenced first.
    bool claim(PluginRunner* runner, const void* by = nullptr);
    struct Ran { const PluginRunner* runner = nullptr; const void* by = nullptr; bool now = false; }; // only compared: both may be gone
    std::array<Ran, track_count * (note_fx_slots + 1)> ran {}; // the last place each ran for; now: in this block
    unsigned frames = 0;

    // The tracks' controllers, bend and channel pressure, each track's in time order: all its plug-in slots hear them. One
    // past the block's end (a MIDI track reads its clip ahead) waits for its own.
    struct Control { int32_t at; uint8_t track, status, data1, data2; };
    void control(const Control& control); // full: the last value of its kind takes the place of the one before
    void shift(unsigned track, int32_t by); // as NoteChain::shift(), those that wait
    void next_block();                    // after the last chain: those of this block go
    std::array<Control, 512> controls {};
    unsigned control_count = 0;

    // One slot's, while its notes go on through the chain.
    struct After { uint8_t flags = 0; uint32_t place = 0; }; // what is held into the slot after a message (NoteChain::Plug)
    std::array<NoteList, 2> lists;                           // what comes to this slot and to the next plug-in's
    std::bitset<NoteList::room> fed;                         // of that list, the ones that are the plug-in's; the others go by it
    std::array<RunnerNote, in_room> in {};
    std::array<After, in_room> after {};
    std::array<RunnerNote, most> out {};
    unsigned in_count = 0, out_count = 0, in_read = 0, out_read = 0;
    uint8_t flags = 0; // of all held into it in the block: an answer may have an earlier frame than what it answers
    int32_t frozen_at = never, end_at = never; // the frame the print starts on, not come to yet; and one where notes end:
    bool end_all = false;                      // all the plug-in plays, else what sounds
};

struct NoteContext {
    double tick_frames, frame_rate; uint8_t root, scale; bool drums; unsigned track;
    // For plug-ins. None: they let notes through (a run between blocks, which only ends what plays).
    NoteRunnerRoom* runners = nullptr;
    int32_t frozen = NoteRunnerRoom::never; // from that frame on a print plays the clip
    bool clip_out = true;                   // and the clip goes out by MIDI
    bool kit = false;                       // its notes are pads (NoteEvent::pad)
};

class NoteChain {
public:
    // A kind, bypass or plug-in changed: restart(). Two slots of one kind that change places look like new values here:
    // whoever moves slots calls restart().
    void set(const NoteFxChain& chain);
    void set_value(unsigned slot, unsigned param, int value); // from the next note
    void restart() { silent = true; }                   // ends what sounds, drops what the effects hold back, on the next run's frame 0
    void silence() { silent = drop = true; }            // and the notes kept for a later window (a MIDI track's clip, read ahead)
    // The windows start `by` frames earlier from the next one on: what waits keeps its time. Notes by hand are timed
    // from the block, not from the window's time, and stay where they are.
    void shift(int32_t by);
    // From frame `from` of the next window on, a clip's notes (NoteEvent::place) make no sound, the repeats that wait
    // too, and go out by MIDI alone: the track's print has them. never: they sound.
    static constexpr int32_t never = NoteRunnerRoom::never;
    void silence_clip(int32_t from) { clip_silent = from; }
    // The chain goes: what it plays ends, and the notes kept for later windows come out now, at their frames, past the
    // effects. silence() and a run after it, so that the chain forgets them.
    void leave(NoteList& list, const NoteContext& context);
    bool restarting() const { return silent; }
    bool active() const { return fx.active(); }
    // The plug-in of a slot (nullptr: none, or missing: notes go through). Another one: what the last played ends first.
    void set_runner(unsigned slot, PluginRunner* runner);
    void end_made(int32_t at); // what the plug-ins play ends at that frame of the next window (the track is muted)
    bool runs_plugins() const;
    unsigned latency() const;  // of its plug-ins, in frames
    const NoteFxChain& chain() const { return fx; }     // as set
    bool waiting() const { return sounding || held.size() || waits.count; } // notes still to come or to end
    // In place: the list becomes what plays, in the order it plays. At one frame a key's off may follow its on there
    // (two notes that came to one key), so it is not to be sorted again. Events at `frames` or later are kept here
    // for the next run.
    void run(NoteList& list, unsigned frames, const NoteContext& context);
    uint32_t next_id() { if (!++last_id) ++last_id; return last_id; } // never 0
private:
    // The notes a slot has started: for each that came in, what it plays. One that plays nothing is not in it.
    struct Started {
        uint32_t source, id;
        int16_t key;
        bool ended = false; // arrived: its off found no room in `held`
        int32_t delay = 0;  // STRUM: how late it started, and how late it ends
        bool past = false;  // a plug-in slot: it went by, the plug-in has not had it
    };
    struct Table {
        static constexpr unsigned room = 256;
        std::array<Started, room> notes {};
        unsigned count = 0;
        Started* find(uint32_t source);
        void remove(Started* note) { *note = notes[--count]; }
    };
    struct Sounding { bool on = false; NoteEvent note; }; // the note as it started, on the key it has now
    struct PadSounding { int voice = 0; uint32_t id = 0; NoteEvent note; }; // the same of a kit's pad and pitch (pad_voice())

    // An event that goes on later, from `slot`. A repeat of ECHO's has the rest: its on makes its off and the next repeat.
    struct Waiting {
        NoteEvent event;
        uint8_t slot = 0, left = 0, decay = 0; // left: repeats after this one
        int8_t pitch = 0;
        bool more = false;                     // a repeat's off: one more waits, and its off takes this one's place
        int32_t step = 0, length = 0;          // frames; step 0: not a repeat
        uint8_t number = 1;                    // of the repeat, from 1
        uint32_t place = 0;                    // its source's
        uint32_t source = 0;                   // the first repeat: of this note, whose end may still make it shorter
    };
    struct Waits { // in time order, as a NoteList; only the numbers in `order` move
        static constexpr unsigned room = 256;
        std::array<Waiting, room> notes {};
        std::array<uint8_t, room> order {}; // the first `count` are in use, the rest free
        unsigned count = 0;
        Waits();
        Waiting& operator[](unsigned n) { return notes[order[n]]; }
        void push(const Waiting& waiting);
        Waiting pop(unsigned n);
    };
    struct Chord { // STRUM's, notes that came within 30 ms
        bool open = false, down = false, next_down = false; // next_down: Alternate's
        int32_t first = 0;  // its first note's frame from the window's first
        unsigned count = 0; // notes so far
    };
    struct Gathered { NoteEvent event; uint8_t slot = 0; };
    // A plug-in slot. Its notes have ids of their own after it, so that what it plays and what went in are kept apart.
    // The notes that go by it (the plug-in lets them through, or a frozen track's pads) are in the slot's table.
    struct Plug {
        // What is held into it: a note by hand, for MIDI (NoteEvent::hand); one that is not a clip's (the arp's too); one
        // that came by MIDI and is not sent on, or the last one in was such; one whose pressure is not sent on.
        enum : uint8_t { Hand = 1, Pad = 2, Private = 4, Quiet = 8 };
        struct Down { uint32_t id = 0; uint8_t flags = 0; int voice = 0; }; // voice: of a kit's hit (pad_voice()); one value on other tracks
        PluginRunner* runner = nullptr;
        bool ran = false;                  // it has been called: it may hold notes
        bool gives = false;                // its last answer: notes, not -1
        std::array<Down, 128> down {};     // its keys, as it has them
        std::bitset<128> release;          // down there, though the chain has ended them: up first thing in the next block
        unsigned hands = 0, pads = 0, privates = 0, quiets = 0, held = 0; // of `down`
        bool last_private = false;
        uint32_t place = 0;                // of the last clip note in
        std::array<uint32_t, 128> made {}; // the notes it plays
        std::bitset<128> loud, by_hand;    // of those, the ones that sound, and that go out as by hand
        uint32_t drawn = 0;                // its notes since the last one in, for their places
        NoteRunnerRoom::After now;         // as far as its notes have gone on
        int32_t cut = never;               // what it plays ends there
        // A kit: the hits that went in, in order, until one the plug-in sends has taken its pad note and step, or the
        // frame for that (its latency later) has gone by. Full: the newest is left out.
        struct Hit { int32_t at; int16_t key; int32_t pad; StepSound step; };
        std::array<Hit, 256> hits {};
        unsigned hit_count = 0;
        void drop_hit(unsigned n) { std::copy(hits.begin() + n + 1, hits.begin() + hit_count, hits.begin() + n); --hit_count; }
        NoteRunnerRoom::After after() const;
        void lift() { down.fill({}); hands = pads = privates = quiets = held = 0; } // nothing is held into it
    };

    // The chain from one plug-in slot (`from`; -1 its start) to the next, or to its end: what comes there, what waits
    // and what the plug-in made, by frame.
    void play(NoteEvent* event, const NoteEvent* end, int from, unsigned frames, NoteList& out, const NoteContext& context);
    unsigned next_plugin(unsigned slot, const NoteContext& context) const; // from `slot` on; note_fx_slots: none
    void run_plugin(unsigned slot, const NoteList& list, unsigned frames, const NoteContext& context);
    void feed(unsigned slot, const NoteList& list, unsigned frames, const NoteContext& context); // into NoteRunnerRoom::in
    bool goes_past(unsigned slot, NoteEvent& event, bool fed);
    bool next_made(unsigned slot, NoteEvent& event, const NoteContext& context); // false: no more; not taken yet
    void take_made(unsigned slot, NoteEvent& event, const NoteContext& context);
    bool arrives(const NoteEvent& event); // the chain's start; false: of a note it does not know, or no longer
    void enter(NoteEvent event, unsigned slot, NoteList& out, const NoteContext& context); // through the slots from `slot` on
    bool pass(unsigned slot, NoteEvent& event, const NoteContext& context);                // false: left out
    bool strum(unsigned slot, NoteEvent& event);
    void strum_chord(unsigned slot, NoteList& out, const NoteContext& context); // the ons gathered on one frame
    void echo(unsigned slot, const NoteEvent& event, const NoteContext& context);
    Waiting next_waiting(unsigned n); // takes it out
    bool fits() const { return waits.count + owed + 2 <= Waits::room; } // an on and its off
    bool change(unsigned slot, NoteEvent& event, const NoteContext& context);              // a note's key and velocity; false: not played
    void finish(const NoteEvent& event, NoteList& out, const NoteContext& context);
    void finish_pad(const NoteEvent& event, NoteList& out); // a kit's
    bool hold_pad(const NoteEvent& note);                   // its pad and pitch are this one's; false: no room
    void drop_pad(PadSounding* pad) { *pad = pads[--pad_count]; --sounding; }
    // Ends the sound and the MIDI that play on a key, or one of them, whoever's they are.
    void end_key(unsigned key, bool sound, bool midi, int32_t at, NoteList& out);
    bool splits(unsigned key, bool sound, bool midi) const; // that leaves a note there its other half

    NoteFxChain fx;
    // The notes that came in and whose off has not, playing or not (left out, its key taken, silenced): a slide of one
    // that does not play starts it again, so a tied line goes on. Key silenced_key: not heard of since a silence(),
    // the first to go when the table is full (a Stop may send no offs).
    static constexpr int16_t silenced_key = -1;
    Table arrived;
    std::array<Table, note_fx_slots> tables {};
    std::array<Plug, note_fx_slots> plugs {};
    unsigned stage_end = note_fx_slots; // enter() stops there: the next plug-in's slot
    // The chain's end: whose each key's sound is [0], and whose its MIDI [1]. Mostly one note's; a note of a frozen
    // track's clip goes out by MIDI alone and leaves the sound of one by hand on its key as it is.
    std::array<std::array<Sounding, 128>, 2> keys {};
    std::array<PadSounding, 256> pads {}; // a kit's sound, in place of keys[0]: the newest hit of each pad and pitch
    unsigned pad_count = 0;
    unsigned sounding = 0;             // how many notes have either; a kit's count once for each
    NoteList held;                     // events past the window; during run(), all of them
    Waits waits;
    unsigned owed = 0; // places in it kept for the offs of ons that wait, or that STRUM started late
    std::array<Chord, note_fx_slots> chords {};
    std::array<Gathered, 256> gathered {}; // ons at one frame on their way into a STRUM: it needs them all for its order (a kit's slides there go on before them)
    unsigned gathered_count = 0;
    bool silent = false, drop = false;
    int32_t clip_silent = never;
    uint32_t last_id = 0, draws = 0;   // draws: RANDOM's notes by hand so far
};

} // namespace rhythmer

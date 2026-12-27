#include <cstdint>
#include <cmath>
#include <cstring>
#include <algorithm>
#define JUNGLE_AUDIO_CODE
#define FM1_AUDIO_DATA
namespace rhythmer {
enum {
    JUNGLE_RATE = 44100,         
    JUNGLE_NATIVE_BPM_X10 = 1600, 
    JUNGLE_STEPS = 32,           
    JUNGLE_SLICES = 16,          
    JUNGLE_TICKS = 48,           
    JUNGLE_BPM_MIN_X10 = 200,
    JUNGLE_BPM_MAX_X10 = 4000
};


enum { JUNGLE_ROLL_KEYS = 16 };

struct jungle_step { uint8_t active, slice, stretch; int8_t pitch; };


struct BreakManipulator::State {
 const PadSound* slice_pads=nullptr;
 const SampleData* source_a=nullptr;
 unsigned source_bars=2;
 static void jungle_midi_out(unsigned){}
/* SPDX-License-Identifier: GPL-3.0-only WITH GPL-3.0-linking-exception */
/* JUNGLE engine. See jungle.h.
 *
 * Clock: an integer accumulator gains bpm_x10 * 4 * JUNGLE_TICKS per sample
 * and emits a tick at JUNGLE_RATE * 600, so tempo is exact with no drift.
 * Sequencer, rolls and one-shots act on ticks; voices render per sample.
 *
 * The break is SEA5 in the memory-mapped sample bank. Each voice decodes
 * 20-frame groups on demand and keeps the last two, so playback forward
 * costs one group decode per 20 source frames; a new start decodes from its
 * 320-frame chunk's seed.
 *
 * STRETCH hits: the voice's timeline moves at half speed while two grains
 * read the slice at full speed. Every `hop` samples a new grain starts at
 * the timeline and fades in over `fade` samples while the previous one
 * fades out (the two always sum to one), so each piece sounds twice. At a
 * trigger both grains start at the slice, which keeps the attack whole.
 * The defaults, 38 ms pieces and a 10 ms splice, are the user's pick: the
 * closest to an Akaizer-style 200% stretch. The splices bubble a little in
 * the lows; that is part of the sound (a band split did not help).
 *
 * No division by variables in audio code: everything it calls must stay
 * safe while Flash is being written. */

#define FM1_SEA_GROUP 20
#define FM1_SEA_FRAMES 320


#ifndef FM1_AUDIO_DATA
#define FM1_AUDIO_DATA
#endif

/* Rhythmer omits the upstream EQ, saturation, compressor and bitcrusher. */

#ifndef JUNGLE_FADE_IN
#define JUNGLE_FADE_IN 48   /* samples, ~1.1 ms; equal fades keep a crossfade flat */
#endif
#ifndef JUNGLE_FADE_OUT
#define JUNGLE_FADE_OUT 48
#endif

#define TICK_THRESHOLD ((uint32_t)JUNGLE_RATE * 600U)
#define BAR_TICKS (JUNGLE_STEPS * JUNGLE_TICKS)
#define BEAT_TICKS (4 * JUNGLE_TICKS)
#define FULL 32767
#define SHOT_TICKS (JUNGLE_TICKS / 2)
#define SEA_BYTES 228U
#define NO_GROUP 0xffffffffU
#define ONE_Q24 (1U << 24)

/* 2^(n/12) in Q16 for n = -24..+24. */
inline static FM1_AUDIO_DATA const uint32_t pitch_q16[49] = {
    16384, 17358, 18390, 19484, 20643, 21870, 23170, 24548,
    26008, 27554, 29193, 30929, 32768, 34716, 36781, 38968,
    41285, 43740, 46341, 49097, 52016, 55109, 58386, 61858,
    65536, 69433, 73562, 77936, 82570, 87480, 92682, 98193,
    104032, 110218, 116772, 123715, 131072, 138866, 147123, 155872,
    165140, 174960, 185364, 196386, 208064, 220436, 233544, 247431,
    262144,
};
/* DJ filter: Chamberlin state-variable, run twice per sample (88.2 kHz)
 * to stay stable up to its 12 kHz top. Q15 frequency coefficients and the
 * cutoff in Hz per knob value; 64 is off. Q 1.4 gives a sweep some edge
 * (the level moves at most ~1 dB above the dry break); the panel uses it
 * only while the knob turns and rests at a flat Q 0.8. */
inline static FM1_AUDIO_DATA const uint16_t filter_f[128] = {
    350, 375, 402, 430, 460, 493, 528, 565, 606, 648, 694, 744,
    796, 853, 913, 978, 1047, 1121, 1201, 1286, 1377, 1475, 1579, 1691,
    1811, 1939, 2076, 2223, 2381, 2550, 2730, 2924, 3131, 3352, 3590, 3844,
    4116, 4407, 4719, 5053, 5410, 5792, 6202, 6640, 7108, 7610, 8147, 8721,
    9334, 9991, 10693, 11443, 12245, 13101, 14016, 14992, 16033, 17144, 18327, 19587,
    20928, 22353, 23865, 25469, 0, 70, 76, 82, 89, 96, 104, 112,
    122, 132, 142, 154, 167, 181, 195, 211, 229, 248, 268, 290,
    314, 339, 367, 397, 430, 465, 504, 545, 590, 638, 691, 747,
    809, 875, 947, 1025, 1109, 1200, 1298, 1405, 1520, 1645, 1780, 1926,
    2084, 2255, 2440, 2641, 2857, 3092, 3346, 3620, 3917, 4238, 4586, 4962,
    5368, 5808, 6283, 6797, 7353, 7954, 8604, 9306,
};
inline static const uint16_t filter_hz[128] = {
    150, 161, 172, 184, 197, 211, 226, 242, 259, 278, 297, 319,
    341, 365, 391, 419, 449, 480, 514, 551, 590, 632, 677, 724,
    776, 831, 890, 953, 1020, 1093, 1170, 1253, 1342, 1437, 1539, 1648,
    1764, 1889, 2023, 2167, 2320, 2485, 2661, 2849, 3051, 3267, 3499, 3747,
    4012, 4297, 4601, 4927, 5277, 5651, 6051, 6480, 6939, 7431, 7957, 8521,
    9125, 9772, 10464, 11206, 0, 30, 32, 35, 38, 41, 45, 48,
    52, 56, 61, 66, 71, 77, 84, 91, 98, 106, 115, 124,
    134, 145, 157, 170, 184, 199, 216, 233, 253, 273, 296, 320,
    346, 375, 406, 439, 475, 514, 556, 602, 651, 705, 763, 825,
    893, 966, 1046, 1132, 1225, 1325, 1434, 1552, 1679, 1817, 1966, 2128,
    2302, 2491, 2696, 2917, 3157, 3416, 3696, 4000,
};
#define FILTER_OPEN 64
/* Damping 1/Q in Q14; jungle_filter_resonance sets it (host listening tests). */
volatile int32_t ctl_filter_damp = 20480; /* Q 0.8: flat; the panel raises it while sweeping */

enum { REPEAT, DOWN, UP, SHRINK, BUILD, ECHO, STRETCH_ALL };
enum { STRETCH_KEY = 2 };
#define BEAT (4 * JUNGLE_TICKS)
/* Per roll key: ticks between hits and what each hit does. */
inline static FM1_AUDIO_DATA const struct { uint8_t ticks, kind; } rolls[JUNGLE_ROLL_KEYS] = {
    { BEAT, REPEAT }, { BEAT, BUILD }, { 0, STRETCH_ALL }, { BEAT * 3 / 4, ECHO },
    { BEAT / 2, REPEAT }, { BEAT / 2, DOWN }, { BEAT / 2, UP }, { BEAT / 2, SHRINK },
    { BEAT / 4, REPEAT }, { BEAT / 4, DOWN }, { BEAT / 4, UP }, { BEAT / 4, SHRINK },
    { BEAT / 8, REPEAT }, { BEAT / 8, DOWN }, { BEAT / 8, UP }, { BEAT / 8, SHRINK },
};

/* Reads the SEA5 source, keeping the last two decoded 20-frame groups. */
struct reader {
    uint32_t pos, frac;              /* grain position, Q24 fraction */
    uint32_t cached[2], state_group; /* decoded group per slot; group the state follows */
    int32_t state[8];
    int16_t pcm[2][FM1_SEA_GROUP];
};
struct voice {
    uint32_t first_frame, end_frame, trim_start, trim_end;
    uint64_t length_q24;
    const uint8_t *source; /* SIX: retain old loop during the 48-sample crossfade */
    uint32_t pos, frac, rate; /* timeline: source frame, Q24 fraction and step */
    uint32_t grain_rate;      /* stretch: grain step, Q24; 0 = read at the timeline */
    uint32_t grain_step;      /* crossfade rise per sample, Q24 */
    uint16_t grain_hop, grain_fade, grain_age;
    int32_t env, gain;        /* Q15 */
    int32_t tone, low;        /* one-pole low-pass: Q15 coefficient (FULL = open) and state */
    uint16_t gate;            /* ticks until release, 0 = play to the end */
    uint8_t active, releasing, rising; /* rising: the reader whose window goes up */
    struct reader read[2];
};

/* Control task -> audio: single-word writes only. */
volatile uint16_t ctl_bpm = JUNGLE_NATIVE_BPM_X10;
volatile uint32_t ctl_reciprocal = 0xffffffffU / (JUNGLE_NATIVE_BPM_X10 * 4U * JUNGLE_TICKS);
volatile uint8_t ctl_playing, ctl_rhythm, ctl_auto, ctl_freeze;
uint8_t six_chop_mode, six_seq_roll;
/* SEQ owns the playback gate in both LOOP and CHOP. Manual punch-ins remain an overlay. */
uint32_t six_seq_gates;
int16_t six_seq_hit=-1;
uint8_t six_seq_release, six_seq_new;
volatile uint8_t ctl_roll;     /* 0, or 1 + rate * 4 + variant */
volatile uint8_t ctl_straight; /* request counter */
volatile uint16_t ctl_shot;    /* request counter << 4 | slice */
volatile uint32_t ctl_seed;
volatile int8_t ctl_transpose;
volatile uint8_t ctl_filter = FILTER_OPEN;
volatile uint8_t ctl_warp, ctl_stretch_hold;
volatile uint32_t ctl_stretch_ratio = 16384; /* timeline / grain speed, Q16: 1 / slow; 4x, the user's pick */
/* Slower holds each slice's loud attack longer: -0.8, -1.4, -2.0 dB for
 * 2x, 3x, 4x keep stretch hits level with the rest (measured at 38/10 ms). */
volatile int32_t ctl_stretch_gain = 26029;
/* Piece and splice in output samples; crossfade rise per sample, Q24. */
volatile uint16_t ctl_grain_hop = 1675, ctl_grain_fade = 441; /* 38 ms, 10 ms */
volatile uint32_t ctl_grain_step = ONE_Q24 / 441;
/* Sample binding: pointer last, so audio never sees new data with old sizes. */
const uint8_t *volatile src_data;
volatile uint32_t src_frames, src_slice;
volatile uint32_t ctl_speed; /* source frames per output sample at the tempo, Q24 */
volatile uint8_t src_generation;

/* Audio -> control task. */
volatile int8_t view_step = -1, view_roll = -1;

/* Audio state. */
struct voice voices[2];
struct jungle_step steps[JUNGLE_STEPS];
uint8_t fill_key;     /* SEQ fill this phrase: 0, or 1 + white key */
uint16_t fill_start;  /* its first tick in the phrase */
uint8_t stretch_all;  /* the STRETCH key holds: every hit stretched */
uint32_t tick_acc, tick_late, rng = 0x9e3779b9U; /* tick_late: Q16 samples since the tick */
uint16_t bar_tick;
uint8_t was_playing, pattern_ready, last_slice, seen_straight, seen_generation;
/* MIDI clock in: counters from the routing task (one writer each). */
volatile uint32_t clk_pulses, clk_mark; /* clk_mark: pulses at the last Start/Continue */
volatile uint8_t clk_starts, clk_continues, clk_stops;
/* Following it: the n-th pulse since pulse_base marks tick 8(n-1). A DAW
 * may send its pulses in bursts, once per audio buffer, so the break does not
 * jump to each pulse: a phase-locked loop runs it on its own clock, rate
 * lock_rate (the tempo it has found, as a tick increment), steered towards
 * the pulses by the phase error (1/256 tick, smoothed in lock_err), which
 * also slowly corrects lock_rate. Only when it is more than LOCK_FAR ticks
 * out does it jump ahead or wait. */
enum { CLOCK_LOST = JUNGLE_RATE }; /* a second without pulses */
enum { LOCK_FAR = 48 };            /* six pulses */
#ifndef LOCK_I
#define LOCK_I 23                  /* tempo correction: the error x 2^-LOCK_I per pulse */
#endif
#ifndef LOCK_I_FAST
#define LOCK_I_FAST 20
#endif
#ifndef LOCK_P
#define LOCK_P 16
#endif
#ifndef ROUGH_PULSES
#define ROUGH_PULSES 24U           /* the rough tempo over this many pulses */
#endif
#ifndef LOCK_MOST
#define LOCK_MOST 2
#endif
uint8_t ext, ext_playing, seen_starts, seen_continues, seen_stops;
uint32_t pulse_base, ext_ticks, last_pulses, frame_count, last_pulse_frame;
uint32_t lock_rate, lock_seen;
int32_t lock_err;
volatile uint32_t view_rate;
/* A first rough tempo, from the frames of the first two beats after Start
 * or Continue (rough_frame: the first pulse), for the control task to work
 * out and hand back as ctl_rough_rate, so the loop need not pull in from far
 * away. */
uint32_t rough_base, rough_frame;
uint8_t rough_state, rough_seen, rough_done; /* rough_state: 0 first pulse, 1 two beats, 2 done */
volatile uint32_t view_rough_span, ctl_rough_rate;
volatile uint8_t view_rough, ctl_rough;
volatile uint8_t view_ext, view_playing;
/* Clock out: ticks since the internal clock started; F8 every 8th. */
unsigned six_start_tick;
uint32_t run_ticks;
int8_t last_pitch;
uint16_t seen_shot;
int8_t shot_pending = -1;
uint8_t roll_now, roll_slice; /* roll_now: 0, or 1 + key */
int8_t roll_pitch;
uint16_t roll_wait, roll_count, roll_elapsed; /* ticks to the next hit, hits, ticks since start */
int32_t roll_gain, roll_tone;
int32_t filter_low, filter_band, filter_coefficient;
uint8_t filter_was_open = 1; /* leaving open jumps straight to the cutoff */
/* Comb: a feedback delay line of 23 ms, power of two for a mask. The output
 * is scaled by sqrt(1 - fb^2), which holds the average power of a broad
 * signal steady whatever the feedback. Feedback and scale glide per block. */
enum { COMB_SIZE = 1024 };
int32_t comb[COMB_SIZE];
uint32_t comb_write, comb_left;
int32_t comb_fb, comb_gain = FULL;
volatile int32_t ctl_comb_fb, ctl_comb_gain = FULL;
volatile uint16_t ctl_comb_delay = 535; /* E2, ~12 ms */
/* Delay in samples for C2..B2: 44100 / f. */
inline static const uint16_t comb_notes[12] = {674, 636, 601, 567, 535, 505, 477, 450, 425, 401, 378, 357};
#ifdef JUNGLE_TRACE
uint32_t jungle_host_frame;
void jungle_host_trigger(uint32_t frame, unsigned slice, int pitch, int32_t gain);
#endif

void jungle_init(void)
{
    memset(voices, 0, sizeof voices);
    /* SIX can restore a stopped project without a power cycle: no old tail/control survives. */
    memset(comb,0,sizeof comb);
    comb_write=comb_left=0;comb_fb=0;comb_gain=FULL;filter_low=filter_band=filter_coefficient=0;
    filter_was_open=1;
    six_start_tick=0;rng=0x9e3779b9U;tick_acc=tick_late=bar_tick=run_ticks=frame_count=0;
    ctl_playing=ctl_roll=ctl_freeze=ctl_stretch_hold=0;ext=ext_playing=0;
    last_slice=0;last_pitch=0;stretch_all=0;six_chop_mode=six_seq_roll=six_seq_release=six_seq_new=0;six_seq_hit=-1;six_seq_gates=0;
    fill_key = 0;
    for (unsigned i = 0; i < JUNGLE_STEPS; ++i) {
        steps[i].active = !(i & 1U);
        steps[i].slice = (uint8_t)(i / 2U % JUNGLE_SLICES);
        steps[i].pitch = 0;
    }
    was_playing = pattern_ready = roll_now = 0;
    shot_pending = -1;
    seen_shot = ctl_shot;
    seen_straight = ctl_straight;
    view_step = view_roll = -1;
}
/* The loop is two bars: its own tempo is 480 s / duration, so at bpm the
 * source advances frames * bpm_x10 / (44100 * 4800) frames per sample. */
uint32_t six_tick_mask;
void jungle_tick_mask(uint32_t mask) { six_tick_mask=mask; }
void update_speed(void)
{
    ctl_speed = (uint32_t)((((uint64_t)src_frames * ctl_bpm << 24) + 105840000U) / (105840000ULL * source_bars));
}
int jungle_bind(const uint8_t *sea, unsigned bytes, unsigned frames)
{
    src_data = NULL;
    src_generation = (uint8_t)(src_generation + 1U);
    if (!sea || frames < 16U) {
        src_frames = 0;
        return -1;
    }
    src_frames = frames; /* two bars at 16 kHz, 160 BPM; no duplicate virtual bar */
    src_slice = frames / JUNGLE_SLICES; /* sixteen unique eighth-note chops in the stored two bars */
    update_speed();
    src_data = sea;
    return 0;
}
// Capture [start,end) on trigger. A/B share the same musical timeline even
// when the recordings have different native frame counts or sample rates.
bool set_region(voice& v,const uint8_t* data){
    const auto* sample=reinterpret_cast<const SampleData*>(data);
    if(!sample || sample->frames<16 || !src_frames)return false;
    v.first_frame=0;
    v.end_frame=sample->frames;
    if(!slice_pads)return true; // standalone FM-1 reference uses absolute positions
    if(!source_a || !source_a->model_frames())return false;
    auto map_frame=[&](uint32_t frame){
        if(frame>=source_a->model_frames())return sample->frames;
        return sample==source_a ? std::min(sample->frames,sample->own(frame))
            : uint32_t(uint64_t(frame)*sample->frames/source_a->model_frames());
    };
    v.first_frame=map_frame(v.trim_start);
    if(v.trim_end)v.end_frame=map_frame(v.trim_end);
    if(v.first_frame>=v.end_frame)return false;
    v.length_q24=uint64_t(std::ceil(double(v.end_frame-v.first_frame)*src_frames*16777216.0/sample->frames));
    return true;
}
/* Audio-task only: both slots have identical format. Preserve timeline, pitch,
 * stretch grains and roll state; crossfade the current voice with the new source. */
void jungle_swap(const uint8_t *data){
 if(!data||data==src_data)return;
 unsigned k=voices[1].active&&(!voices[0].active||voices[1].env>voices[0].env)?1:0;
 if(voices[k].active&&!voices[k].releasing){
  voices[k^1]=voices[k];voices[k].releasing=1;
  struct voice *v=&voices[k^1];v->source=data;v->env=0;
  if(!set_region(*v,data))v->active=0;
  for(unsigned r=0;r<2;r++)v->read[r].cached[0]=v->read[r].cached[1]=v->read[r].state_group=NO_GROUP;
 }
 src_data=data;seen_generation=++src_generation;
}
const uint8_t *jungle_bound(void) { return src_data; }
unsigned jungle_native_bpm_x10(void)
{
    uint32_t frames = src_frames;
    return frames ? (unsigned)((76800000U + frames / 2U) / frames) : 0U;
}
void jungle_start_phase(unsigned tick){six_start_tick=tick%(JUNGLE_STEPS*JUNGLE_TICKS);}
void jungle_play(unsigned on) { ctl_playing = on ? 1U : 0U; }
void jungle_seed(uint32_t seed) { ctl_seed = seed; }
void jungle_tempo(unsigned bpm_x10)
{
    unsigned bpm = bpm_x10 < JUNGLE_BPM_MIN_X10 ? JUNGLE_BPM_MIN_X10 :
                   bpm_x10 > JUNGLE_BPM_MAX_X10 ? JUNGLE_BPM_MAX_X10 : bpm_x10;
    if(bpm==ctl_bpm)return; /* same tempo: no repeated divide/speed rebuild per CTL */
    ctl_reciprocal = 0xffffffffU / (bpm * 4U * JUNGLE_TICKS);
    ctl_bpm = (uint16_t)bpm;
    update_speed();
}
uint8_t clamp127(unsigned v) { return (uint8_t)(v > 127U ? 127U : v); }
void jungle_variation(unsigned rhythm) { ctl_rhythm = clamp127(rhythm); }
void jungle_pitch(int semitones)
{
    ctl_transpose = (int8_t)(semitones < -12 ? -12 : semitones > 12 ? 12 : semitones);
}
void jungle_filter(unsigned value) { ctl_filter = clamp127(value); }
void jungle_warp(unsigned amount) { ctl_warp = clamp127(amount); }
uint32_t isqrt(uint32_t v)
{
    uint32_t r = 0;
    for (uint32_t bit = 1U << 30; bit; bit >>= 2) {
        if (v >= r + bit) { v -= r + bit; r = (r >> 1) + bit; }
        else r >>= 1;
    }
    return r;
}
void jungle_feedback(unsigned amount)
{
    int32_t fb = (int32_t)(clamp127(amount) * 29491U / 127U); /* 0..0.9, Q15 */
    if (fb == ctl_comb_fb) return; /* unchanged panel value: no repeated square root */
    ctl_comb_gain = (int32_t)isqrt((1U << 30) - (uint32_t)(fb * fb));
    ctl_comb_fb = fb;
}
void jungle_feedback_note(unsigned pitch_class) { ctl_comb_delay = comb_notes[pitch_class % 12U]; }
void jungle_feedback_delay(unsigned tenths)
{
    unsigned samples = (tenths < 1U ? 1U : tenths > 230U ? 230U : tenths) * 441U / 100U;
    ctl_comb_delay = (uint16_t)(samples ? samples : 1U);
}
void jungle_stretch_hold(unsigned on) { ctl_stretch_hold = on ? 1U : 0U; }
void jungle_stretch_slow(unsigned times)
{
    static const uint16_t gains[3] = {29889, 27853, 26029};
    times = times < 2U ? 2U : times > 4U ? 4U : times;
    ctl_stretch_gain = gains[times - 2U];
    ctl_stretch_ratio = 65536U / times;
}
void jungle_stretch_grain(unsigned piece_ms, unsigned fade_tenths)
{
    unsigned hop = (piece_ms < 3U ? 3U : piece_ms > 80U ? 80U : piece_ms) * 441U / 10U;
    unsigned fade = (fade_tenths < 1U ? 1U : fade_tenths > 300U ? 300U : fade_tenths) * 441U / 100U;
    if (fade > hop) fade = hop;
    /* A single hop write switches; the fields are read once per hit. */
    ctl_grain_fade = (uint16_t)fade;
    ctl_grain_step = ONE_Q24 / fade;
    ctl_grain_hop = (uint16_t)hop;
}
void jungle_filter_resonance(unsigned q_tenths) { ctl_filter_damp = (int32_t)(163840U / (q_tenths < 5U ? 5U : q_tenths > 30U ? 30U : q_tenths)); }
unsigned jungle_filter_hz(unsigned value) { return filter_hz[value > 127U ? 127U : value]; }
void jungle_auto_roll(unsigned on) { ctl_auto = on ? 1U : 0U; }
void jungle_freeze(unsigned on) { ctl_freeze = on ? 1U : 0U; }
void jungle_straight(void) { ctl_straight = (uint8_t)(ctl_straight + 1U); }
void jungle_sequence_mode(unsigned chop){if(chop&&!six_chop_mode)six_seq_release=1;six_chop_mode=(uint8_t)(chop!=0);}
#include "rhythmer/engine/break_sequence_hold.inc"
void jungle_roll(unsigned key)
{
    if (key < JUNGLE_ROLL_KEYS) ctl_roll = (uint8_t)(1U + key);
}
void jungle_roll_off(void) { ctl_roll = 0; }
void jungle_one_shot(unsigned slice)
{
    if (slice < JUNGLE_SLICES)
        ctl_shot = (uint16_t)(((ctl_shot >> 4) + 1U) << 4 | slice);
}
int jungle_current_step(void) { return view_step; }
int jungle_playing(void) { return view_playing; }
void jungle_midi_realtime(unsigned status)
{
    if (status == 0xf8U) ++clk_pulses;
    else if (status == 0xfaU) { clk_mark = clk_pulses; ++clk_starts; }
    else if (status == 0xfbU) { clk_mark = clk_pulses; ++clk_continues; }
    else if (status == 0xfcU) ++clk_stops;
}
int jungle_clock(unsigned *bpm_x10)
{
    if (view_rough != rough_done) {
        rough_done = view_rough;
        uint32_t span = view_rough_span, rate = view_rate;
        uint32_t rough = span ? (uint32_t)((uint64_t)ROUGH_PULSES * 8U * TICK_THRESHOLD / span) : 0U; /* ticks over span */
        /* Only when the loop is more than 3% out. */
        if (rough && (rough > rate + rate / 33U || rough + rate / 33U < rate)) { ctl_rough_rate = rough; ++ctl_rough; }
    }
    *bpm_x10 = (view_rate + 2U * JUNGLE_TICKS) / (4U * JUNGLE_TICKS);
    return view_ext;
}
int jungle_roll_active(void) { return view_roll; }
void jungle_pattern(struct jungle_step out[JUNGLE_STEPS]) { memcpy(out, steps, sizeof steps); }

/* ---- Audio interrupt ---------------------------------------------------- */

JUNGLE_AUDIO_CODE unsigned rnd(void)
{
    uint32_t x = rng;
    x ^= x << 13; x ^= x >> 17; x ^= x << 5;
    rng = x;
    return x >> 16; /* 0..65535 */
}
/* 0..n-1 without division. */
JUNGLE_AUDIO_CODE unsigned rnd_below(unsigned n) { return (rnd() * n) >> 16; }

JUNGLE_AUDIO_CODE void straight_pattern(void)
{
    for (unsigned i = 0; i < JUNGLE_STEPS; ++i) {
        steps[i].active = !(i & 1U);
        steps[i].slice = (uint8_t)((i >> 1) & (JUNGLE_SLICES - 1));
        steps[i].pitch = 0;
        steps[i].stretch = 0;
    }
    fill_key = 0;
}

/* The plugin's generator: 8th-note base, 16th retrigger fills and slice
 * swaps, plus STRETCH hits; the first four 8ths stay plain to anchor the
 * groove. Probabilities are Q16: 0.55 and 0.2 of the 0..127 amount. */
JUNGLE_AUDIO_CODE void generate(void)
{
    unsigned rhythm = ctl_rhythm;
    straight_pattern();
    for (unsigned i = 0; i < JUNGLE_STEPS; i += 2) {
        unsigned early = i < 8;
        if (rnd() < rhythm * 284U) {
            steps[i + 1].active = 1;
            steps[i + 1].slice = steps[i].slice;
        }
        if (rnd() < rhythm * 103U)
            steps[i].slice = (uint8_t)rnd_below(JUNGLE_SLICES);
        /* Warp: up to a one-in-two chance per 8th at the top of the knob;
         * two in three stretch, one in three half speed (an octave down). */
        if (!early && rnd() < ctl_warp * 258U) {
            if (rnd() < 43691U) steps[i].stretch = 1;
            else steps[i].pitch = -12;
        }
    }
    /* SEQ fill: the phrase ends with one effect, from 8, 4 or 2 steps before
     * the end. 1/32 rolls only fit the last 2 steps, so 2 steps choose among
     * the 1/16 and 1/32 rolls and STRETCH; longer fills among the other keys. */
    if (ctl_auto) {
        unsigned length = 8U >> rnd_below(3), key;
        if (length == 2U) {
            key = rnd_below(9);
            key = key == 8U ? STRETCH_KEY : 8U + key;
        } else key = rnd_below(12);
        fill_key = (uint8_t)(1U + key);
        fill_start = (uint16_t)((JUNGLE_STEPS - length) * JUNGLE_TICKS);
    }
    pattern_ready = 1;
}

/* A slice pitched up runs fast into the next one, so it stops after
 * `ticks`; a stretch slice runs at half speed and needs no cut. */
JUNGLE_AUDIO_CODE unsigned pitch_gate(int pitch, unsigned stretch, unsigned ticks)
{
    return pitch > 0 && !stretch ? ticks : 0U;
}

JUNGLE_AUDIO_CODE void trigger(unsigned slice, int pitch, int32_t gain, unsigned gate, int32_t tone, unsigned stretch)
{
    pitch += ctl_transpose;
    if (pitch < -24) pitch = -24;
    if (pitch > 24) pitch = 24;
    stretch |= ctl_stretch_hold | stretch_all;
    uint32_t tempo = ctl_speed; /* Q24 */
    /* Two voices: the new one fades in while the old one fades out. */
    struct voice *v = !voices[0].active ? &voices[0] : !voices[1].active ? &voices[1] :
                      voices[0].env <= voices[1].env ? &voices[0] : &voices[1];
    for (unsigned i = 0; i < 2; ++i)
        if (voices[i].active) voices[i].releasing = 1;
    uint32_t pitched = (uint32_t)(((uint64_t)tempo * pitch_q16[pitch + 24]) >> 16);
    v->rate = stretch ? (uint32_t)(((uint64_t)pitched * ctl_stretch_ratio) >> 16) : pitched;
    v->grain_rate = stretch ? pitched : 0U;
    v->grain_hop = ctl_grain_hop;
    v->grain_fade = ctl_grain_fade;
    v->grain_step = ctl_grain_step;
    v->grain_age = 0;
    v->rising = 1;
    /* The tick fell between samples: start where the slice would be by now. */
    uint32_t ahead = (uint32_t)(((uint64_t)tick_late * v->rate) >> 16);
    if(slice_pads){
        if(slice>=16){v->active=0;return;}
        v->trim_start=slice_pads[slice].start;
        v->trim_end=slice_pads[slice].end;
    }
    if(!set_region(*v,src_data)){v->active=0;return;}
    v->pos = (slice_pads ? 0U : slice * src_slice) + (ahead >> 24);
    v->frac = ahead & 0xffffffU;
    for (unsigned r = 0; r < 2; ++r) {
        struct reader *g = &v->read[r];
        g->pos = v->pos;
        g->frac = v->frac;
        g->cached[0] = g->cached[1] = g->state_group = NO_GROUP;
    }
    v->env = 0;
    v->gain = stretch ? (gain * ctl_stretch_gain) >> 15 : gain;
    v->tone = tone;
    v->low = 0;
    v->gate = (uint16_t)gate;
    v->source = src_data;
    v->active = 1;
    v->releasing = 0;
#ifdef JUNGLE_TRACE
    jungle_host_trigger(jungle_host_frame, slice, pitch, gain);
#endif
}

JUNGLE_AUDIO_CODE unsigned auto_request(void)
{
    return ctl_auto && fill_key && bar_tick >= fill_start ? fill_key : 0U;
}

JUNGLE_AUDIO_CODE void fire_roll(void)
{
    unsigned key = (unsigned)(roll_now - 1U), variant = rolls[key].kind;
    unsigned every = rolls[key].ticks, gate = 0, n = roll_count < 12 ? roll_count : 12;
    /* Build: a beat each of 1/4, 1/8 and 1/16, then 1/32 until release. */
    if (variant == BUILD)
        every = roll_elapsed < BEAT ? BEAT : roll_elapsed < 2 * BEAT ? BEAT / 2 :
                roll_elapsed < 3 * BEAT ? BEAT / 4 : BEAT / 8;
    int pitch = roll_pitch;
    int32_t gain = FULL, tone = FULL;
    if (variant == DOWN) pitch -= 2 * (int)n;
    else if (variant == UP) pitch += 2 * (int)n;
    else if (variant == SHRINK) {
        gain = roll_gain;
        roll_gain = (roll_gain * 27853) >> 15; /* -1.4 dB per repeat */
        gate = (every * (8U - (n < 7 ? n : 7U))) >> 3;
        if (!gate) gate = 1;
    } else if (variant == ECHO) {
        /* -2.5 dB and a lower cutoff per repeat: ~5 kHz, 2 kHz, 900 Hz ... */
        gain = roll_gain;
        tone = roll_tone;
        roll_gain = (roll_gain * 24576) >> 15;
        roll_tone = (roll_tone * 22938) >> 15;
    }
    if (!gate) gate = pitch_gate(pitch, 0, every);
    trigger(roll_slice, pitch, gain, gate, tone, 0);
    ++roll_count;
    roll_wait = (uint16_t)every;
}

JUNGLE_AUDIO_CODE void on_tick(void)
{
    unsigned step = bar_tick / JUNGLE_TICKS, offset = bar_tick % JUNGLE_TICKS;

    for (unsigned i = 0; i < 2; ++i) {
        struct voice *v = &voices[i];
        if (v->active && v->gate && --v->gate == 0) v->releasing = 1;
    }
    if (bar_tick == 0 && (!ctl_freeze || !pattern_ready)) generate();
    if (offset == 0) {
        uint8_t request = ctl_straight;
        if (request != seen_straight) { seen_straight = request; straight_pattern(); }
        view_step = (int8_t)step;
    }

    unsigned seq_fire = offset == 0 && !six_chop_mode && six_seq_gates;
    const struct jungle_step *s = &steps[step];

    /* Manual rolls win over auto-rolls. A new roll waits for the next 16th
     * (32nd for 1/32 rolls); until then the previous roll or the pattern
     * keeps playing. Switching keys keeps the repeated slice. */
    unsigned request = ctl_roll;
    if (!request) request = six_seq_roll;
    if (!request && !six_chop_mode && six_seq_gates) request = auto_request();
    if (!request) {
        /* Released: carry on to the pattern's next hit, or the next 8th. */
        if (roll_now && (six_chop_mode || (seq_fire && s->active) || (offset == 0 && !(step & 1U)))) roll_now = 0;
    } else if (request != roll_now) {
        unsigned on_grid = rolls[request - 1U].ticks <= JUNGLE_TICKS / 2 ? bar_tick % (JUNGLE_TICKS / 2) == 0 : offset == 0;
        if (on_grid) {
            if (!roll_now) {
                unsigned here = seq_fire && s->active;
                roll_slice = here ? s->slice : last_slice;
                roll_pitch = here ? s->pitch : last_pitch;
            }
            roll_now = (uint8_t)request;
            roll_wait = 0;
            roll_count = 0;
            roll_elapsed = 0;
            roll_gain = roll_tone = FULL;
        }
    }
    stretch_all = roll_now && rolls[roll_now - 1U].kind == STRETCH_ALL;
    if (roll_now && !stretch_all) {
        if (roll_wait == 0) fire_roll();
        --roll_wait;
        if (roll_elapsed < 0xffffU) ++roll_elapsed;
    } else if (seq_fire && s->active) {
        /* With STRETCH held the pattern itself plays, every hit stretched. */
        trigger(s->slice, s->pitch, FULL, pitch_gate(s->pitch, s->stretch | ctl_stretch_hold | stretch_all, JUNGLE_TICKS), FULL, s->stretch);
        last_slice = s->slice;
        last_pitch = s->pitch;
    }
    view_roll = (int8_t)(roll_now ? roll_now - 1 : -1);

    if (shot_pending >= 0 && bar_tick % SHOT_TICKS == 0) {
        trigger((unsigned)shot_pending, 0, FULL, 0, FULL, 0);
        last_slice = (uint8_t)shot_pending;
        last_pitch = 0;
        shot_pending = -1;
    }
    if (++bar_tick >= BAR_TICKS) bar_tick = 0;
    if (!ext && !(run_ticks++ & 7U)) jungle_midi_out(0xf8U); /* 24 per beat */
}

/* Interpolated source at the reader, then a step forward; silent past the end. */
JUNGLE_AUDIO_CODE int32_t read_step(struct reader *r, const uint8_t *data, const voice* region, uint32_t rate)
{
    int32_t s = 0;
    if (slice_pads ? ((uint64_t(r->pos)<<24)+r->frac < region->length_q24) : r->pos + 1U < src_frames) {
        const auto* sample=reinterpret_cast<const SampleData*>(data);
        auto pcm=[&](double n){double position=region->first_frame+n*sample->frames/src_frames;
            unsigned a=std::min<unsigned>(unsigned(position),region->end_frame-1),b=std::min(a+1,region->end_frame-1);float f=float(position-a);
            float v=0;
            if (sample->stream) {
                if (!sample->break_cache || !sample->break_cache->ready.load(std::memory_order_acquire)) return int32_t(0);
                v=sample->break_cache->mono[a]+f*(sample->break_cache->mono[b]-sample->break_cache->mono[a]);
            } else {
                if (b >= sample->left.size()) return int32_t(0);
                v=sample->left[a]+f*(sample->left[b]-sample->left[a]);
                if(!sample->right.empty())v=(v+sample->right[a]+f*(sample->right[b]-sample->right[a]))*.5f;
            }
            if(!std::isfinite(v))v=0;
            return int32_t(std::clamp(std::round(v*32768.f),-32768.f,32767.f));};
        if(sample->frames==48000U){
            int32_t a=pcm(r->pos),b=pcm(r->pos+1);
            s=a+(((b-a)*int64_t(r->frac>>9))>>15);
        }else s=pcm(double(r->pos)+double(r->frac)/16777216.0);
    }
    r->frac += rate;
    r->pos += r->frac >> 24;
    r->frac &= 0xffffffU;
    return s;
}

JUNGLE_AUDIO_CODE int32_t render_voice(struct voice *v, const uint8_t *data, uint32_t frames)
{
    if (v->releasing) {
        v->env -= FULL / JUNGLE_FADE_OUT;
        if (v->env <= 0) { v->active = 0; return 0; }
    } else if (v->env < FULL) {
        v->env += FULL / JUNGLE_FADE_IN;
        if (v->env > FULL) v->env = FULL;
    }
    if(slice_pads){
        const uint64_t pos=(uint64_t(v->pos)<<24)+v->frac;
        if(pos>=v->length_q24){v->active=0;return 0;}
        const uint64_t fade=uint64_t(JUNGLE_FADE_OUT)*v->rate;
        if(v->length_q24-pos<fade)
            v->env=std::min<int32_t>(v->env,int32_t((v->length_q24-pos)*FULL/fade));
    }else{
        if (v->pos + 1U >= frames) { v->active = 0; return 0; }
        uint32_t left = frames - 1U - v->pos;
        if (!v->releasing && left <= ((JUNGLE_FADE_OUT * v->rate) >> 24) + 1U) v->releasing = 1;
    }
    int32_t s;
    if (!v->grain_rate) {
        /* Turntable: read at the timeline. */
        v->read[0].pos = v->pos;
        v->read[0].frac = v->frac;
        s = read_step(&v->read[0], data, v, 0);
    } else {
        /* Stretch: the newest grain alone, after the splice crossfade. */
        s = read_step(&v->read[v->rising], data, v, v->grain_rate);
        if (v->grain_age < v->grain_fade) {
            uint32_t w = v->grain_age * v->grain_step;
            int32_t b = read_step(&v->read[v->rising ^ 1U], data, v, v->grain_rate);
            s = (int32_t)(((int64_t)s * w + (int64_t)b * (ONE_Q24 - w)) >> 24);
        }
    }
    if (v->tone < FULL) {
        v->low += ((s - v->low) * v->tone + 16384) >> 15; /* rounded: no stuck offset */
        s = v->low;
    }
    s = (((s * v->env) >> 15) * v->gain) >> 15;
    v->frac += v->rate;
    v->pos += v->frac >> 24;
    v->frac &= 0xffffffU;
    if (v->grain_rate && ++v->grain_age >= v->grain_hop) {
        /* The older grain is done: it restarts, rising, at the timeline
         * (after this sample's step); the current one fades out. */
        struct reader *done = &v->read[v->rising ^ 1U];
        v->grain_age = 0;
        v->rising ^= 1U;
        done->pos = v->pos;
        done->frac = v->frac;
    }
    return s;
}

JUNGLE_AUDIO_CODE void jungle_render(int32_t *out, unsigned frames)
{
    const uint8_t *data = src_data;
    uint32_t frames_bound = src_frames;
    uint8_t generation = src_generation;
    if (!data) voices[0].active = voices[1].active = 0;
    else if (generation != seen_generation) {
        for(unsigned k=0;k<2;k++)if(voices[k].active)voices[k].releasing=1;
    }
    seen_generation = generation;
    /* Rhythmer's sequencer supplies the exact per-sample tick mask. MIDI
     * Start/Continue/PLL already belong to that sequencer: do not run a second
     * transport/clock follower inside the break renderer. */
    unsigned playing = data && ctl_playing;
    view_playing = (uint8_t)playing;
    view_ext = 0;
    uint32_t increment = (uint32_t)ctl_bpm * 4U * JUNGLE_TICKS;
    if (playing != was_playing) {
        if (!ext) jungle_midi_out(playing ? 0xfaU : 0xfcU);
        run_ticks = 0;
        was_playing = (uint8_t)playing;
        for (unsigned i = 0; i < 2; ++i) if (voices[i].active) voices[i].releasing = 1;
        roll_now = 0;
        view_roll = -1;
        view_step = -1;
        if (playing) {
            rng ^= ctl_seed * 2654435761U;
            if (!rng) rng = 1;
            bar_tick = six_start_tick;six_start_tick=0;
            pattern_ready = 0;
            if(bar_tick)generate();
            tick_acc = TICK_THRESHOLD - increment;
        }
    }
    view_rate = increment;
    uint16_t shot = ctl_shot;
    if (shot != seen_shot && data) {
        seen_shot = shot;
        if (playing) shot_pending = (int8_t)(shot & 15U);
        else {
            tick_late = 0;
            trigger(shot & 15U, 0, FULL, 0, FULL, 0);
            last_slice = (uint8_t)(shot & 15U);
        }
    }
    if(six_seq_release){
        if(!ctl_roll&&!six_seq_roll){roll_now=0;view_roll=-1;for(unsigned k=0;k<2;k++)voices[k].releasing=1;}
        six_seq_release=0;
    }
    if(six_seq_new&&data){
        six_seq_new=0;
        if(!ctl_roll){
            roll_now=six_seq_roll;roll_slice=last_slice;roll_pitch=last_pitch;
            roll_wait=roll_count=roll_elapsed=0;roll_gain=roll_tone=FULL;
            stretch_all=roll_now&&rolls[roll_now-1].kind==STRETCH_ALL;
            view_roll=(int8_t)(roll_now?roll_now-1:-1);
            if(stretch_all)trigger(last_slice,0,FULL,0,FULL,1);
        }
    }
    if(six_seq_hit>=0&&data){
        unsigned slice=(unsigned)six_seq_hit;six_seq_hit=-1;
        unsigned held=ctl_roll?ctl_roll:six_seq_roll;
        unsigned stretch=held&&rolls[held-1].kind==STRETCH_ALL;
        if(!held||stretch){
            if(!held){roll_now=0;view_roll=-1;stretch_all=0;}
            tick_late=0;trigger(slice,0,FULL,0,FULL,stretch);
        }
        last_slice=(uint8_t)slice;last_pitch=0;
    }
    /* Glide the cutoff a quarter of the way per block: no zipper steps. */
    unsigned filter = ctl_filter;
    int32_t filter_damp = ctl_filter_damp;
    unsigned filter_start = filter_was_open && filter != FILTER_OPEN;
    unsigned filter_fade_step = filter_start && frames ? 32768U / frames : 0;
    if (filter_start) filter_low = filter_band = 0;
    if (filter != FILTER_OPEN)
        filter_coefficient = filter_was_open ? (int32_t)filter_f[filter] :
            filter_coefficient + ((int32_t)filter_f[filter] - filter_coefficient) / 4;
    filter_was_open = filter == FILTER_OPEN;
    comb_fb += (ctl_comb_fb - comb_fb) / 4;
    comb_gain += (ctl_comb_gain - comb_gain) / 4;
    uint32_t comb_delay = ctl_comb_delay;
    /* Only exact digital silence can skip sample DSP. Advance transport,
     * pattern RNG and ring position normally; no tail threshold or fades. */
#ifndef JUNGLE_NO_IDLE_FASTPATH
    if(!voices[0].active&&!voices[1].active&&!comb_left&&!filter_low&&!filter_band&&
       !six_seq_gates&&!ctl_roll&&!six_seq_roll&&!roll_now&&shot_pending<0){
        for(unsigned i=0;i<frames;i++)if(playing&&i<32U&&((six_tick_mask>>i)&1U)){tick_late=0;on_tick();}
        comb_write=(comb_write+frames)&(COMB_SIZE-1);
        frame_count+=frames;
#ifdef JUNGLE_TRACE
        jungle_host_frame+=frames;
#endif
        return;
    }
#endif
    for (unsigned i = 0; i < frames; ++i) {
        /* SIX owns the only transport. At most one 192 PPQN tick per sample.
         * The caller supplies exactly 32 frames; no independent MIDI PLL. */
        if (playing && i < 32U && ((six_tick_mask >> i) & 1U)) {
            tick_late = 0;
            on_tick();
        }
        int32_t mix = 0;
        for (unsigned k = 0; k < 2; ++k)
            if (voices[k].active) mix += render_voice(&voices[k], voices[k].source, frames_bound);
        /* Comb. The line always runs, so raising the feedback starts clean. */
        int32_t y = mix;
        if(comb_fb)y += (int32_t)(((int64_t)comb[(comb_write - comb_delay) & (COMB_SIZE - 1)] * comb_fb) >> 15);
        y = y > (1 << 20) ? 1 << 20 : y < -(1 << 20) ? -(1 << 20) : y;
        if(y)comb_left=COMB_SIZE;else if(comb_left)comb_left--;
        comb[comb_write] = y;
        comb_write = (comb_write + 1U) & (COMB_SIZE - 1);
        mix = (int32_t)(((int64_t)y * comb_gain) >> 15);
        /* Half level inside the filter; 64-bit products, since feedback
         * and resonance can all lift the band state. */
        int32_t x = mix >> 1;
        /* OPEN is a true bypass. The track's separate filter/ENV/LFO still
         * runs downstream; six wide multiplies per frame here did no audible
         * work when this Amenity performance filter was open. */
        for (unsigned k = 0; filter != FILTER_OPEN && k < 2; ++k) {
            filter_low += (int32_t)(((int64_t)filter_coefficient * filter_band + 16384) >> 15);
            int32_t high = x - filter_low - (int32_t)(((int64_t)filter_damp * filter_band + 8192) >> 14);
            filter_band += (int32_t)(((int64_t)filter_coefficient * high + 16384) >> 15);
            if (k) x = filter < FILTER_OPEN ? filter_low : filter > FILTER_OPEN ? high : x;
        }
        /* Start a newly closed filter gently instead of using stale state.
         * First block fades from dry to the newly initialized filter. */
        if (filter_start) x = (mix >> 1) + (int32_t)(((int64_t)(x - (mix >> 1)) * ((i + 1U) * filter_fade_step)) >> 15);
        mix = x * 2;
        out[2 * i] += mix * 128;
        out[2 * i + 1] += mix * 128;
#ifdef JUNGLE_TRACE
        ++jungle_host_frame;
#endif
    }
    frame_count += frames;
}

};
}

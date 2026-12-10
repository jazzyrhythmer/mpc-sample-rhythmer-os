// SPDX-License-Identifier: AGPL-3.0-only
// Copyright (C) 2026 Kerem Kilic (Ellic Studio)
// A hosted plug-in that may draw its own screen (sdk/sample-plugin-sdk/include/sample_screen.h), as the rack's screen thread
// calls it (plugin/plugin_rack.h): CLAP plug-ins (plugin/clap_instance.h) and VST2 ones (plugin/vst2_instance.h) each
// hand their screen over in their own format's way. screenDraw(), screenInput() and screenControls() run only while
// no other non-audio call into the plug-in does: false, and nothing done, while one does (try again a tick later).
#pragma once
#include <array>
#include <atomic>
#include <cstdint>

struct sample_screen_frame;
struct sample_screen_input;

namespace rhythmer {

// Issue 99: the 16 pad colours a plug-in set with pads() (sample_screen_host_2_t, SAMPLE_SCREEN_VST2_PADS), from any
// thread; read by the MIDI thread for the pad lights. A read may mix two sets for a tick: the next one is whole.
struct ScreenPads {
    std::array<std::atomic<uint32_t>, 16> colours {};
    std::atomic<bool> on { false };
    void set(const uint32_t* c) {
        if (!c) { on.store(false, std::memory_order_release); return; }
        for (unsigned i = 0; i < 16; ++i) colours[i].store(c[i] & 0xffffffu, std::memory_order_relaxed);
        on.store(true, std::memory_order_release);
    }
    bool get(std::array<uint32_t, 16>& out) const {
        if (!on.load(std::memory_order_acquire)) return false;
        for (unsigned i = 0; i < 16; ++i) out[i] = colours[i].load(std::memory_order_relaxed);
        return true;
    }
};

class ScreenSource {
public:
    virtual ~ScreenSource() = default;
    virtual bool hasScreen() const = 0;
    virtual bool screenDraw(const sample_screen_frame& frame, bool& changed) = 0;
    virtual bool screenInput(const sample_screen_input& input, bool& used) = 0;
    // The parameters K1-K3 turn, as getParameters() numbers them, -1 none.
    virtual bool screenControls(std::array<int, 3>& indices) = 0;
    // It asked for a draw since the last call (any thread).
    virtual bool takeRedraw() = 0;
    // The printed buttons its page takes now, as it last told (SAMPLE_SCREEN_KEY_ bits; any thread). 0: none, as
    // for a plug-in that never tells (melodee.screen-host/1, the 32-bit bridge).
    virtual uint32_t screenKeys() const { return 0; }
    // Issue 99: the pads' colours it set last (pad 1 first, 0xRRGGBB, 0 dark); false while it leaves them to Rhythmer.
    virtual bool screenPads(std::array<uint32_t, 16>&) const { return false; }
    // Its next block should run although the rack let it sleep (plugin/idle_gate.h): it asked to be run (a screen
    // input its audio side takes; CLAP's request_process), or a value waits for it. Any thread.
    virtual bool wantsProcess() const = 0;
};

} // namespace rhythmer

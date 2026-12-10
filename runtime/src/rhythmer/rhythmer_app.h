// SPDX-License-Identifier: AGPL-3.0-only
// Copyright (C) 2026 Kerem Kilic (Ellic Studio)
#pragma once
#include "rhythmer/engine/engine_host.h"
#include "rhythmer/shell/input_route.h"
#include "rhythmer/shell/project_store.h"
#include "rhythmer/shell/card_warm.h"
#include "rhythmer/shell/sample_library.h"
#include "rhythmer/plugin/plugin_rack.h"
#include "rhythmer/shell/print_engine.h"
#include "rhythmer/shell/looper_jobs.h"
#include "rhythmer/shell/shell.h"
#include "rhythmer/shell/snapshot.h"
#include "rhythmer/ui/boot.h"
#include "rhythmer/ui/screensaver.h"
#include "rhythmer/web/web_app.h"
#include "drivers/platform.h"
#include "drivers/sd_update.h"
#include "drivers/usb_audio.h"
#include "runtime/app.h"
#include <array>
#include <atomic>
#include <cstdint>
#include <memory>
#include <mutex>
#include <vector>

// Rhythmer on sample-base (docs/RHYTHMER.md). This class only hands each
// runtime hook to its owner: the engine host renders, the shell takes the
// controls and lights, the pages draw a snapshot.
class RhythmerApp : public App {
public:
    RhythmerApp();
    void render(const AudioBlock& input, AudioBlock& output) override; // audio thread
    AudioFormat audio_format() const override { return {shell.audio_rate(), shell.audio_periods()}; } // any thread: Settings'
    void audio_opened(const AudioFormat& format) override;              // audio thread
    bool usb_host_active() const override { return shell.usb_port_is_host(); }
    ScreenMirrorMode screen_mirror() const override { auto mode = shell.screen_mirror(); if (usb_host_active()) mode.on = false; return mode; } // any thread: Settings' Screen Mirror
    FileSharing file_sharing() const override { return {shell.file_sharing() && !usb_host_active(), "RHYTHMER"}; } // any thread: Settings' File sharing
    const UsbStems* stems() const override { return &stem_block; }    // audio thread
    const AudioBlock* usb_mix() const override { return usb_full ? &usb_block : nullptr; } // audio thread: Settings' USB volume
    void surface(const SurfaceEvent& event) override;                   // MIDI thread
    void lights(SurfaceLights& lights, Clock::time_point now) override; // MIDI thread
    void midi(const MidiPortInfo& port, const MidiPacket& packet) override; // MIDI thread: external MIDI in (parity phase 9)
    void midi_lost() override;                                             // MIDI thread
    void midi_output(MidiOutput& out, Clock::time_point now) override;   // MIDI thread: MIDI out and the sync jack, timed
    void draw(juce::Graphics& g) override;                              // screen thread
    void service(Hardware& hardware) override;                          // service thread
    void jack(const JackEvent& event, Hardware& hardware) override;     // service thread
    std::string command(const std::string& action, const std::string& argument, Hardware&) override;
    std::string command_names() const override { return "rhythmer-press, rhythmer-midi, rhythmer-update, rhythmer-print, rhythmer-freeze, rhythmer-unfreeze, rhythmer-autosample, rhythmer-usb-input, rhythmer-usb-host"; }
    std::string status() const override;
    bool claims_wheel_push() const override { return true; }
    bool finished() const override { return shell.leaving() || power_off_failed.load(); }

private:
    uint32_t now_ms() const;
    void card_access(Hardware& hardware); // service thread: SD card access (parity phase 10b)
    Clock::time_point started = Clock::now();
    rhythmer::EngineHost host;
    UsbStems stem_block {}; // audio thread: each track's mono stem for USB-C
    AudioBlock usb_block {}; // audio thread: the main mix for USB-C at full main volume
    bool usb_full = false;   // audio thread: usb_block written this block
    rhythmer::Shell shell;
    rhythmer::SampleLibrary library; // service thread: files on the card
    rhythmer::ProjectStore store;    // service thread: projects on the card
    rhythmer::InputRoute input_route; // service thread: Input Config's source on the hardware, USB-C in, the speaker
    // While the USB-C port is a USB host, what the computer would record goes to the audio device on it instead
    // (base's UsbAudioOutput on "host"): started and stopped on the service thread, fed by the audio thread.
    UsbAudioOutput host_out;
    std::atomic<bool> host_out_live {false};
    std::atomic<float> host_out_peak {0.0f}; // audio thread: the loudest sample sent to the device since the screen looked
    std::array<int32_t, audio_frames * audio_channels> host_out_block {}; // audio thread: the block at OUT LEVEL
    // Service thread: the USB audio devices on the port (looked at every second while it is a host), the one opened
    // ("host:<card id>"; "" none) for USB in (InputRoute) and for host_out (only when it plays).
    std::vector<UsbHostCard> host_cards;
    uint32_t host_cards_at = 0;
    bool host_was = false;
    std::string host_target, host_out_target;
    void follow_usb_host(uint32_t now); // service thread
    unsigned usb_cards_seen = 0; // MIDI thread: the machine.usb_cards_serial last handed to the shell
    rhythmer::PluginRack plugins;     // its own thread: the plug-ins the project uses (freed before the engine host)
    rhythmer::PrintEngine printer;    // its own thread: prints (freeze plan F2a), stopped before the rack and library go
    // System (round 2): how the machine is doing, read on the service thread (each core every half second, the
    // card every five) and copied into the snapshot by the screen thread.
    struct MachineReadings {
        std::array<std::atomic<uint8_t>, 8> core_load {};
        std::atomic<uint8_t> cores {0}, plugins {0};
        std::atomic<float> plugins_load {0};
        std::atomic<bool> card {false};
        std::atomic<uint64_t> card_free {0}, card_total {0};
        std::atomic<unsigned> usb_devices {0};
        std::mutex usb_lock; std::string usb_device; // the first device's name; the lock is never the audio thread's
        std::vector<std::string> usb_cards;          // the USB audio devices' names (under usb_lock)
        std::atomic<unsigned> usb_cards_serial {0};  // counts changes to usb_cards
        std::atomic<unsigned> usb_card_rate {0};
        std::atomic<bool> usb_card_in {false}, usb_card_out {false};
    } machine;
    std::vector<CpuTimes> cpu_before; // service thread: the last reading of each core
    uint32_t machine_at = 0, card_at = 0, usb_at = 0; // service thread: when they were read
    void read_machine(Hardware& hardware); // service thread
    // Roadmap P2: whether the render threads keep to cores 1-3 and the rest to core 0 unless $RHYTHMER_RENDER_THREADS
    // says otherwise (measured on the MPC, docs/ROADMAP.md); and the service thread's sweep that keeps the rest there.
    static constexpr bool render_pinned_default = false;
    void keep_rest_off();
    uint32_t pinned_at = 0; // service thread: the last sweep
    // Roadmap P2: at each dropout the busiest track then (0 none, else 1-16) and its share of a block, for status.
    unsigned xruns_seen = 0; // service thread
    std::atomic<unsigned> dropout_track {0}, dropout_load {0}; // tenths of a percent
    void note_dropout();     // service thread
    std::unique_ptr<rhythmer::Snapshot> frame; // screen thread
    rhythmer::ui::BootAnimation boot;          // screen thread: the logo, then the app
    std::atomic<bool> boot_skip {false};      // a button or pad pressed: the boot animation fades out now
    rhythmer::ui::Screensaver saver;           // screen thread: Settings' Screensaver (shell/screensaver.h)
    std::atomic<bool> saver_shows {false};    // the saver covers the screen: the service thread dims the backlight
    std::atomic<uint32_t> touched {0};        // now_ms() of the last control, remote press or MIDI note: the saver waits
    uint64_t power_presses = 0;               // service thread
    // `rhythmer-press [shift+]BUTTON|wheel+N|wheel-N|padN`: the service thread
    // queues, the MIDI thread acts it out as if by hand.
    struct Remote { uint8_t kind = 0, index = 0; int8_t delta = 0; }; // kind 0 button (index | 0x80 Shift), 1 wheel, 2 pad (delta: held button + 1), 3 pot (index | 0x80 Shift, delta: 0..127), 4 hold (delta 1) or release a button, 5 the same for a pad
    MidiQueue<16, Remote> presses;
    // `rhythmer-midi [usb] HEX...`: one message as if it came in on the External (or USB) port, for checks without a cable.
    struct RemoteMidi { bool usb = false; MidiPacket packet; };
    MidiQueue<16, RemoteMidi> remote_midi;
    MidiQueue<16, rhythmer::LooperAsk> remote_looper; // `rhythmer-looper`, parsed on arrival, done on the MIDI thread
    // `rhythmer-print TRACK [PATTERNS|all] [pre|post] [loop|ring|cut]`, `status`, `cancel`; `rhythmer-freeze` with the
    // same words (freeze plan F2b; alone or `status`: what is frozen now) and `rhythmer-unfreeze TRACK`: parsed on
    // arrival, asked on the MIDI thread.
    MidiQueue<4, rhythmer::Context::PrintAsk> remote_print;
    MidiQueue<2, std::array<char, 40>> remote_stems; // `rhythmer-stems NAME`: STEMS from Song's export, as B2 there
    std::atomic<bool> panic_asked {false}; // `rhythmer-midi panic`
    std::atomic<uint8_t> usb_host_done {0}; // UsbHost::Answer of the last USB HOST switch, for the MIDI thread
    bool power_known = false;
    bool power_off_asked = false;             // service thread: systemd asked to turn the MPC off
    std::atomic<bool> power_off_failed {false}; // it could not be asked (or this is not the MPC): leave for the stock app
    rhythmer::CardNote card_note = rhythmer::CardNote::None; // service thread: why the last lend did not start
    uint64_t card_returns = 0;
    // The card's folders read ahead of the kernel's driver (shell/card_warm.h): once when the card is found and again
    // when it comes back from being lent. Projects, samples and so the plug-ins wait for it, a few seconds at most.
    rhythmer::CardWarm card_warm;
    std::string card_warmed;  // service thread: the card it was last begun for ("" none)
    uint32_t card_warm_at = 0, card_looked_at = 0; // when it was begun, and when the mounts were last read (ms)
    static constexpr uint32_t card_warm_patience_ms = 5000;
    unsigned card_loads_seen = 0; // service thread: the project loads asked for when it was last begun
    bool warm_card(Hardware& hardware); // service thread: begins it when due; true while the card's readers should wait
    // Updates from the card (shell/update.h, base drivers/sd_update.h): service thread only.
    void card_update(Hardware& hardware);
    bool update_ready();                       // sd-update.sh is next to the binary and the key file is written
    sd_update::Setup update_setup;
    bool update_setup_tried = false;
    bool update_installing = false;            // an install started by this app is running
    bool update_settled = false;               // the status of an earlier install has been read
    bool update_rescan = false;                // `rhythmer-update`: check again now
    std::string update_card, update_zip, update_version; // folder checked, zip offered, its version
    std::string update_override;               // `rhythmer-update DIR`: folder to check instead of the card
    uint64_t update_returns = ~0ull;           // CardShareStatus::returns at the last check
    std::vector<std::string> update_skip;      // zips skipped (LATER or failed) until the card is returned
    uint32_t update_looked_at = 0, update_polled = 0, update_started = 0; // ms
    std::atomic<bool> update_offered {false};  // for status
    std::string update_note;                   // notice held until the boot animation has ended
    uint64_t update_scans = 0;                 // card checks done, for the web page
    std::string update_declined;               // the zip LATER was pressed on, no longer shown as asked on the web page
    unsigned screen_applied = 0; // the brightness % last set; 0: never touched (the runtime restores it on leaving)
    bool screen_dimmed = false;  // service thread: the backlight down for the screensaver
    long screen_lit = -1;        // the backlight step when it went down, for Settings that leave it as the MPC had it
    // The web page (web/web_app.h), on its own thread; the service thread tells it about the card and updates.
    void web_service(Hardware& hardware);
    std::string web_card;                      // service thread: the card's top folder while home
    uint32_t web_card_at = 0, web_tried_at = 0; // ms: the card last looked up, the port last tried
    bool web_running = false;
    rhythmer::web::WebApp web;                  // last: its thread stops first
};

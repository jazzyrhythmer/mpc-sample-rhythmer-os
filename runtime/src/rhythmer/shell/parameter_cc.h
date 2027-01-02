// SPDX-License-Identifier: AGPL-3.0-only
#pragma once
#include "rhythmer/model/limits.h"
#include <array>
#include <cstdint>
#include <string>
#include <string_view>
#include <sstream>

namespace rhythmer {

// Absolute CCs: the six contextual hardware knob jobs and a selected track's level/pan.
// Zero means unmapped; otherwise store the channel (1..16) and CC (0..127) together.
constexpr unsigned parameter_cc_count = 8;
constexpr bool parameter_cc_allowed(unsigned cc) {
    // Do not steal bank select, mod wheel, data entry, pedal, NRPN/RPN or channel mode messages.
    return cc < 120 && cc != 0 && cc != 1 && cc != 4 && cc != 6 &&
        cc != 32 && cc != 38 && cc != 64 && !(cc >= 96 && cc <= 101);
}
constexpr bool parameter_cc_key_valid(unsigned key) {
    return key / 128 >= 1 && key / 128 <= 16 && parameter_cc_allowed(key % 128);
}
// A named target is relative to the selected track. Plugin parameters are actual indices
// (never the current page row) and guarded by plugin file/ID and parameter name identities.
enum class FixedCcKind : uint8_t {
    None, Engine, Effect, InstrumentPlugin, EffectPlugin, // v1: selected-track-relative; keep serialized numbers
    LockedEngine, LockedEffect, LockedInstrumentPlugin, LockedEffectPlugin,
    LockedLevel, LockedPan, LockedSend, LockedBusReturn, LockedCompressor
};
// Track, bus A-D and master chain numbers are 0..(track_count + bus_count).
// Encode a named slot in the existing uint8_t slot field: no ABI or settings storage growth.
constexpr unsigned locked_parameter_chains = track_count + bus_count + 1;
static_assert(locked_parameter_chains * max_slots <= 256, "locked CC chain and slot must fit");
constexpr unsigned locked_cc_slot(unsigned chain, unsigned slot) { return chain * max_slots + slot; }
constexpr unsigned locked_cc_chain(unsigned encoded) { return encoded / max_slots; }
constexpr unsigned locked_cc_effect_slot(unsigned encoded) { return encoded % max_slots; }
struct FixedCcTarget {
    FixedCcKind kind = FixedCcKind::None;
    uint8_t slot = 0; // v1 effect slot, or v2 absolute track / bus / encoded chain+slot
    uint16_t parameter = 0;
    uint64_t identity = 0, name = 0;
    bool locked() const { return kind >= FixedCcKind::LockedEngine && kind <= FixedCcKind::LockedCompressor; }
    bool valid() const {
        switch (kind) {
        case FixedCcKind::Engine: return slot == 0 && parameter < max_params && identity > 0 && identity < 11 && identity != 7 && identity != 8;
        case FixedCcKind::Effect: return slot < max_slots && parameter < 6 && identity > 0 && identity < plugin_effect_kind;
        case FixedCcKind::InstrumentPlugin: return slot == 0 && parameter < 0x4000 && identity && name;
        case FixedCcKind::EffectPlugin: return slot < max_slots && parameter < 0x4000 && identity && name;
        case FixedCcKind::LockedEngine: return slot < track_count && parameter < max_params && identity > 0 && identity < 11 && identity != 7 && identity != 8;
        case FixedCcKind::LockedEffect: return locked_cc_chain(slot) < locked_parameter_chains && parameter < 6 && identity > 0 && identity < plugin_effect_kind;
        case FixedCcKind::LockedInstrumentPlugin: return slot < track_count && parameter < 0x4000 && identity && name;
        case FixedCcKind::LockedEffectPlugin: return locked_cc_chain(slot) < locked_parameter_chains && parameter < 0x4000 && identity && name;
        case FixedCcKind::LockedLevel: case FixedCcKind::LockedPan:
            return slot < track_count && !parameter && !identity && !name;
        case FixedCcKind::LockedSend: return slot < track_count && parameter < bus_count && !identity && !name;
        case FixedCcKind::LockedBusReturn: return slot < bus_count && !parameter && !identity && !name;
        case FixedCcKind::LockedCompressor: return slot == 0 && parameter < 4 && !identity && !name;
        default: return false;
        }
    }
};
inline uint64_t parameter_cc_hash(std::string_view text, uint64_t seed = 14695981039346656037ull) {
    for (unsigned char c : text) { seed ^= c; seed *= 1099511628211ull; }
    return seed ? seed : 1;
}
struct FixedCcMapping {
    uint16_t key = 0;
    FixedCcTarget target {};
};
struct ParameterCcMap {
    std::array<uint16_t, parameter_cc_count> keys {};
    std::array<FixedCcMapping, 16> fixed {};
    void forget_key(unsigned key) {
        if (!key) return;
        for (auto& k : keys) if (k == key) k = 0;
        for (auto& m : fixed) if (m.key == key) m = {};
    }
    int find_fixed(unsigned channel, unsigned cc) const {
        if (channel < 1 || channel > 16 || !parameter_cc_allowed(cc)) return -1;
        const unsigned key = channel * 128 + cc;
        for (unsigned n = 0; n < fixed.size(); ++n) if (fixed[n].key == key) return int(n);
        return -1;
    }
    unsigned fixed_count() const {
        unsigned n = 0;
        for (const auto& m : fixed) if (m.key) ++n;
        return n;
    }
    unsigned count() const {
        unsigned n = fixed_count();
        for (auto k : keys) if (k) ++n;
        return n;
    }
    void clear() { *this = {}; }
    bool set_fixed(unsigned key, const FixedCcTarget& target) {
        if (!parameter_cc_key_valid(key) || !target.valid()) return false;
        unsigned n = 0;
        while (n < fixed.size() && fixed[n].key && fixed[n].key != key) ++n;
        if (n == fixed.size()) return false;
        forget_key(key);
        fixed[n] = {uint16_t(key), target};
        return true;
    }
    bool learn_fixed(unsigned channel, unsigned cc, const FixedCcTarget& target) {
        return channel >= 1 && channel <= 16 && parameter_cc_allowed(cc) && set_fixed(channel * 128 + cc, target);
    }
    template<class Out> void write_fixed(Out& out) const {
        for (const auto& m : fixed) if (m.key)
            out << "fixed_parameter_cc=" << m.key << ',' << unsigned(m.target.kind) << ',' << unsigned(m.target.slot)
                << ',' << m.target.parameter << ',' << m.target.identity << ',' << m.target.name << '\n';
    }
    void read_fixed(const std::string& line) {
        if (line.empty() || line.size() > 80 || line.find_first_not_of("0123456789,") != std::string::npos) return;
        std::istringstream in(line);
        unsigned key, kind, slot, parameter;
        uint64_t identity, name;
        char a,b,c,d,e;
        if (!(in >> key >> a >> kind >> b >> slot >> c >> parameter >> d >> identity >> e >> name) ||
            a != ',' || b != ',' || c != ',' || d != ',' || e != ',' || in.peek() != std::char_traits<char>::eof() ||
            kind > unsigned(FixedCcKind::LockedCompressor) || slot > 255 || parameter > 65535) return;
        set_fixed(key, {FixedCcKind(kind), uint8_t(slot), uint16_t(parameter), identity, name});
    }
    bool set(unsigned slot, unsigned key) {
        if (slot >= keys.size() || (key && !parameter_cc_key_valid(key))) return false;
        // A knob controls only one job. Learning it on another row moves that assignment.
        if (key) forget_key(key);
        keys[slot] = uint16_t(key);
        return true;
    }
    bool learn(unsigned slot, unsigned channel, unsigned cc) {
        return channel >= 1 && channel <= 16 && parameter_cc_allowed(cc) && set(slot, channel * 128 + cc);
    }
    int find(unsigned channel, unsigned cc) const {
        if (channel < 1 || channel > 16 || !parameter_cc_allowed(cc)) return -1;
        const unsigned key = channel * 128 + cc;
        for (unsigned i = 0; i < keys.size(); ++i) if (keys[i] == key) return int(i);
        return -1;
    }
    std::string text(unsigned slot) const {
        const unsigned key = slot < keys.size() ? keys[slot] : 0;
        if (!key) return "Off";
        return "Ch " + std::to_string(key / 128) + " CC " + std::to_string(key % 128);
    }
};
} // namespace rhythmer

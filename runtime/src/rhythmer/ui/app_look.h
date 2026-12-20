// SPDX-License-Identifier: AGPL-3.0-only
// Copyright (C) 2026 Kerem Kilic (Ellic Studio)
#pragma once
#include "rhythmer/ui/chrome.h"
#include "rhythmer/ui/knobs.h"
#include "rhythmer/ui/widgets.h"
#include <array>

namespace rhythmer { struct Snapshot; }

// An app built from Rhythmer's code with a screen frame of its own (sample-purist's Purist) sets these once, before
// anything is drawn: each one set draws that piece in place of Rhythmer's, on every page. Rhythmer sets none.
namespace rhythmer::ui {

struct AppLook {
    void (*soft_keys)(Paint&, const SoftKeys&) = nullptr;                   // the B1-B3 row
    void (*header)(Paint&, const Header&) = nullptr;                        // the row under it
    void (*knob_strip)(Paint&, const std::array<KnobCard, 3>&) = nullptr;   // the K1-K3 cards
    void (*confirm_sheet)(Paint&, const ConfirmSheet&) = nullptr;           // a question before a loss
    bool (*name_sheet)(Paint&, const rhythmer::Snapshot&) = nullptr;         // the Name sheet, where it returns true
};

inline AppLook& app_look() {
    static AppLook look;
    return look;
}
// Rhythmer's own key row, with its marks: false in an app that draws the row itself.
inline bool own_marks() { return !app_look().soft_keys; }

} // namespace rhythmer::ui

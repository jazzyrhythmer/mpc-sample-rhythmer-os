// SPDX-License-Identifier: AGPL-3.0-only
// Copyright (C) 2026 Kerem Kilic (Ellic Studio)
// Rhythmer entry point: the sample-base runtime (base/src/runtime/) hosting
// RhythmerApp, plus Rhythmer's own tools (--self-test, previews, sound check).
#include "runtime/app.h"
#include "runtime/control_socket.h"
#include "runtime/inventory.h"
#include "runtime/options.h"
#include "runtime/run_app.h"
#include "rhythmer/engine/stock_spring_ir.h"
#include "rhythmer/rhythmer_app.h"
#include "rhythmer/schwung/mpc_device.h"
#include "rhythmer/schwung/private_view.h"
#include "rhythmer/tools.h"
#include <sys/stat.h>
#include <exception>
#include <iostream>
#include <memory>
#include <stdexcept>
#include <string>

int main(int argc, char** argv) {
    umask(0077);
    // Spring Reverb's spring, read from the stock app on this MPC (no Akai data ships with Rhythmer).
    if (!rhythmer::stock::load_spring_ir())
        std::cerr << "rhythmer: no stock app 1.4.0.8 at " << rhythmer::stock::stock_app_path
                  << ": Spring Reverb runs without its spring\n";
    try {
        if (auto code = rhythmer::run_tool(argc, argv)) return *code;
        auto options = parse_options(argc, argv, "rhythmer");
        switch (options.mode) {
        case Options::Mode::Run: {
            if (options.app != "rhythmer") throw std::runtime_error("This build runs only Rhythmer, not " + options.app);
            // Schwung's modules from the card (schwung/mpc_device.h): their paths rewritten to a folder in RAM that
            // leads to the card, /data/UserData refused to them (schwung/data_guard.h), and a mount namespace of
            // Rhythmer's own, made before its first thread, for their name servers alone. Only the MPC's build carries
            // them; a product that gave its own device (rhythmer-move) keeps it.
            if (schwung::use_mpc()) {
                std::string why;
                if (!schwung::enter_own_namespace(why))
                    std::cerr << "rhythmer: no name servers of the shared internet for Schwung's modules: " << why << '\n';
            }
            auto app = std::make_unique<RhythmerApp>(); // Large: keep it off the stack.
            return run_app(*app, options);
        }
        case Options::Mode::Control: return send_control_command(options.runtime, options.command);
        case Options::Mode::ControlStream: return stream_control_commands(options.runtime);
        case Options::Mode::Hardware: return print_hardware();
        }
    } catch (const std::exception& error) {
        std::cerr << "rhythmer: " << error.what() << '\n';
    }
    return 1;
}

#include "app.h"
#include <iostream>
#include <cstring>

static void print_help() {
    std::cout << "Terminal Typing Speed Test — C++ Edition v1.0.0\n\n"
              << "Usage: typingtest [options]\n\n"
              << "Options:\n"
              << "  -h, --help     Show this help message\n"
              << "  -v, --version  Show version info\n"
              << "  --reset        Reset all settings and history\n\n"
              << "In-app controls:\n"
              << "  Arrow keys / j,k  Navigate menus\n"
              << "  Enter              Select menu item\n"
              << "  Ctrl+R             Restart test\n"
              << "  Ctrl+Q / Esc       Quit / Back\n"
              << "  Tab                Insert spaces (configurable)\n\n"
              << "Configuration and history are stored in ~/.typingtest/\n";
}

static void print_version() {
    std::cout << "typingtest v1.0.0\n"
              << "Terminal Typing Speed Test — C++ Edition\n"
              << "Built with ncurses\n";
}

static void reset_data() {
    Config cfg;
    cfg.init_paths();

    std::remove(cfg.config_path.c_str());
    std::remove(cfg.history_path.c_str());

    std::cout << "Settings and history have been reset.\n";
}

int main(int argc, char* argv[]) {
    for (int i = 1; i < argc; i++) {
        if (std::strcmp(argv[i], "-h") == 0 || std::strcmp(argv[i], "--help") == 0) {
            print_help();
            return 0;
        }
        if (std::strcmp(argv[i], "-v") == 0 || std::strcmp(argv[i], "--version") == 0) {
            print_version();
            return 0;
        }
        if (std::strcmp(argv[i], "--reset") == 0) {
            reset_data();
            return 0;
        }
        std::cerr << "Unknown option: " << argv[i] << "\n";
        std::cerr << "Try 'typingtest --help' for usage.\n";
        return 1;
    }

    App app;
    return app.run();
}

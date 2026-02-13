#include "config.h"
#include <fstream>
#include <sstream>
#include <cstdlib>
#include <sys/stat.h>
#include <sys/types.h>

void Config::init_paths() {
    const char* home = std::getenv("HOME");
    if (!home) home = "/tmp";

    data_dir     = std::string(home) + "/.typingtest";
    config_path  = data_dir + "/config.txt";
    history_path = data_dir + "/history.csv";

    // Create data directory if it doesn't exist
    mkdir(data_dir.c_str(), 0755);
}

void Config::load() {
    init_paths();

    std::ifstream file(config_path);
    if (!file.is_open()) return;

    std::string line;
    std::map<std::string, std::string> kv;

    while (std::getline(file, line)) {
        if (line.empty() || line[0] == '#') continue;
        auto eq = line.find('=');
        if (eq == std::string::npos) continue;
        std::string key   = line.substr(0, eq);
        std::string value = line.substr(eq + 1);
        kv[key] = value;
    }

    if (kv.count("language"))          language          = static_cast<Language>(std::stoi(kv["language"]));
    if (kv.count("category"))          category          = static_cast<SnippetCategory>(std::stoi(kv["category"]));
    if (kv.count("difficulty"))        difficulty        = static_cast<Difficulty>(std::stoi(kv["difficulty"]));
    if (kv.count("theme"))             theme             = static_cast<ColorTheme>(std::stoi(kv["theme"]));
    if (kv.count("show_line_numbers")) show_line_numbers = kv["show_line_numbers"] == "1";
    if (kv.count("sound_on_error"))    sound_on_error    = kv["sound_on_error"] == "1";
    if (kv.count("show_live_wpm"))     show_live_wpm     = kv["show_live_wpm"] == "1";
    if (kv.count("tab_width"))         tab_width         = std::stoi(kv["tab_width"]);
}

void Config::save() const {
    std::ofstream file(config_path);
    if (!file.is_open()) return;

    file << "# Typing Speed Test Configuration\n";
    file << "language="           << static_cast<int>(language) << "\n";
    file << "category="           << static_cast<int>(category) << "\n";
    file << "difficulty="         << static_cast<int>(difficulty) << "\n";
    file << "theme="              << static_cast<int>(theme) << "\n";
    file << "show_line_numbers="  << (show_line_numbers ? "1" : "0") << "\n";
    file << "sound_on_error="     << (sound_on_error ? "1" : "0") << "\n";
    file << "show_live_wpm="      << (show_live_wpm ? "1" : "0") << "\n";
    file << "tab_width="          << tab_width << "\n";
}

std::string Config::language_name(Language l) {
    switch (l) {
        case Language::CPP:        return "C++";
        case Language::RUST:       return "Rust";
        case Language::PYTHON:     return "Python";
        case Language::JAVASCRIPT: return "JavaScript";
        case Language::JAVA:       return "Java";
    }
    return "Unknown";
}

std::string Config::category_name(SnippetCategory c) {
    switch (c) {
        case SnippetCategory::BASICS:     return "Basics";
        case SnippetCategory::OOP:        return "OOP";
        case SnippetCategory::STDLIB:     return "Std Library";
        case SnippetCategory::MODERN:     return "Modern";
        case SnippetCategory::ALGORITHMS: return "Algorithms";
        case SnippetCategory::ALL:        return "All";
    }
    return "Unknown";
}

std::string Config::difficulty_name(Difficulty d) {
    switch (d) {
        case Difficulty::SHORT:  return "Short";
        case Difficulty::MEDIUM: return "Medium";
        case Difficulty::LONG:   return "Long";
        case Difficulty::ANY:    return "Any";
    }
    return "Unknown";
}

std::string Config::theme_name(ColorTheme t) {
    switch (t) {
        case ColorTheme::DEFAULT:    return "Default";
        case ColorTheme::SOLARIZED:  return "Solarized";
        case ColorTheme::MONOKAI:    return "Monokai";
        case ColorTheme::DRACULA:    return "Dracula";
    }
    return "Unknown";
}

Language Config::next_language(Language l) {
    int v = (static_cast<int>(l) + 1) % 5;
    return static_cast<Language>(v);
}

SnippetCategory Config::next_category(SnippetCategory c) {
    int v = (static_cast<int>(c) + 1) % 6;
    return static_cast<SnippetCategory>(v);
}

Difficulty Config::next_difficulty(Difficulty d) {
    int v = (static_cast<int>(d) + 1) % 4;
    return static_cast<Difficulty>(v);
}

ColorTheme Config::next_theme(ColorTheme t) {
    int v = (static_cast<int>(t) + 1) % 4;
    return static_cast<ColorTheme>(v);
}

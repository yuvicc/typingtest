#pragma once
#include <string>
#include <map>

enum class Language {
    CPP,
    RUST,
    PYTHON,
    JAVASCRIPT,
    JAVA,
};

enum class SnippetCategory {
    BASICS,
    OOP,
    STDLIB,
    MODERN,
    ALGORITHMS,
    ALL,
};

enum class Difficulty {
    SHORT,
    MEDIUM,
    LONG,
    ANY,
};

enum class ColorTheme {
    DEFAULT,
    SOLARIZED,
    MONOKAI,
    DRACULA,
};

struct Config {
    Language         language = Language::CPP;
    SnippetCategory category = SnippetCategory::ALL;
    Difficulty      difficulty = Difficulty::ANY;
    ColorTheme      theme = ColorTheme::DEFAULT;
    bool            show_line_numbers = true;
    bool            sound_on_error = true;
    bool            show_live_wpm = true;
    int             tab_width = 4;

    std::string     data_dir;
    std::string     config_path;
    std::string     history_path;

    void init_paths();
    void load();
    void save() const;

    static std::string language_name(Language l);
    static std::string category_name(SnippetCategory c);
    static std::string difficulty_name(Difficulty d);
    static std::string theme_name(ColorTheme t);

    static Language        next_language(Language l);
    static SnippetCategory next_category(SnippetCategory c);
    static Difficulty      next_difficulty(Difficulty d);
    static ColorTheme      next_theme(ColorTheme t);
};

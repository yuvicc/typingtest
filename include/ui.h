#pragma once
#include "typing_test.h"
#include "history.h"
#include "config.h"
#include <ncurses.h>
#include <string>
#include <vector>

enum ColorID {
    COL_DEFAULT  = 1,
    COL_CORRECT  = 2,
    COL_WRONG    = 3,
    COL_CURSOR   = 4,
    COL_HEADER   = 5,
    COL_DIM      = 6,
    COL_YELLOW   = 7,
    COL_GOOD     = 8,
    COL_GREAT    = 9,
    COL_BOX      = 10,
    COL_MENU_SEL = 11,
    COL_MENU_NRM = 12,
    COL_ACCENT   = 13,
};

class UI {
public:
    UI();
    ~UI();

    void init();
    void shutdown();
    void apply_theme(ColorTheme theme);

    int rows() const;
    int cols() const;
    bool too_small() const;

    int get_key();

    void clear();
    void refresh();
    void safe_print(int y, int x, const std::string& text, int attr = 0);
    void draw_box(int y, int x, int h, int w, int color_pair);
    void fill_rect(int y, int x, int h, int w, char ch = ' ', int attr = 0);

    void draw_main_menu(int selected, const Config& cfg);

    void draw_test_header(const TypingTest& test, const Config& cfg);
    void draw_stats_bar(const TypingTest& test, int y);
    void draw_snippet(TypingTest& test, int start_y, const Config& cfg);
    void draw_test_footer(const TypingTest& test);
    void draw_results_overlay(const TypingTest& test);

    void draw_history(const History& history, int scroll_pos);

    void draw_settings(const Config& cfg, int selected);

    void draw_too_small();

    void draw_centered(int y, const std::string& text, int attr = 0);

    void draw_logo(int y);

private:
    bool initialized_ = false;
};

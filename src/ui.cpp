#include "ui.h"
#include <algorithm>
#include <cstring>
#include <cstdio>

UI::UI() {}
UI::~UI() { shutdown(); }

void UI::init() {
    if (initialized_) return;

    initscr();
    cbreak();
    noecho();
    keypad(stdscr, TRUE);
    curs_set(0);
    timeout(50);
    mousemask(0, nullptr);

    start_color();
    use_default_colors();

    apply_theme(ColorTheme::DEFAULT);
    initialized_ = true;
}

void UI::shutdown() {
    if (!initialized_) return;
    endwin();
    initialized_ = false;
}

void UI::apply_theme(ColorTheme theme) {
    switch (theme) {
    case ColorTheme::SOLARIZED:
        init_pair(COL_DEFAULT,  COLOR_WHITE,   -1);
        init_pair(COL_CORRECT,  COLOR_GREEN,   -1);
        init_pair(COL_WRONG,    COLOR_RED,     -1);
        init_pair(COL_CURSOR,   COLOR_BLACK,   COLOR_CYAN);
        init_pair(COL_HEADER,   COLOR_CYAN,    -1);
        init_pair(COL_DIM,      COLOR_WHITE,   -1);
        init_pair(COL_YELLOW,   COLOR_YELLOW,  -1);
        init_pair(COL_GOOD,     COLOR_YELLOW,  -1);
        init_pair(COL_GREAT,    COLOR_GREEN,   -1);
        init_pair(COL_BOX,      COLOR_CYAN,    -1);
        init_pair(COL_MENU_SEL, COLOR_BLACK,   COLOR_CYAN);
        init_pair(COL_MENU_NRM, COLOR_WHITE,   -1);
        init_pair(COL_ACCENT,   COLOR_MAGENTA, -1);
        break;

    case ColorTheme::MONOKAI:
        init_pair(COL_DEFAULT,  COLOR_WHITE,   -1);
        init_pair(COL_CORRECT,  COLOR_GREEN,   -1);
        init_pair(COL_WRONG,    COLOR_RED,     -1);
        init_pair(COL_CURSOR,   COLOR_BLACK,   COLOR_YELLOW);
        init_pair(COL_HEADER,   COLOR_MAGENTA, -1);
        init_pair(COL_DIM,      COLOR_WHITE,   -1);
        init_pair(COL_YELLOW,   COLOR_YELLOW,  -1);
        init_pair(COL_GOOD,     COLOR_YELLOW,  -1);
        init_pair(COL_GREAT,    COLOR_GREEN,   -1);
        init_pair(COL_BOX,      COLOR_MAGENTA, -1);
        init_pair(COL_MENU_SEL, COLOR_BLACK,   COLOR_MAGENTA);
        init_pair(COL_MENU_NRM, COLOR_WHITE,   -1);
        init_pair(COL_ACCENT,   COLOR_CYAN,    -1);
        break;

    case ColorTheme::DRACULA:
        init_pair(COL_DEFAULT,  COLOR_WHITE,   -1);
        init_pair(COL_CORRECT,  COLOR_GREEN,   -1);
        init_pair(COL_WRONG,    COLOR_RED,     -1);
        init_pair(COL_CURSOR,   COLOR_BLACK,   COLOR_GREEN);
        init_pair(COL_HEADER,   COLOR_MAGENTA, -1);
        init_pair(COL_DIM,      COLOR_WHITE,   -1);
        init_pair(COL_YELLOW,   COLOR_YELLOW,  -1);
        init_pair(COL_GOOD,     COLOR_YELLOW,  -1);
        init_pair(COL_GREAT,    COLOR_GREEN,   -1);
        init_pair(COL_BOX,      COLOR_MAGENTA, -1);
        init_pair(COL_MENU_SEL, COLOR_BLACK,   COLOR_GREEN);
        init_pair(COL_MENU_NRM, COLOR_WHITE,   -1);
        init_pair(COL_ACCENT,   COLOR_CYAN,    -1);
        break;

    default: // DEFAULT
        init_pair(COL_DEFAULT,  COLOR_WHITE,   -1);
        init_pair(COL_CORRECT,  COLOR_GREEN,   -1);
        init_pair(COL_WRONG,    COLOR_RED,     -1);
        init_pair(COL_CURSOR,   COLOR_BLACK,   COLOR_WHITE);
        init_pair(COL_HEADER,   COLOR_CYAN,    -1);
        init_pair(COL_DIM,      COLOR_WHITE,   -1);
        init_pair(COL_YELLOW,   COLOR_YELLOW,  -1);
        init_pair(COL_GOOD,     COLOR_YELLOW,  -1);
        init_pair(COL_GREAT,    COLOR_GREEN,   -1);
        init_pair(COL_BOX,      COLOR_CYAN,    -1);
        init_pair(COL_MENU_SEL, COLOR_BLACK,   COLOR_WHITE);
        init_pair(COL_MENU_NRM, COLOR_WHITE,   -1);
        init_pair(COL_ACCENT,   COLOR_YELLOW,  -1);
        break;
    }
}

int UI::rows() const { int r, c; getmaxyx(stdscr, r, c); (void)c; return r; }
int UI::cols() const { int r, c; getmaxyx(stdscr, r, c); (void)r; return c; }
bool UI::too_small() const { return rows() < 15 || cols() < 50; }
int UI::get_key() { return getch(); }
void UI::clear() { erase(); }
void UI::refresh() { ::refresh(); }

void UI::safe_print(int y, int x, const std::string& text, int attr) {
    int max_y = rows(), max_x = cols();
    if (y < 0 || y >= max_y || x >= max_x) return;
    int avail = max_x - x - 1;
    if (avail <= 0) return;
    attron(attr);
    mvaddnstr(y, x, text.c_str(), avail);
    attroff(attr);
}

void UI::draw_box(int y, int x, int h, int w, int color_pair) {
    int max_y = rows(), max_x = cols();
    int attr = COLOR_PAIR(color_pair);

    auto put = [&](int cy, int cx, chtype ch) {
        if (cy >= 0 && cy < max_y && cx >= 0 && cx < max_x) {
            if (cy == max_y - 1 && cx == max_x - 1) return;
            mvaddch(cy, cx, ch | attr);
        }
    };

    put(y, x, ACS_ULCORNER);
    put(y, x + w - 1, ACS_URCORNER);
    put(y + h - 1, x, ACS_LLCORNER);
    put(y + h - 1, x + w - 1, ACS_LRCORNER);

    for (int i = 1; i < w - 1; i++) {
        put(y, x + i, ACS_HLINE);
        put(y + h - 1, x + i, ACS_HLINE);
    }
    for (int i = 1; i < h - 1; i++) {
        put(y + i, x, ACS_VLINE);
        put(y + i, x + w - 1, ACS_VLINE);
    }
}

void UI::fill_rect(int y, int x, int h, int w, char ch, int attr) {
    for (int i = 0; i < h; i++) {
        safe_print(y + i, x, std::string(w, ch), attr);
    }
}

void UI::draw_centered(int y, const std::string& text, int attr) {
    int cx = std::max(0, (cols() - (int)text.size()) / 2);
    safe_print(y, cx, text, attr);
}

void UI::draw_too_small() {
    draw_centered(rows() / 2, "Terminal too small! Need 50x15+", COLOR_PAIR(COL_WRONG) | A_BOLD);
}

void UI::draw_logo(int y) {
    std::vector<std::string> logo = {
        R"(  _____            _               _____         _   )",
        R"( |_   _|   _ _ __ (_)_ __   __ _  |_   _|__  ___| |_ )",
        R"(   | || | | | '_ \| | '_ \ / _` |   | |/ _ \/ __| __|)",
        R"(   | || |_| | |_) | | | | | (_| |   | |  __/\__ \ |_ )",
        R"(   |_| \__, | .__/|_|_| |_|\__, |   |_|\___||___/\__|)",
        R"(       |___/|_|            |___/                      )",
    };

    for (int i = 0; i < (int)logo.size(); i++) {
        draw_centered(y + i, logo[i], COLOR_PAIR(COL_HEADER) | A_BOLD);
    }
}

void UI::draw_main_menu(int selected, const Config& cfg) {
    int mx = cols(), my = rows();

    // Logo
    draw_logo(1);

    // Subtitle
    draw_centered(8, Config::language_name(cfg.language) + " Edition", COLOR_PAIR(COL_ACCENT) | A_BOLD);
    draw_centered(9, "v1.0.0", COLOR_PAIR(COL_DIM) | A_DIM);

    // Separator
    std::string sep(std::min(50, mx - 4), '-');
    draw_centered(11, sep, COLOR_PAIR(COL_BOX) | A_DIM);

    // Menu items
    std::vector<std::string> items = {
        "  Start Typing Test  ",
        "  View History       ",
        "  Settings           ",
        "  Quit               ",
    };

    int menu_y = 13;
    for (int i = 0; i < (int)items.size(); i++) {
        int attr;
        std::string prefix;
        if (i == selected) {
            attr   = COLOR_PAIR(COL_MENU_SEL) | A_BOLD;
            prefix = " > ";
        } else {
            attr   = COLOR_PAIR(COL_MENU_NRM);
            prefix = "   ";
        }
        draw_centered(menu_y + i * 2, prefix + items[i], attr);
    }

    int info_y = menu_y + (int)items.size() * 2 + 1;
    draw_centered(info_y, sep, COLOR_PAIR(COL_BOX) | A_DIM);
    info_y++;

    std::string info = "Language: " + Config::language_name(cfg.language)
                     + "  |  Category: " + Config::category_name(cfg.category)
                     + "  |  Difficulty: " + Config::difficulty_name(cfg.difficulty)
                     + "  |  Theme: " + Config::theme_name(cfg.theme);
    draw_centered(info_y, info, COLOR_PAIR(COL_DIM) | A_DIM);

    // Navigation help
    draw_centered(my - 2, "Use arrow keys / j,k to navigate  |  Enter to select  |  q to quit",
                  COLOR_PAIR(COL_DIM) | A_DIM);
}

void UI::draw_test_header(const TypingTest& test, const Config& cfg) {
    int mx = cols();

    std::string title = " >> TYPING TEST -- " + test.snippet_title() + " ";
    int cx = std::max(0, (mx - (int)title.size()) / 2);
    safe_print(0, cx, title, COLOR_PAIR(COL_HEADER) | A_BOLD);

    std::string sep(std::max(0, mx - 2), '-');
    safe_print(1, 1, sep, COLOR_PAIR(COL_BOX) | A_DIM);
}

void UI::draw_stats_bar(const TypingTest& test, int y) {
    int mx = cols();
    double e    = test.elapsed();
    double w    = test.wpm();
    double rw   = test.raw_wpm();
    double acc  = test.accuracy();
    double prog = test.progress();

    int mins = (int)e / 60;
    int secs = (int)e % 60;
    char time_buf[16];
    snprintf(time_buf, sizeof(time_buf), "%d:%02d", mins, secs);

    int wpm_c = (w >= 60) ? COL_GREAT : (w >= 30) ? COL_GOOD : COL_DEFAULT;
    int acc_c = (acc >= 95) ? COL_GREAT : (acc >= 80) ? COL_GOOD : COL_WRONG;

    char wpm_buf[16], raw_buf[16], acc_buf[16];
    snprintf(wpm_buf, sizeof(wpm_buf), "%.0f", w);
    snprintf(raw_buf, sizeof(raw_buf), "%.0f", rw);
    snprintf(acc_buf, sizeof(acc_buf), "%.1f%%", acc);

    int col = 2;

    safe_print(y, col, "WPM ", COLOR_PAIR(COL_DIM) | A_DIM);
    col += 4;
    safe_print(y, col, wpm_buf, COLOR_PAIR(wpm_c) | A_BOLD);
    col += (int)strlen(wpm_buf) + 3;

    safe_print(y, col, "RAW ", COLOR_PAIR(COL_DIM) | A_DIM);
    col += 4;
    safe_print(y, col, raw_buf, COLOR_PAIR(COL_DIM));
    col += (int)strlen(raw_buf) + 3;

    safe_print(y, col, "ACC ", COLOR_PAIR(COL_DIM) | A_DIM);
    col += 4;
    safe_print(y, col, acc_buf, COLOR_PAIR(acc_c) | A_BOLD);
    col += (int)strlen(acc_buf) + 3;

    safe_print(y, col, "TIME ", COLOR_PAIR(COL_DIM) | A_DIM);
    col += 5;
    safe_print(y, col, time_buf, COLOR_PAIR(COL_YELLOW) | A_BOLD);
    col += (int)strlen(time_buf) + 3;

    // Progress bar
    safe_print(y, col, "PROG ", COLOR_PAIR(COL_DIM) | A_DIM);
    col += 5;
    int bar_w = std::max(8, mx - col - 10);
    int filled = (int)(bar_w * prog / 100.0);

    std::string bar = std::string(filled, '#') + std::string(bar_w - filled, '.');
    safe_print(y, col, bar, COLOR_PAIR(COL_HEADER));
    col += bar_w + 1;

    char pct_buf[8];
    snprintf(pct_buf, sizeof(pct_buf), "%.0f%%", prog);
    safe_print(y, col, pct_buf, COLOR_PAIR(COL_DIM));
}

void UI::draw_snippet(TypingTest& test, int start_y, const Config& cfg) {
    int mx = cols(), my = rows();
    const std::string& code = test.snippet_code();
    const std::vector<char>& typed = test.typed();
    int cursor_pos = test.cursor_pos();

    // Split into lines
    std::vector<std::string> lines;
    std::string cur_line;
    for (char c : code) {
        if (c == '\n') { lines.push_back(cur_line); cur_line.clear(); }
        else cur_line += c;
    }
    lines.push_back(cur_line);

    // Flat index -> (line, col)
    struct Pos { int line, col; };
    std::vector<Pos> flat;
    for (int li = 0; li < (int)lines.size(); li++) {
        for (int ci = 0; ci < (int)lines[li].size(); ci++)
            flat.push_back({li, ci});
        if (li < (int)lines.size() - 1)
            flat.push_back({li, (int)lines[li].size()});
    }

    int text_h = my - start_y - 4;
    if (text_h < 3) text_h = 3;
    test.update_scroll(text_h);

    int pad_left = cfg.show_line_numbers ? 7 : 1;
    int flat_idx = 0;

    for (int li = 0; li < (int)lines.size(); li++) {
        int sy = start_y + (li - test.scroll_offset);
        if (sy < start_y || sy >= start_y + text_h) {
            flat_idx += (int)lines[li].size();
            if (li < (int)lines.size() - 1) flat_idx++;
            continue;
        }

        if (cfg.show_line_numbers) {
            char ln[12];
            snprintf(ln, sizeof(ln), "%3d | ", li + 1);
            safe_print(sy, 1, ln, COLOR_PAIR(COL_DIM) | A_DIM);
        }

        for (int ci = 0; ci < (int)lines[li].size(); ci++) {
            int sx = pad_left + ci;
            if (sx >= mx - 1) break;

            char ch = lines[li][ci];
            int attr;

            if (flat_idx < cursor_pos) {
                if (flat_idx < (int)typed.size() && typed[flat_idx] == code[flat_idx])
                    attr = COLOR_PAIR(COL_CORRECT);
                else
                    attr = COLOR_PAIR(COL_WRONG) | A_UNDERLINE;
            } else if (flat_idx == cursor_pos) {
                attr = COLOR_PAIR(COL_CURSOR);
            } else {
                attr = COLOR_PAIR(COL_DIM) | A_DIM;
            }

            if (sy >= 0 && sy < my && sx >= 0 && sx < mx)
                mvaddch(sy, sx, ch | attr);

            flat_idx++;
        }

        if (li < (int)lines.size() - 1) {
            int sx = pad_left + (int)lines[li].size();
            if (sx < mx - 1 && sy >= 0 && sy < my) {
                if (flat_idx == cursor_pos)
                    mvaddch(sy, sx, '<' | COLOR_PAIR(COL_CURSOR));
                else if (flat_idx < cursor_pos) {
                    if (flat_idx < (int)typed.size() && typed[flat_idx] == '\n')
                        mvaddch(sy, sx, '<' | COLOR_PAIR(COL_CORRECT) | A_DIM);
                    else
                        mvaddch(sy, sx, '<' | COLOR_PAIR(COL_WRONG));
                }
            }
            flat_idx++;
        }
    }
}

void UI::draw_test_footer(const TypingTest& test) {
    int mx = cols(), my = rows();
    int y = my - 2;

    std::string sep(std::max(0, mx - 2), '-');
    safe_print(y - 1, 1, sep, COLOR_PAIR(COL_BOX) | A_DIM);

    std::string msg;
    int attr;
    if (test.is_finished()) {
        msg  = "  [DONE]  Ctrl+R restart  |  Esc back to menu  ";
        attr = COLOR_PAIR(COL_GREAT) | A_BOLD;
    } else if (!test.is_started()) {
        msg  = "  Start typing to begin...  |  Ctrl+R restart  |  Esc menu  |  Tab = spaces  ";
        attr = COLOR_PAIR(COL_DIM) | A_DIM;
    } else {
        msg  = "  Ctrl+R restart  |  Esc menu  |  Tab = spaces  ";
        attr = COLOR_PAIR(COL_DIM) | A_DIM;
    }
    draw_centered(y, msg, attr);
}

void UI::draw_results_overlay(const TypingTest& test) {
    if (!test.is_finished()) return;

    int box_w = 46;
    int box_h = 16;
    int box_y = std::max(0, (rows() - box_h) / 2);
    int box_x = std::max(0, (cols() - box_w) / 2);

    fill_rect(box_y, box_x, box_h, box_w);
    draw_box(box_y, box_x, box_h, box_w, COL_BOX);

    std::string title = " RESULTS ";
    int tx = box_x + (box_w - (int)title.size()) / 2;
    safe_print(box_y, tx, title, COLOR_PAIR(COL_HEADER) | A_BOLD);

    double w   = test.wpm();
    double rw  = test.raw_wpm();
    double acc = test.accuracy();
    double e   = test.elapsed();
    int correct = test.correct_count();
    int errors  = test.error_count();
    int chars   = test.chars_typed();

    std::string rating;
    int r_col;
    if (w >= 80)      { rating = "** Blazing Fast! **";  r_col = COL_GREAT;  }
    else if (w >= 60) { rating = "> Great Speed!";       r_col = COL_GREAT;  }
    else if (w >= 40) { rating = "- Good Job!";          r_col = COL_GOOD;   }
    else if (w >= 20) { rating = "~ Keep Practicing!";   r_col = COL_YELLOW; }
    else              { rating = ". Getting Started";    r_col = COL_DIM;    }

    int cx = box_x + 4;
    int r  = box_y + 2;
    char buf[64];

    snprintf(buf, sizeof(buf), "%.1f", w);
    safe_print(r, cx, "  WPM:          ", COLOR_PAIR(COL_DIM));
    safe_print(r, cx + 16, buf, COLOR_PAIR(COL_HEADER) | A_BOLD);
    r++;

    snprintf(buf, sizeof(buf), "%.1f", rw);
    safe_print(r, cx, "  Raw WPM:      ", COLOR_PAIR(COL_DIM));
    safe_print(r, cx + 16, buf, COLOR_PAIR(COL_DIM));
    r++;

    int ac = (acc >= 95) ? COL_GREAT : (acc >= 80) ? COL_GOOD : COL_WRONG;
    snprintf(buf, sizeof(buf), "%.1f%%", acc);
    safe_print(r, cx, "  Accuracy:     ", COLOR_PAIR(COL_DIM));
    safe_print(r, cx + 16, buf, COLOR_PAIR(ac) | A_BOLD);
    r++;

    snprintf(buf, sizeof(buf), "%.1fs", e);
    safe_print(r, cx, "  Time:         ", COLOR_PAIR(COL_DIM));
    safe_print(r, cx + 16, buf, COLOR_PAIR(COL_YELLOW));
    r++;

    snprintf(buf, sizeof(buf), "%d", chars);
    safe_print(r, cx, "  Characters:   ", COLOR_PAIR(COL_DIM));
    safe_print(r, cx + 16, buf, COLOR_PAIR(COL_DIM));
    r++;

    snprintf(buf, sizeof(buf), "%d", correct);
    safe_print(r, cx, "  Correct:      ", COLOR_PAIR(COL_DIM));
    safe_print(r, cx + 16, buf, COLOR_PAIR(COL_CORRECT));
    r++;

    snprintf(buf, sizeof(buf), "%d", errors);
    safe_print(r, cx, "  Errors:       ", COLOR_PAIR(COL_DIM));
    safe_print(r, cx + 16, buf, COLOR_PAIR(errors > 0 ? COL_WRONG : COL_CORRECT));
    r += 2;

    int rx = box_x + (box_w - (int)rating.size()) / 2;
    safe_print(r, rx, rating, COLOR_PAIR(r_col) | A_BOLD);
    r++;

    std::string hint = "Ctrl+R: new test | Esc: menu";
    int hx = box_x + (box_w - (int)hint.size()) / 2;
    safe_print(r, hx, hint, COLOR_PAIR(COL_DIM) | A_DIM);
}

void UI::draw_history(const History& history, int scroll_pos) {
    int mx = cols(), my = rows();

    draw_centered(0, " >> TEST HISTORY ", COLOR_PAIR(COL_HEADER) | A_BOLD);

    std::string sep(std::min(80, mx - 2), '-');
    draw_centered(1, sep, COLOR_PAIR(COL_BOX) | A_DIM);

    char buf[128];
    snprintf(buf, sizeof(buf),
             "Tests: %d  |  Best WPM: %.0f  |  Avg WPM: %.0f  |  Avg Accuracy: %.1f%%  |  Total Time: %.0fs",
             history.total_tests(), history.best_wpm(),
             history.avg_wpm(), history.avg_accuracy(), history.total_time());
    draw_centered(2, buf, COLOR_PAIR(COL_ACCENT) | A_BOLD);

    draw_centered(3, sep, COLOR_PAIR(COL_BOX) | A_DIM);

    if (history.count() == 0) {
        draw_centered(my / 2, "No test history yet. Go take a test!", COLOR_PAIR(COL_DIM));
        draw_centered(my - 2, "Press Esc or q to go back", COLOR_PAIR(COL_DIM) | A_DIM);
        return;
    }

    int y = 5;
    snprintf(buf, sizeof(buf), " %-4s  %-19s  %-6s  %-6s  %-8s  %-7s  %-15s",
             "#", "Date", "WPM", "Raw", "Accuracy", "Time", "Snippet");
    safe_print(y, 2, buf, COLOR_PAIR(COL_HEADER) | A_BOLD);
    y++;

    safe_print(y, 2, std::string(std::min(78, mx - 4), '-'), COLOR_PAIR(COL_BOX) | A_DIM);
    y++;

    auto results = history.results();
    int visible = my - y - 3;
    int total   = (int)results.size();

    for (int i = 0; i < visible && (total - 1 - scroll_pos - i) >= 0; i++) {
        int idx = total - 1 - scroll_pos - i;
        const auto& r = results[idx];

        int wpm_c = (r.wpm >= 60) ? COL_GREAT : (r.wpm >= 30) ? COL_GOOD : COL_DEFAULT;

        char row[128];
        snprintf(row, sizeof(row), " %-4d  %-19s  ", idx + 1, r.timestamp.c_str());
        safe_print(y + i, 2, row, COLOR_PAIR(COL_DIM));

        int col = 2 + (int)strlen(row);

        snprintf(buf, sizeof(buf), "%-6.0f", r.wpm);
        safe_print(y + i, 30, buf, COLOR_PAIR(wpm_c) | A_BOLD);

        snprintf(buf, sizeof(buf), "%-6.0f  %-8.1f  %-7.1f  %-15s",
                 r.raw_wpm, r.accuracy, r.elapsed_seconds, r.snippet_title.c_str());
        safe_print(y + i, 36, buf, COLOR_PAIR(COL_DIM));
    }

    draw_centered(my - 2, "Esc/q: back  |  Arrow keys: scroll  |  c: clear history",
                  COLOR_PAIR(COL_DIM) | A_DIM);
}

void UI::draw_settings(const Config& cfg, int selected) {
    int mx = cols(), my = rows();

    draw_centered(0, " >> SETTINGS ", COLOR_PAIR(COL_HEADER) | A_BOLD);

    std::string sep(std::min(60, mx - 4), '-');
    draw_centered(1, sep, COLOR_PAIR(COL_BOX) | A_DIM);

    struct Item {
        std::string label;
        std::string value;
    };

    std::vector<Item> items = {
        {"Language",            Config::language_name(cfg.language)},
        {"Snippet Category",   Config::category_name(cfg.category)},
        {"Difficulty",          Config::difficulty_name(cfg.difficulty)},
        {"Color Theme",         Config::theme_name(cfg.theme)},
        {"Line Numbers",        cfg.show_line_numbers ? "On" : "Off"},
        {"Sound on Error",      cfg.sound_on_error ? "On" : "Off"},
        {"Live WPM Display",    cfg.show_live_wpm ? "On" : "Off"},
        {"Tab Width",           std::to_string(cfg.tab_width)},
    };

    int start_y = 4;
    for (int i = 0; i < (int)items.size(); i++) {
        int y = start_y + i * 2;

        int attr;
        std::string prefix;
        if (i == selected) {
            attr   = COLOR_PAIR(COL_MENU_SEL) | A_BOLD;
            prefix = " > ";
        } else {
            attr   = COLOR_PAIR(COL_MENU_NRM);
            prefix = "   ";
        }

        char line[80];
        snprintf(line, sizeof(line), "%s%-20s  [ %s ]",
                 prefix.c_str(), items[i].label.c_str(), items[i].value.c_str());

        draw_centered(y, line, attr);
    }

    draw_centered(start_y + (int)items.size() * 2 + 1, sep, COLOR_PAIR(COL_BOX) | A_DIM);

    draw_centered(my - 2,
                  "Arrow keys: navigate  |  Enter/Space: change  |  Esc/q: save & back",
                  COLOR_PAIR(COL_DIM) | A_DIM);
}

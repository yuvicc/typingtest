#include "app.h"
#include <cstdlib>
#include <ctime>

App::App()
    : state_(AppState::MAIN_MENU)
    , menu_selection_(0)
    , settings_selection_(0)
    , history_scroll_(0)
{
    std::srand((unsigned)std::time(nullptr));
}

App::~App() {}
int App::run() {
    config_.load();
    history_.set_path(config_.history_path);
    history_.load();

    ui_.init();
    ui_.apply_theme(config_.theme);

    while (state_ != AppState::QUIT) {
        ui_.clear();

        if (ui_.too_small()) {
            ui_.draw_too_small();
            ui_.refresh();
            int key = ui_.get_key();
            if (key == 27 || key == 'q') state_ = AppState::QUIT;
            continue;
        }

        switch (state_) {
            case AppState::MAIN_MENU:   handle_main_menu();   break;
            case AppState::TYPING_TEST:
            case AppState::RESULTS:     handle_typing_test(); break;
            case AppState::HISTORY:     handle_history();     break;
            case AppState::SETTINGS:    handle_settings();    break;
            default: break;
        }
    }

    ui_.shutdown();
    return 0;
}

void App::handle_main_menu() {
    ui_.draw_main_menu(menu_selection_, config_);
    ui_.refresh();

    int key = ui_.get_key();
    if (key == ERR) return;

    switch (key) {
        case KEY_UP:
        case 'k':
            menu_selection_ = (menu_selection_ - 1 + 4) % 4;
            break;

        case KEY_DOWN:
        case 'j':
            menu_selection_ = (menu_selection_ + 1) % 4;
            break;

        case '\n':
        case KEY_ENTER:
        case 13:
            switch (menu_selection_) {
                case 0: start_new_test(); break;
                case 1:
                    history_scroll_ = 0;
                    state_ = AppState::HISTORY;
                    break;
                case 2:
                    settings_selection_ = 0;
                    state_ = AppState::SETTINGS;
                    break;
                case 3: state_ = AppState::QUIT; break;
            }
            break;

        case 'q':
        case 27:
            state_ = AppState::QUIT;
            break;

        case '1': start_new_test(); break;
        case '2': state_ = AppState::HISTORY; break;
        case '3': state_ = AppState::SETTINGS; break;
    }
}

void App::handle_typing_test() {
    ui_.draw_test_header(test_, config_);

    if (config_.show_live_wpm || test_.is_started()) {
        ui_.draw_stats_bar(test_, 2);
    }

    int mx = ui_.cols();
    std::string sep(std::max(0, mx - 2), '-');
    ui_.safe_print(3, 1, sep, COLOR_PAIR(COL_BOX) | A_DIM);

    ui_.draw_snippet(test_, 5, config_);
    ui_.draw_test_footer(test_);

    if (test_.is_finished()) {
        ui_.draw_results_overlay(test_);
    }

    ui_.refresh();

    int key = ui_.get_key();
    if (key == ERR) return;

    if (key == 27) {
        if (test_.is_finished()) {
            save_result();
        }
        state_ = AppState::MAIN_MENU;
        return;
    }

    if (key == 18) {
        start_new_test();
        return;
    }

    if (key == 17) {
        if (test_.is_finished()) save_result();
        state_ = AppState::MAIN_MENU;
        return;
    }

    if (test_.is_finished()) return;
    if (key == KEY_BACKSPACE || key == 127 || key == 8) {
        test_.backspace();
        return;
    }

    if (key == 9) {
        for (int i = 0; i < config_.tab_width; i++) {
            if (test_.chars_typed() < (int)test_.snippet_code().size())
                test_.type_char(' ');
        }
        return;
    }

    if (key == KEY_ENTER || key == 10 || key == 13) {
        test_.type_char('\n');
        return;
    }

    if (key >= 32 && key <= 126) {
        if (config_.sound_on_error) {
            int pos = test_.cursor_pos();
            if (pos < (int)test_.snippet_code().size() &&
                (char)key != test_.snippet_code()[pos]) {
                beep();
            }
        }
        test_.type_char((char)key);

        if (test_.is_finished()) {
            save_result();
        }
    }
}

void App::handle_history() {
    ui_.draw_history(history_, history_scroll_);
    ui_.refresh();

    int key = ui_.get_key();
    if (key == ERR) return;

    switch (key) {
        case 27:
        case 'q':
            state_ = AppState::MAIN_MENU;
            break;

        case KEY_UP:
        case 'k':
            if (history_scroll_ > 0) history_scroll_--;
            break;

        case KEY_DOWN:
        case 'j':
            if (history_scroll_ < history_.count() - 1) history_scroll_++;
            break;

        case KEY_PPAGE: 
            history_scroll_ = std::max(0, history_scroll_ - 10);
            break;

        case KEY_NPAGE: 
            history_scroll_ = std::min(history_.count() - 1, history_scroll_ + 10);
            break;

        case 'c':
        case 'C':
            history_.clear();
            history_scroll_ = 0;
            break;
    }
}

void App::handle_settings() {
    ui_.draw_settings(config_, settings_selection_);
    ui_.refresh();

    int key = ui_.get_key();
    if (key == ERR) return;

    const int num_settings = 8;

    switch (key) {
        case KEY_UP:
        case 'k':
            settings_selection_ = (settings_selection_ - 1 + num_settings) % num_settings;
            break;

        case KEY_DOWN:
        case 'j':
            settings_selection_ = (settings_selection_ + 1) % num_settings;
            break;

        case '\n':
        case KEY_ENTER:
        case 13:
        case ' ':
            toggle_setting(settings_selection_);
            break;

        case KEY_RIGHT:
            toggle_setting(settings_selection_);
            break;

        case 27:
        case 'q':
            config_.save();
            state_ = AppState::MAIN_MENU;
            break;
    }
}

void App::start_new_test() {
    const Snippet& s = snippets_.get_random(config_.category, config_.difficulty, config_.language);
    test_.load_snippet(s);
    state_ = AppState::TYPING_TEST;
}

void App::save_result() {
    if (!test_.is_finished()) return;

    TestResult r = test_.result();
    r.category = Config::category_name(config_.category);
    r.language = Config::language_name(config_.language);
    history_.add(r);
}

void App::toggle_setting(int index) {
    switch (index) {
        case 0: 
            config_.language = Config::next_language(config_.language);
            break;
        case 1:
            config_.category = Config::next_category(config_.category);
            break;
        case 2:
            config_.difficulty = Config::next_difficulty(config_.difficulty);
            break;
        case 3:
            config_.theme = Config::next_theme(config_.theme);
            ui_.apply_theme(config_.theme);
            break;
        case 4:
            config_.show_line_numbers = !config_.show_line_numbers;
            break;
        case 5: 
            config_.sound_on_error = !config_.sound_on_error;
            break;
        case 6:
            config_.show_live_wpm = !config_.show_live_wpm;
            break;
        case 7:
            config_.tab_width = (config_.tab_width == 2) ? 4 : (config_.tab_width == 4) ? 8 : 2;
            break;
    }
}

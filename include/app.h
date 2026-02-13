#pragma once
#include "ui.h"
#include "typing_test.h"
#include "snippets.h"
#include "history.h"
#include "config.h"

enum class AppState {
    MAIN_MENU,
    TYPING_TEST,
    RESULTS,
    HISTORY,
    SETTINGS,
    QUIT,
};

class App {
public:
    App();
    ~App();

    int run();

private:
    UI              ui_;
    TypingTest      test_;
    SnippetManager  snippets_;
    History         history_;
    Config          config_;

    AppState state_;
    int      menu_selection_;
    int      settings_selection_;
    int      history_scroll_;

    void handle_main_menu();
    void handle_typing_test();
    void handle_history();
    void handle_settings();

    void start_new_test();
    void save_result();
    void toggle_setting(int index);
};

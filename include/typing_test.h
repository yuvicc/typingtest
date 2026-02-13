#pragma once
#include "snippets.h"
#include <string>
#include <vector>
#include <chrono>

struct TestResult {
    double wpm;
    double raw_wpm;
    double accuracy;
    double elapsed_seconds;
    int    total_chars;
    int    correct_chars;
    int    error_chars;
    std::string snippet_title;
    std::string category;
    std::string language;
    std::string timestamp;   // ISO format
};

class TypingTest {
public:
    using Clock     = std::chrono::steady_clock;
    using TimePoint = Clock::time_point;

    TypingTest();

    void load_snippet(const Snippet& snippet);
    void reset();

    void type_char(char ch);
    void backspace();

    bool is_started() const  { return started_; }
    bool is_finished() const { return finished_; }
    double elapsed() const;
    double wpm() const;
    double raw_wpm() const;
    double accuracy() const;
    double progress() const;
    int    correct_count() const;
    int    error_count() const;
    int    chars_typed() const { return (int)typed_.size(); }

    const std::string&      snippet_code() const  { return code_; }
    const std::string&      snippet_title() const { return title_; }
    const std::vector<char>& typed() const         { return typed_; }
    int cursor_pos() const { return (int)typed_.size(); }

    int  scroll_offset = 0;
    void update_scroll(int visible_lines);

    TestResult result() const;

private:
    std::string      code_;
    std::string      title_;
    std::vector<char> typed_;
    bool             started_;
    bool             finished_;
    TimePoint        start_time_;
    TimePoint        end_time_;
};

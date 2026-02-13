#include "typing_test.h"
#include <ctime>
#include <iomanip>
#include <sstream>
#include <algorithm>

TypingTest::TypingTest()
    : started_(false), finished_(false) {}

void TypingTest::load_snippet(const Snippet& snippet) {
    code_  = snippet.code;
    title_ = snippet.title;
    reset();
}

void TypingTest::reset() {
    typed_.clear();
    started_  = false;
    finished_ = false;
    scroll_offset = 0;
}

void TypingTest::type_char(char ch) {
    if (finished_) return;

    if (!started_) {
        started_    = true;
        start_time_ = Clock::now();
    }

    if ((int)typed_.size() < (int)code_.size()) {
        typed_.push_back(ch);
    }

    if ((int)typed_.size() == (int)code_.size()) {
        end_time_ = Clock::now();
        finished_ = true;
    }
}

void TypingTest::backspace() {
    if (!typed_.empty() && !finished_) {
        typed_.pop_back();
    }
}

double TypingTest::elapsed() const {
    if (!started_) return 0.0;
    auto end = finished_ ? end_time_ : Clock::now();
    return std::chrono::duration<double>(end - start_time_).count();
}

int TypingTest::correct_count() const {
    int count = 0;
    for (int i = 0; i < (int)typed_.size(); i++) {
        if (typed_[i] == code_[i]) count++;
    }
    return count;
}

int TypingTest::error_count() const {
    return (int)typed_.size() - correct_count();
}

double TypingTest::wpm() const {
    double e = elapsed();
    if (e < 0.001) return 0.0;
    double words   = correct_count() / 5.0;
    double minutes = e / 60.0;
    return (minutes > 0) ? words / minutes : 0.0;
}

double TypingTest::raw_wpm() const {
    double e = elapsed();
    if (e < 0.001) return 0.0;
    double words   = typed_.size() / 5.0;
    double minutes = e / 60.0;
    return (minutes > 0) ? words / minutes : 0.0;
}

double TypingTest::accuracy() const {
    if (typed_.empty()) return 100.0;
    return (correct_count() / (double)typed_.size()) * 100.0;
}

double TypingTest::progress() const {
    if (code_.empty()) return 0.0;
    return ((double)typed_.size() / code_.size()) * 100.0;
}

void TypingTest::update_scroll(int visible_lines) {
    // Find which line the cursor is on
    int line = 0;
    int pos  = 0;
    for (int i = 0; i < (int)typed_.size() && i < (int)code_.size(); i++) {
        if (code_[i] == '\n') line++;
    }

    if (line >= scroll_offset + visible_lines - 2) {
        scroll_offset = line - visible_lines + 3;
    }
    if (line < scroll_offset) {
        scroll_offset = std::max(0, line - 1);
    }
}

TestResult TypingTest::result() const {
    TestResult r;
    r.wpm             = wpm();
    r.raw_wpm         = raw_wpm();
    r.accuracy        = accuracy();
    r.elapsed_seconds = elapsed();
    r.total_chars     = (int)typed_.size();
    r.correct_chars   = correct_count();
    r.error_chars     = error_count();
    r.snippet_title   = title_;

    // Timestamp
    auto now = std::time(nullptr);
    auto* tm = std::localtime(&now);
    std::ostringstream oss;
    oss << std::put_time(tm, "%Y-%m-%d %H:%M:%S");
    r.timestamp = oss.str();

    return r;
}

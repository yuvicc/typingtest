#pragma once
#include "typing_test.h"
#include <string>
#include <vector>

class History {
public:
    History();

    void set_path(const std::string& path);
    void load();
    void save() const;

    void add(const TestResult& result);
    void clear();

    const std::vector<TestResult>& results() const { return results_; }
    int count() const { return (int)results_.size(); }

    double best_wpm() const;
    double avg_wpm() const;
    double avg_accuracy() const;
    int    total_tests() const { return count(); }
    double total_time() const;

    std::vector<TestResult> recent(int n) const;

private:
    std::string path_;
    std::vector<TestResult> results_;
};

#include "history.h"
#include <fstream>
#include <sstream>
#include <algorithm>
#include <numeric>

History::History() {}

void History::set_path(const std::string& path) {
    path_ = path;
}

void History::load() {
    results_.clear();
    if (path_.empty()) return;

    std::ifstream file(path_);
    if (!file.is_open()) return;

    std::string line;
    std::getline(file, line);

    while (std::getline(file, line)) {
        if (line.empty()) continue;

        std::istringstream iss(line);
        std::string token;
        TestResult r;

        try {
            std::getline(iss, r.timestamp, ',');
            std::getline(iss, token, ','); r.wpm = std::stod(token);
            std::getline(iss, token, ','); r.raw_wpm = std::stod(token);
            std::getline(iss, token, ','); r.accuracy = std::stod(token);
            std::getline(iss, token, ','); r.elapsed_seconds = std::stod(token);
            std::getline(iss, token, ','); r.total_chars = std::stoi(token);
            std::getline(iss, token, ','); r.correct_chars = std::stoi(token);
            std::getline(iss, token, ','); r.error_chars = std::stoi(token);
            std::getline(iss, r.snippet_title, ',');
            std::getline(iss, r.category, ',');
            if (std::getline(iss, r.language)) {
            } else {
                r.language = "C++"; 
            }

            results_.push_back(r);
        } catch (...) {
            continue; 
        }
    }
}

void History::save() const {
    if (path_.empty()) return;

    std::ofstream file(path_);
    if (!file.is_open()) return;

    file << "timestamp,wpm,raw_wpm,accuracy,elapsed,total_chars,correct,errors,snippet,category,language\n";

    for (const auto& r : results_) {
        file << r.timestamp << ","
             << r.wpm << ","
             << r.raw_wpm << ","
             << r.accuracy << ","
             << r.elapsed_seconds << ","
             << r.total_chars << ","
             << r.correct_chars << ","
             << r.error_chars << ","
             << r.snippet_title << ","
             << r.category << ","
             << r.language << "\n";
    }
}

void History::add(const TestResult& result) {
    results_.push_back(result);
    save();
}

void History::clear() {
    results_.clear();
    save();
}

double History::best_wpm() const {
    if (results_.empty()) return 0.0;
    double best = 0.0;
    for (const auto& r : results_) {
        if (r.wpm > best) best = r.wpm;
    }
    return best;
}

double History::avg_wpm() const {
    if (results_.empty()) return 0.0;
    double sum = 0.0;
    for (const auto& r : results_) sum += r.wpm;
    return sum / results_.size();
}

double History::avg_accuracy() const {
    if (results_.empty()) return 0.0;
    double sum = 0.0;
    for (const auto& r : results_) sum += r.accuracy;
    return sum / results_.size();
}

double History::total_time() const {
    double sum = 0.0;
    for (const auto& r : results_) sum += r.elapsed_seconds;
    return sum;
}

std::vector<TestResult> History::recent(int n) const {
    int start = std::max(0, (int)results_.size() - n);
    return std::vector<TestResult>(results_.begin() + start, results_.end());
}

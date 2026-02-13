#pragma once
#include "config.h"
#include <string>
#include <vector>

struct Snippet {
    std::string      code;
    SnippetCategory  category;
    std::string      title;       // short description
    Language         language;
};

class SnippetManager {
public:
    SnippetManager();

    const Snippet& get_random(SnippetCategory cat, Difficulty diff, Language lang) const;
    int count(SnippetCategory cat, Difficulty diff, Language lang) const;
    const std::vector<Snippet>& all() const { return snippets_; }

private:
    std::vector<Snippet> snippets_;
    bool matches(const Snippet& s, SnippetCategory cat, Difficulty diff, Language lang) const;
};

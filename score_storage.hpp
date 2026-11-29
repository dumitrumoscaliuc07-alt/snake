#pragma once

#include <string>
#include <vector>

/** Stores the best Snake scores in a JSON file. */
class ScoreStorage {
    std::string _fileName;

public:
    explicit ScoreStorage(const std::string& fileName = "scores.json");
    std::vector<int> Load() const;
    bool SaveScore(int score) const;
};

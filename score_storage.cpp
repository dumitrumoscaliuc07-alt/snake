#include "score_storage.hpp"

#include <algorithm>
#include <fstream>
#include <functional>
#include <iterator>

#include <nlohmann/json.hpp>

namespace {
bool ReadScores(const std::string& fileName, std::vector<int>& scores)
{
    std::ifstream input(fileName.c_str());
    if (!input) {
        return true;
    }

    try {
        nlohmann::json document;
        input >> document;
        if (!document.is_object() || !document.contains("high_scores") ||
            !document["high_scores"].is_array()) {
            return false;
        }
        scores = document["high_scores"].get<std::vector<int> >();
    } catch (const nlohmann::json::exception&) {
        return false;
    }

    std::sort(scores.begin(), scores.end(), std::greater<int>());
    scores.erase(std::unique(scores.begin(), scores.end()), scores.end());
    if (scores.size() > 10) {
        scores.resize(10);
    }
    return true;
}
}

ScoreStorage::ScoreStorage(const std::string& fileName) : _fileName(fileName) {}

std::vector<int> ScoreStorage::Load() const
{
    std::vector<int> scores;
    ReadScores(_fileName, scores);
    return scores;
}

bool ScoreStorage::SaveScore(int score) const
{
    if (score <= 0) {
        return true;
    }

    std::vector<int> scores;
    if (!ReadScores(_fileName, scores)) {
        return false;
    }

    const std::vector<int> previous = scores;
    if (std::find(scores.begin(), scores.end(), score) == scores.end()) {
        scores.push_back(score);
    }
    std::sort(scores.begin(), scores.end(), std::greater<int>());
    scores.erase(std::unique(scores.begin(), scores.end()), scores.end());
    if (scores.size() > 10) {
        scores.resize(10);
    }
    if (std::equal(previous.begin(), previous.end(), scores.begin(), scores.end())) {
        return true;
    }

    std::ofstream output(_fileName.c_str());
    if (!output) {
        return false;
    }

    nlohmann::json document;
    document["high_scores"] = nlohmann::json::array();
    std::copy(scores.begin(), scores.end(), std::back_inserter(document["high_scores"]));
    output << document.dump(2) << '\n';
    return output.good();
}

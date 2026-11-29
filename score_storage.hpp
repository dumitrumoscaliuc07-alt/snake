/**
 * @file score_storage.hpp
 * Project: SnakeGame
 * Author: Dumitru Moscaliuc
 * Year: 2026
 * @brief Declară accesul la scorurile păstrate în JSON.
 */
#pragma once

#include <string>
#include <vector>

/** Citește și actualizează lista scorurilor maxime ale jocului. */
class ScoreStorage {
    std::string _fileName;

public:
    /** Creează stocarea folosind fișierul indicat. */
    explicit ScoreStorage(const std::string& fileName = "scores.json");
    /** Încarcă cel mult zece scoruri distincte, în ordine descrescătoare. */
    std::vector<int> Load() const;
    /** Adaugă scorul și scrie lista actualizată; întoarce false la eroare. */
    bool SaveScore(int score) const;
};

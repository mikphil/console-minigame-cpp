#pragma once
#include <string>
#include <vector>

struct PlayerRecord {
    std::wstring classCode;
    std::wstring nickname;
    int score = 0;
};

// Records live in "rankings.txt" in the working directory: UTF-8, one record
// per line, fields separated by tabs.
std::vector<PlayerRecord> loadRankings();  // best score first
bool appendRanking(const PlayerRecord& record);

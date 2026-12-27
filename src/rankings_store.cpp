#include "rankings_store.h"

#include <algorithm>
#include <filesystem>
#include <fstream>
#include <sstream>
#include <windows.h>

namespace {

constexpr UINT CODE_PAGE_SHIFT_JIS = 932;

std::filesystem::path rankingsPath() {
    wchar_t executable[MAX_PATH];
    const DWORD length = GetModuleFileNameW(nullptr, executable, MAX_PATH);
    if (length == 0 || length == MAX_PATH) return L"rankings.txt";
    return std::filesystem::path(executable).replace_filename(L"rankings.txt");
}

std::wstring decode(const std::string& bytes, UINT codePage, DWORD flags) {
    const int size = static_cast<int>(bytes.size());
    std::wstring text(MultiByteToWideChar(codePage, flags, bytes.data(), size, nullptr, 0), L'\0');
    MultiByteToWideChar(codePage, flags, bytes.data(), size, text.data(), static_cast<int>(text.size()));
    return text;
}

// Old versions of the game saved names in Shift-JIS.
std::wstring fromFile(const std::string& bytes) {
    std::wstring text = decode(bytes, CP_UTF8, MB_ERR_INVALID_CHARS);
    if (text.empty() && !bytes.empty()) text = decode(bytes, CODE_PAGE_SHIFT_JIS, 0);
    return text;
}

std::string toUtf8(const std::wstring& text) {
    const int size = static_cast<int>(text.size());
    std::string bytes(WideCharToMultiByte(CP_UTF8, 0, text.data(), size, nullptr, 0, nullptr, nullptr), '\0');
    WideCharToMultiByte(CP_UTF8, 0, text.data(), size, bytes.data(), static_cast<int>(bytes.size()), nullptr,
                        nullptr);
    return bytes;
}

}  // namespace

std::vector<PlayerRecord> loadRankings() {
    std::vector<PlayerRecord> records;
    std::ifstream file(rankingsPath());
    std::string line;
    while (std::getline(file, line)) {
        std::istringstream fields(line);
        std::string classCode, nickname;
        int score = 0;
        if (std::getline(fields, classCode, '\t') && std::getline(fields, nickname, '\t') && fields >> score) {
            records.push_back({fromFile(classCode), fromFile(nickname), score});
        }
    }
    std::stable_sort(records.begin(), records.end(),
                     [](const PlayerRecord& a, const PlayerRecord& b) { return a.score > b.score; });
    return records;
}

bool appendRanking(const PlayerRecord& record) {
    std::ofstream file(rankingsPath(), std::ios::app);
    file << toUtf8(record.classCode) << '\t' << toUtf8(record.nickname) << '\t' << record.score << '\n';
    file.close();
    return !file.fail();
}

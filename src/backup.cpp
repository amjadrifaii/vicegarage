#include "backup.h"

#include <windows.h>

#include <algorithm>
#include <cstdlib>
#include <cwchar>
#include <filesystem>

#include "game.h"

namespace fs = std::filesystem;

namespace backup {
namespace {

constexpr wchar_t kName[] = L"saves-backup-";  // then nanoseconds since 1970
constexpr uint64_t kMark = 118, kPerMs = 1000000;
constexpr size_t kKeep = 10;
constexpr uint64_t kKeepMs = 3ull * 24 * 3600 * 1000, kMostBytes = 1ull << 30;

struct File { std::wstring name; uint64_t size, written; };
bool operator==(const File& a, const File& b) { return a.name == b.name && a.size == b.size && a.written == b.written; }

std::vector<File> filesIn(const fs::path& folder) {
    std::vector<File> r;
    for (const fs::directory_entry& e : fs::recursive_directory_iterator(folder))
        if (e.is_regular_file())
            r.push_back({e.path().lexically_relative(folder).wstring(), e.file_size(), static_cast<uint64_t>(e.last_write_time().time_since_epoch().count())});
    std::sort(r.begin(), r.end(), [](const File& a, const File& b) { return a.name < b.name; });
    return r;
}

std::wstring env(const wchar_t* name) {
    wchar_t b[1024];
    const DWORD n = GetEnvironmentVariableW(name, b, 1024);
    return n && n < 1024 ? std::wstring(b, n) : std::wstring();
}
// Where the program that runs the game keeps its data: where it was told to, beside itself, or in its usual folder.
fs::path dataFolder() {
    if (const std::wstring told = env(L"LARP_DATA_DIR"); !told.empty()) return told;
    wchar_t exe[MAX_PATH] = {};
    GetModuleFileNameW(nullptr, exe, MAX_PATH);
    std::error_code no;
    if (const fs::path beside = fs::path(exe).parent_path() / L"data"; fs::is_directory(beside, no)) return beside;
    const std::wstring local = env(L"LOCALAPPDATA");
    return local.empty() ? fs::path() : fs::path(local) / L"larp" / L"data";
}

void all() {
    const fs::path data = dataFolder();
    std::error_code no;
    int found = 0;
    for (const fs::directory_entry& title : fs::directory_iterator(data, no)) {
        if (!title.is_directory(no) || !fs::is_directory(title.path() / L"saves", no)) continue;
        found++;
        const uint64_t now = static_cast<uint64_t>(std::chrono::duration_cast<std::chrono::milliseconds>(std::chrono::system_clock::now().time_since_epoch()).count());
        std::string why;
        const std::wstring made = copySaves(title.path().wstring(), now, &why);
        if (!why.empty()) game::logf("your saves could NOT be backed up: %s", why.c_str());
        else if (made.empty()) game::logf("your saves are the same as in the newest backup");
        else game::logf("your saves are backed up, in %ls beside the saves folder", made.c_str());
    }
    if (!found) game::logf("your saves could NOT be backed up: their folder was not found");
}

DWORD WINAPI run(void* module) {
    const HANDLE turn = CreateMutexW(nullptr, FALSE, L"Local\\ViceGarage save backup");  // a second copy of the mod, or of the game, waits
    if (turn) WaitForSingleObject(turn, 60000);
    try {
        all();
    } catch (const std::exception&) {
        game::logf("your saves could NOT be backed up: a folder could not be read");
    }
    if (turn) ReleaseMutex(turn), CloseHandle(turn);
    FreeLibraryAndExitThread(static_cast<HMODULE>(module), 0);
}

}  // namespace

std::wstring nameFor(uint64_t unixMs) { return kName + std::to_wstring(unixMs * kPerMs + kMark); }

bool isOurs(const std::wstring& name, uint64_t* unixMs) {
    const size_t n = wcslen(kName);
    if (name.compare(0, n, kName) || name.size() < n + 7 || name.size() > n + 19) return false;
    if (!std::all_of(name.begin() + n, name.end(), [](wchar_t c) { return c >= L'0' && c <= L'9'; })) return false;
    const uint64_t t = wcstoull(name.c_str() + n, nullptr, 10);
    if (t % kPerMs != kMark || name != nameFor(t / kPerMs)) return false;
    if (unixMs) *unixMs = t / kPerMs;
    return true;
}

std::vector<std::wstring> old(const std::vector<std::wstring>& names, uint64_t nowMs) {
    std::vector<std::pair<uint64_t, std::wstring>> ours;
    for (const std::wstring& n : names)
        if (uint64_t t; isOurs(n, &t)) ours.push_back({t, n});
    std::sort(ours.rbegin(), ours.rend());
    std::vector<std::wstring> r;
    for (size_t i = kKeep; i < ours.size(); i++)
        if (ours[i].first + kKeepMs < nowMs) r.push_back(ours[i].second);
    return r;
}

std::wstring copySaves(const std::wstring& title, uint64_t nowMs, std::string* why) {
    const fs::path folder(title), saves = folder / L"saves";
    const auto names = [&] {
        std::vector<std::wstring> r;
        for (const fs::directory_entry& e : fs::directory_iterator(folder))
            if (e.is_directory()) r.push_back(e.path().filename().wstring());
        return r;
    };
    try {
        const std::vector<File> now = filesIn(saves);
        if (now.empty()) return {};
        uint64_t bytes = 0, newest = 0;
        for (const File& f : now) bytes += f.size;
        if (bytes > kMostBytes) return *why = "they are larger than 1 GB", std::wstring();
        for (const std::wstring& n : names())
            if (uint64_t t; isOurs(n, &t)) newest = std::max(newest, t);
        if (newest && filesIn(folder / nameFor(newest)) == now) return {};
        const std::wstring name = nameFor(std::max(nowMs, newest + 1));
        const fs::path half = folder / L"vicegarage-backup-unfinished";  // it gets its name once it is whole
        fs::remove_all(half);
        for (const File& f : now) {
            const fs::path to = half / f.name;
            fs::create_directories(to.parent_path());
            if (!CopyFileW((saves / f.name).c_str(), to.c_str(), TRUE)) {
                char b[60];
                snprintf(b, sizeof(b), "a file could not be copied (error %lu)", GetLastError());
                fs::remove_all(half);
                return *why = b, std::wstring();
            }
        }
        if (!(filesIn(half) == now)) return fs::remove_all(half), *why = "the copy is not the same as the saves", std::wstring();
        fs::rename(half, folder / name);
        std::error_code no;  // an old one that can't be deleted is no reason to say that there is no backup
        for (const std::wstring& n : old(names(), nowMs)) fs::remove_all(folder / n, no);
        return name;
    } catch (const fs::filesystem_error& e) {
        char b[60];
        snprintf(b, sizeof(b), "a file or folder is not as expected (error %d)", e.code().value());
        return *why = b, std::wstring();
    }
}

void start() {
    HMODULE h = nullptr;  // the thread holds the module until it ends
    if (!GetModuleHandleExW(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS, reinterpret_cast<LPCWSTR>(&run), &h)) return;
    if (const HANDLE t = CreateThread(nullptr, 0, run, h, 0, nullptr)) CloseHandle(t);
    else FreeLibrary(h);
}

}  // namespace backup

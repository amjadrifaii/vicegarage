// A copy of the save folder each time the game starts, before anything is saved: cars parked in a lot are lost when the game saves
// while the mod is off. No game calls here.
#pragma once
#include <cstdint>
#include <string>
#include <vector>

namespace backup {
// The name of a copy made at that time. Vodka's launcher lists folders named like this on its Saves page and can put them back; it never
// deletes them. The last digits tell ours from its own.
std::wstring nameFor(uint64_t unixMs);
bool isOurs(const std::wstring& name, uint64_t* unixMs = nullptr);
// Which of ours can go, of all names in the folder: never one of the newest ten, nor one of the last three days.
std::vector<std::wstring> old(const std::vector<std::wstring>& names, uint64_t nowMs);
// Copies <title>\saves beside it. Empty when there is nothing to copy or the newest copy is the same; why says what went wrong.
std::wstring copySaves(const std::wstring& title, uint64_t nowMs, std::string* why);
// All of the above, on a thread of its own.
void start();
}  // namespace backup

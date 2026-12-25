#pragma once

#include <filesystem>
#include <string>

// The app keeps all text in UTF-8. std::filesystem::path(std::string) reads
// the ANSI code page on Windows, which breaks any path with a Turkish letter
// in it, so paths are converted explicitly through these.
[[nodiscard]] std::filesystem::path pathFromUtf8(const std::string& text);
[[nodiscard]] std::string utf8FromPath(const std::filesystem::path& path);

// Tools such as cl.exe print localized messages in the console's legacy code
// page. Text that already is valid UTF-8 comes back unchanged.
[[nodiscard]] std::string utf8FromToolOutput(const std::string& text);

#ifdef _WIN32
[[nodiscard]] std::wstring wideFromUtf8(const std::string& text);
[[nodiscard]] std::string utf8FromWide(const std::wstring& text);
#endif

#include "TextEncoding.h"

#ifdef _WIN32
#ifndef NOMINMAX
#define NOMINMAX
#endif
#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#include <windows.h>
#endif

#include <cstddef>

std::filesystem::path pathFromUtf8(const std::string& text) {
    return std::filesystem::path{std::u8string(text.begin(), text.end())};
}

std::string utf8FromPath(const std::filesystem::path& path) {
    const std::u8string text = path.u8string();
    return {text.begin(), text.end()};
}

#ifdef _WIN32
std::wstring wideFromUtf8(const std::string& text) {
    return pathFromUtf8(text).wstring();
}

std::string utf8FromWide(const std::wstring& text) {
    return utf8FromPath(std::filesystem::path{text});
}
#endif

std::string utf8FromToolOutput(const std::string& text) {
#ifdef _WIN32
    const int length = static_cast<int>(text.size());
    if (length == 0 || MultiByteToWideChar(CP_UTF8, MB_ERR_INVALID_CHARS, text.data(), length,
                                           nullptr, 0) > 0) {
        return text;
    }
    const int wideLength =
        MultiByteToWideChar(CP_OEMCP, 0, text.data(), length, nullptr, 0);
    if (wideLength <= 0) {
        return text;
    }
    std::wstring wide(static_cast<std::size_t>(wideLength), L'\0');
    MultiByteToWideChar(CP_OEMCP, 0, text.data(), length, wide.data(), wideLength);
    // Not utf8FromWide: that one goes through a path, and this isn't one.
    const int utf8Length = WideCharToMultiByte(
        CP_UTF8, 0, wide.data(), wideLength, nullptr, 0, nullptr, nullptr);
    std::string result(static_cast<std::size_t>(utf8Length), '\0');
    WideCharToMultiByte(CP_UTF8, 0, wide.data(), wideLength, result.data(), utf8Length, nullptr,
                        nullptr);
    return result;
#else
    return text;
#endif
}

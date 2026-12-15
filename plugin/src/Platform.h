//
//  Platform.h
//  Small helpers that differ between macOS and Windows. Never call the SDK, so any thread may use them.
//
#pragma once

#include <filesystem>
#include <string>

#if GS_MAC
#include <unistd.h>
#endif

namespace VwMcp
{
    // Paths in this plug-in are UTF-8 std::strings (TXString's const char* is UTF-8). On Windows a
    // std::filesystem::path built from a plain std::string would read it in the ANSI code page, which
    // breaks user folders with accented names; build it from char8_t instead.
    inline std::filesystem::path PathFromUtf8(const std::string& s)
    {
#if GS_WIN
        return std::filesystem::path(std::u8string(s.begin(), s.end()));
#else
        return std::filesystem::path(s);
#endif
    }

    inline std::string PathToUtf8(const std::filesystem::path& p)
    {
#if GS_WIN
        std::u8string u = p.u8string();
        return std::string(u.begin(), u.end());
#else
        return p.string();
#endif
    }

    inline int ProcessId()
    {
#if GS_WIN
        return (int)::GetCurrentProcessId();
#else
        return (int)::getpid();
#endif
    }

#if GS_WIN
    inline std::string Utf8FromWide(const WCHAR* w, int len = -1)
    {
        if (!w) return "";
        int n = ::WideCharToMultiByte(CP_UTF8, 0, w, len, nullptr, 0, nullptr, nullptr);
        if (n <= 0) return "";
        std::string s((size_t)n, '\0');
        ::WideCharToMultiByte(CP_UTF8, 0, w, len, &s[0], n, nullptr, nullptr);
        if (len < 0 && !s.empty() && s.back() == '\0') s.pop_back();
        return s;
    }
#endif
}

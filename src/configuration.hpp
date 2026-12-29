#pragma once
#include "story.hpp"
#include <cwchar>
#include <iterator>

namespace fit {
inline constexpr char defaultIni[] =
#include "default_ini.inc"
;

// Keep existing configuration files intact. An explicit English option takes
// precedence over the corresponding legacy key, even in a mixed file.
template<size_t N>
inline void option(const wchar_t* file, const wchar_t* key, const wchar_t* legacy,
                   const wchar_t* fallback, wchar_t (&result)[N]) {
    wchar_t old[N]{};
    GetPrivateProfileStringW(L"Training",legacy,fallback,old,static_cast<DWORD>(N),file);
    GetPrivateProfileStringW(L"Training",key,old,result,static_cast<DWORD>(N),file);
}

inline bool loadSettings(const wchar_t* file, Settings& out, void (*log)(const char*)) {
    if (GetFileAttributesW(file) == INVALID_FILE_ATTRIBUTES && GetLastError() == ERROR_FILE_NOT_FOUND) {
        HANDLE ini = CreateFileW(file,GENERIC_WRITE,FILE_SHARE_READ,nullptr,CREATE_NEW,FILE_ATTRIBUTE_NORMAL,nullptr);
        if (ini == INVALID_HANDLE_VALUE) {
            log("TrainingPlus: cannot create TrainingPlus.ini. Using KeepProgress with closing warnings off.");
            out = {};
            return true;
        }
        DWORD written{};
        const auto ok = WriteFile(ini,defaultIni,sizeof(defaultIni)-1,&written,nullptr);
        CloseHandle(ini);
        if (!ok || written != sizeof(defaultIni)-1) {
            log("TrainingPlus: could not write TrainingPlus.ini. Stopping.");
            return false;
        }
    }

    wchar_t mode[64]{}, closing[32]{};
    option(file,L"Mode",L"Modus",L"",mode);
    option(file,L"ShowWindowClosingWarning",L"FensterSchliesstMelden",L"0",closing);
    Settings parsed{};
    if (!_wcsicmp(mode,L"Maximum")) parsed.mode = Mode::maximum;
    else if (_wcsicmp(mode,L"KeepProgress") && _wcsicmp(mode,L"Behalten")) {
        log("TrainingPlus: set Mode to KeepProgress or Maximum in TrainingPlus.ini. Stopping.");
        return false;
    }
    if (!std::wcscmp(closing,L"1")) parsed.closing = true;
    else if (std::wcscmp(closing,L"0")) {
        log("TrainingPlus: set ShowWindowClosingWarning to 0 or 1 in TrainingPlus.ini. Stopping.");
        return false;
    }
    out = parsed;
    return true;
}
} // namespace fit

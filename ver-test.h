#pragma once

#include <stdio.h>

#include <list>
#include <string>
#include <vector>

#if defined(_WIN32)
#include <windows.h>
#endif

#ifdef QT_CORE_LIB
// Для использования макроса QT_VERSION_STR
#include <QtGlobal>
// #warning "Add win32:LIBS += -lVersion"
#endif

class VersionTest
{
public:
    typedef std::string StringType;
    typedef std::list<StringType> Result;

    static Result info()
    {
        Result result;
        append(result, projectInfo());
        append(result, compilerInfo());
        append(result, operationSystemInfo());
        append(result, unicodeSupportInfo());
        append(result, ideInfo());
        append(result, executableInfo());
        return result;
    }

    static Result projectInfo()
    {
        Result result;
        char tmp[256];
        // Текущие дата и время
        snprintf(tmp, 255, "Date: %s", __DATE__);
        result.push_back(tmp);
        snprintf(tmp, 255, "Time: %s", __TIME__);
        result.push_back(tmp);
        return result;
    }

    static Result compilerInfo()
    {
        Result result;
        char tmp[256];

        // Проверка версии компилятора
#if defined(__GNUC__)
        // snprintf(tmp, 255, "Compiler: GCC v%s", __VERSION__); result.push_back(tmp);
        // snprintf(tmp, 255, "Compiler: GCC v%i", __MINGW_GCC_VERSION); result.push_back(tmp);
        snprintf(
            tmp, 255, "Compiler: GCC v%i.%i.%i", __GNUC__, __GNUC_MINOR__, __GNUC_PATCHLEVEL__);
        result.push_back(tmp);
#endif
#if defined(Q_CC_MSVC)
        snprintf(tmp, 255, "Compiler: MSVC v%i", _MSC_VER);
        result.push_back(tmp);
#endif
#if defined(__BORLANDC__)
        snprintf(tmp, 255, "Compiler: C++Builder v%04X", __BORLANDC__);
        result.push_back(tmp);
#endif

        // Версия языка С++
        snprintf(tmp, 255, "CPP version: %lu", __cplusplus);
        result.push_back(tmp);

        // Поддержка ANSI C
#if defined(__STDC__)
        result.push_back("ANSI C compatible");
#else
        result.push_back("ANSI C not compatible");
#endif

        // Конфигурация исполяемого файла (Отладка / Релиз)
#if defined(QT_DEBUG) || defined(_DEBUG)
        result.push_back("Debug version of programm");
#elif defined(QT_RELEASE) || defined(QT_NDEBUG) || defined(RELEASE) || defined(NDEBUG)
        result.push_back("Release version of programm");
#else
        result.push_back("Release or Debug not recognized");
#endif

        // Архитектура ОС (x32 / x64)
        unsigned int sz = sizeof(int*);
        snprintf(tmp, 255, "Architecture: x%i", 8 * sz);
        result.push_back(tmp);

        return result;
    }

    static Result operationSystemInfo()
    {
        Result result;
        // Платформа исполнения ОС
#if defined(_WIN32) || defined(_WIN64)
        result.push_back("Platform: Windows");
#elif defined(__linux__)
        result.push_back("Platform: Linux");
#elif defined(__APPLE__)
        result.push_back("Platform: Macintosh");
#elif defined(__ANDROID__)
        result.push_back("Platform: Android");
#else
        result.push_back("Platform: Unknown");
#endif
        return result;
    }

    static Result unicodeSupportInfo()
    {
        Result result;
// Проверки на Юникод
#if defined(TCHAR)
        char tmp[256];
        int sz = sizeof(TCHAR);
        snprintf(tmp, 255, "TCHAR size: %i", sz);
        result.push_back(tmp);
#endif

#if defined(UNICODE)
        result.push_back("Unicode presented");
#else
        result.push_back("Unicode not presented");
#endif
        return result;
    }

    static Result ideInfo()
    {
        Result result;
        char tmp[256];

// Проверка среды (компилятора)
#if defined(__BORLANDC__)
        snprintf(tmp, 255, "IDE: Embarcadero RAD Studio");
        result.push_back(tmp);
#ifdef INC_VCL
        snprintf(tmp, 256, "Framework: VCL. RTL v%i", RTLVersionC);
        result.push_back(tmp);
#endif
#ifdef INC_FMX
        snprintf(tmp, 256, "Framework: FMX v%i, RTL v%i", FireMonkeyVersion, RTLVersionC);
        result.push_back(tmp);
#endif
#endif

#if defined(QT_CORE_LIB)
        snprintf(tmp, 255, "IDE: QT %s", QT_VERSION_STR);
        result.push_back(tmp);
#endif
        return result;
    }

    static Result executableInfo()
    {
        Result result;
        char tmp[256];

// Версия программы извлеченная из недр винды
#if defined(_WIN32) || defined(_WIN64)
        append(result, getWinAppVersionA());
#endif

// Версия программы заданная в QT
#if defined(APP_VERSION)
        snprintf(tmp, 255, "Defined AppVersion: %s", APP_VERSION);
        result.push_back(tmp);
#endif

        return result;
    }

//----------------------------------------------------------------------------
#if defined(_WIN32) || defined(_WIN64)

    static std::string getWinAppNameA()
    {
        char szVersionFile[MAX_PATH];
        DWORD length = GetModuleFileNameA(NULL, szVersionFile, MAX_PATH);
        return length ? std::string(szVersionFile) : std::string();
    }

    static std::wstring getWinAppNameW()
    {
        wchar_t szVersionFile[MAX_PATH];
        DWORD length = GetModuleFileNameW(NULL, szVersionFile, MAX_PATH);
        return length ? std::wstring(szVersionFile) : std::wstring();
    }

    static std::list<std::string> getWinAppVersionA()
    {
        std::list<std::string> result;

        DWORD version_handle = 0;
        std::string app_name = getWinAppNameA();
        DWORD version_size = GetFileVersionInfoSizeA(app_name.c_str(), &version_handle);
        if (version_size)
        {
            DataPointer<uint8_t> version_data(version_size);
            if (GetFileVersionInfoA(
                    app_name.c_str(), version_handle, version_size, version_data.data()))
            {
                VS_FIXEDFILEINFO* fixed_info;
                UINT size;
                // FixedFileInfo
                if (VerQueryValueA(version_data.data(), "\\", (LPVOID*)&fixed_info, &size))
                {
                    result.push_back("FixedFileInfo:");
                    // Отсюда уже можно вытащить FileVersion и ProductVersion
                    result.push_back(std::string("\tFile version: ") +
                                     std::to_string(fixed_info->dwFileVersionMS >> 16) + "." +
                                     std::to_string(fixed_info->dwFileVersionMS & 0xFFFF) + "." +
                                     std::to_string(fixed_info->dwFileVersionLS >> 16) + "." +
                                     std::to_string(fixed_info->dwFileVersionLS & 0xFFFF));
                    result.push_back(std::string("\tProduct version: ") +
                                     std::to_string(fixed_info->dwProductVersionMS >> 16) + "." +
                                     std::to_string(fixed_info->dwProductVersionMS & 0xFFFF) + "." +
                                     std::to_string(fixed_info->dwProductVersionLS >> 16) + "." +
                                     std::to_string(fixed_info->dwProductVersionLS & 0xFFFF));
                }

                // VarFileInfo
                // Получаем translation (свапнутое по uint16_t значение)
                struct LANGANDCODEPAGE
                {
                    WORD wLanguage;
                    WORD wCodePage;
                }* lpTranslate;
                VerQueryValueA(version_data.data(),
                               "\\VarFileInfo\\Translation",
                               (LPVOID*)&lpTranslate,
                               &size);

                // StringFileInfo
                std::string value_path = format(
                    "\\StringFileInfo\\%04X%04X\\", lpTranslate->wLanguage, lpTranslate->wCodePage);
                const std::list<std::string> parameters = {"Comments",
                                                           "CompanyName",
                                                           "FileDescription",
                                                           "FileVersion",
                                                           "InternalName",
                                                           "LegalCopyright",
                                                           "LegalTrademarks",
                                                           "OriginalFilename",
                                                           "ProductName",
                                                           "ProductVersion",
                                                           "PrivateBuild",
                                                           "SpecialBuild"};
                result.push_back("StringFileInfo:");
                for (std::list<std::string>::const_iterator it = parameters.begin();
                     it != parameters.end();
                     it++)
                {
                    char* value;
                    if (VerQueryValueA(version_data.data(),
                                       (value_path + *it).c_str(),
                                       (LPVOID*)&value,
                                       &size))
                    {
                        result.push_back("\t" + *it + ": " + std::string(value));
                    }
                }
            }
        }
        return result;
    }

    static std::list<std::wstring> getWinAppVersionW()
    {
        std::list<std::wstring> result;

        DWORD version_handle = 0;
        std::wstring app_name = getWinAppNameW();
        DWORD version_size = GetFileVersionInfoSizeW(app_name.c_str(), &version_handle);
        if (version_size)
        {
            DataPointer<uint8_t> version_data(version_size);
            if (GetFileVersionInfoW(
                    app_name.c_str(), version_handle, version_size, version_data.data()))
            {
                VS_FIXEDFILEINFO* fixed_info;
                UINT size;
                // FixedFileInfo
                if (VerQueryValueW(version_data.data(), L"\\", (LPVOID*)&fixed_info, &size))
                {
                    result.push_back(L"FixedFileInfo:");
                    // Отсюда уже можно вытащить FileVersion и ProductVersion
                    result.push_back(std::wstring(L"\tFile version: ") +
                                     std::to_wstring(fixed_info->dwFileVersionMS >> 16) + L"." +
                                     std::to_wstring(fixed_info->dwFileVersionMS & 0xFFFF) + L"." +
                                     std::to_wstring(fixed_info->dwFileVersionLS >> 16) + L"." +
                                     std::to_wstring(fixed_info->dwFileVersionLS & 0xFFFF));
                    result.push_back(std::wstring(L"\tProduct version: ") +
                                     std::to_wstring(fixed_info->dwProductVersionMS >> 16) + L"." +
                                     std::to_wstring(fixed_info->dwProductVersionMS & 0xFFFF) +
                                     L"." + std::to_wstring(fixed_info->dwProductVersionLS >> 16) +
                                     L"." +
                                     std::to_wstring(fixed_info->dwProductVersionLS & 0xFFFF));
                }

                // VarFileInfo
                // Получаем translation (свапнутое по uint16_t значение)
                struct LANGANDCODEPAGE
                {
                    WORD wLanguage;
                    WORD wCodePage;
                }* lpTranslate;
                VerQueryValueW(version_data.data(),
                               L"\\VarFileInfo\\Translation",
                               (LPVOID*)&lpTranslate,
                               &size);

                // StringFileInfo
                std::wstring value_path = format(L"\\StringFileInfo\\%04X%04X\\",
                                                 lpTranslate->wLanguage,
                                                 lpTranslate->wCodePage);
                const std::list<std::wstring> parameters = {L"Comments",
                                                            L"CompanyName",
                                                            L"FileDescription",
                                                            L"FileVersion",
                                                            L"InternalName",
                                                            L"LegalCopyright",
                                                            L"LegalTrademarks",
                                                            L"OriginalFilename",
                                                            L"ProductName",
                                                            L"ProductVersion",
                                                            L"PrivateBuild",
                                                            L"SpecialBuild"};
                result.push_back(L"StringFileInfo:");
                for (std::list<std::wstring>::const_iterator it = parameters.begin();
                     it != parameters.end();
                     it++)
                {
                    wchar_t* value;
                    if (VerQueryValueW(version_data.data(),
                                       (value_path + *it).c_str(),
                                       (LPVOID*)&value,
                                       &size))
                    {
                        result.push_back(L"\t" + *it + L": " + std::wstring(value));
                    }
                }
            }
        }
        return result;
    }
#endif  // _WIN32 _WIN64

    template <typename T>
    class DataPointer
    {
    private:
        T* m_data;
        size_t m_size;

    public:
        DataPointer(size_t count)
        {
            m_size = count;
            m_data = count ? new T[count] : nullptr;
        }
        ~DataPointer()
        {
            if (m_data)
                delete[] m_data;
        }
        T* data() const
        {
            return m_data;
        }
        size_t size() const
        {
            return m_size;
        }
    };

private:
    static void append(Result& dst, const Result& src)
    {
        for (Result::const_iterator it = src.begin(); it != src.end(); it++)
            dst.push_back(*it);
    }

    static void append(Result& dst, const StringType& src)
    {
        dst.push_back(src);
    }

    template <typename... Args>
    static std::string format(const std::string& format, Args... args)
    {
        int size = snprintf(NULL, 0, format.c_str(), args...) + 1;
        if (size > 0)
        {
            DataPointer<char> result(size);
            snprintf(result.data(), result.size(), format.c_str(), args...);
            return std::string(result.data());
        }
        return std::string();
    }

    template <typename... Args>
    static std::wstring format(const std::wstring& format, Args... args)
    {
        int size = swprintf(NULL, 0, format.c_str(), args...) + 1;
        if (size > 0)
        {
            DataPointer<wchar_t> result(size);
            swprintf(result.data(), size, format.c_str(), args...);
            return std::wstring(result.data());
        }
        return std::wstring();
    }

};  // VersionTest

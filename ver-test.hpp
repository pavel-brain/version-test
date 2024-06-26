#pragma once

#include <vector>
#include <string>
#include <stdio.h>

#if defined(_WIN32)
    #include <windows.h>
#endif

#ifdef QT_CORE_LIB
    // Для использования макроса QT_VERSION_STR
    #include <QtGlobal>
    // #warning "Add win32:LIBS += -lVersion"
#endif

class crosslib_Version
{
public:
//	crosslib_Version() {}

	static void test(std::vector<std::string> & list)
	{
		list.clear();
		char tmp[256];
		int sz;

		// Текущие дата и время
		snprintf(tmp, 255, "Date: %s", __DATE__);
		list.push_back(tmp);
		snprintf(tmp, 255, "Time: %s", __TIME__);
		list.push_back(tmp);

		// Версия языка С++
		snprintf(tmp, 255, "CPP version: %lu", __cplusplus);
		list.push_back(tmp);

		// Поддержка ANSI C
		#if defined(__STDC__)
			list.push_back("ANSI C compatible");
		#else
			list.push_back("ANSI C not compatible");
		#endif

		// Конфигурация исполяемого файла (Отладка / Релиз)
		bool debug_release = false;
		#if defined(QT_DEBUG) || defined(_DEBUG)
			list.push_back("Debug version of programm");
			debug_release = true;
		#endif
		#if defined(QT_RELEASE) || defined(QT_NDEBUG) || defined(RELEASE) || defined(NDEBUG)
			list.push_back("Release version of programm");
			debug_release = true;
		#endif
		if(!debug_release) list.push_back("Release or Debug not recognized");

		// Архитектура ОС (x32 / x64)
		sz = sizeof(int *);
		snprintf(tmp, 255, "Architecture: x%i", 8 * sz); list.push_back(tmp);

		// Проверки на Юникод
		#ifdef TCHAR
			sz = sizeof(TCHAR);
			snprintf(tmp, 255, "TCHAR size: %i", sz); list.push_back(tmp);
		#endif

		#if defined(UNICODE)
			list.push_back("Unicode presented");
		#else
			list.push_back("Unicode not presented");
		#endif

		// Платформа исполнения ОС
		#if defined(_WIN32) || defined(_WIN64)
			list.push_back("Platform: Windows");
		#endif
		#if defined(__linux__)
			list.push_back("Platform: Linux");
		#endif
		#if defined(__APPLE__)
			list.push_back("Platform: Macintosh");
		#endif
		#if defined(__ANDROID__)
			list.push_back("Platform: Android");
		#endif

		// Проверка среды (компилятора)
		#if defined(__BORLANDC__)
			snprintf(tmp, 255, "IDE: Embarcadero RAD Studio");	list.push_back(tmp);
			#ifdef INC_VCL
				snprintf(tmp, 256, "Framework: VCL. RTL v%i", RTLVersionC);  list.push_back(tmp);
			#endif
			#ifdef INC_FMX
				snprintf(tmp, 256, "Framework: FMX v%i, RTL v%i", FireMonkeyVersion, RTLVersionC); list.push_back(tmp);
			#endif
		#endif

		#if defined(QT_CORE_LIB)
			snprintf(tmp, 255, "IDE: QT %s", QT_VERSION_STR); list.push_back(tmp);
		#endif

		// ПРоверка версии компилятора
		#if defined(__BORLANDC__)
			snprintf(tmp, 255, "Compiler: C++Builder v%04X", __BORLANDC__);	list.push_back(tmp);
		#endif

		#if defined(__GNUC__)
            //snprintf(tmp, 255, "Compiler: GCC v%s", __VERSION__); list.push_back(tmp);
            //snprintf(tmp, 255, "Compiler: GCC v%i", __MINGW_GCC_VERSION); list.push_back(tmp);
			snprintf(tmp, 255, "Compiler: GCC v%i.%i.%i", __GNUC__, __GNUC_MINOR__, __GNUC_PATCHLEVEL__); list.push_back(tmp);
		#endif

		#if defined(Q_CC_MSVC)
			snprintf(tmp, 255, "Compiler: MSVC v%i", _MSC_VER); list.push_back(tmp);
		#endif

		// Версия программы извлеченная из недр винды
		#if defined(_WIN32) || defined(_WIN64)
			list.push_back("WIN AppVersion: " + getAppVersion());
        #endif

		// Версия программы заданная в QT
        #if defined(APP_VERSION)
			snprintf(tmp, 255, "Defined AppVersion: %s", APP_VERSION); list.push_back(tmp);
		#endif
	}

	//----------------------------------------------------------------------------
	#if defined(_WIN32) || defined(_WIN64)
	// Извлечение версии из недр винды
	static std::string getAppVersion()
	{
		char tmp[256] = "Undefined";

        DWORD  verHandle = 0;
        UINT   size      = 0;
        LPBYTE lpBuffer  = NULL;

#ifdef UNICODE
        wchar_t szVersionFile[MAX_PATH];
        GetModuleFileNameW(NULL, szVersionFile, MAX_PATH);
        DWORD  verSize   = GetFileVersionInfoSizeW( szVersionFile, &verHandle);
#else
        char szVersionFile[MAX_PATH];
        GetModuleFileNameA(NULL, szVersionFile, MAX_PATH);
        DWORD  verSize   = GetFileVersionInfoSizeA( szVersionFile, &verHandle);
#endif

        if (verSize) {
#ifdef UNICODE
            wchar_t * verData = new wchar_t[verSize];
            if (GetFileVersionInfoW( szVersionFile, verHandle, verSize, verData)) {
                if (VerQueryValueW(verData, L"\\", (VOID FAR* FAR*)&lpBuffer, &size)) {
#else
            char * verData = new char[verSize];
            if (GetFileVersionInfoA( szVersionFile, verHandle, verSize, verData)) {
                if (VerQueryValueA(verData, "\\", (VOID FAR* FAR*)&lpBuffer, &size)) {
#endif
					if (size) {
						VS_FIXEDFILEINFO *verInfo = (VS_FIXEDFILEINFO *)lpBuffer;
						if (verInfo->dwSignature == 0xfeef04bd) {
							// Doesn't matter if you are on 32 bit or 64 bit,
							// DWORD is always 32 bits, so first two revision numbers
							// come from dwFileVersionMS, last two come from dwFileVersionLS
							snprintf(tmp, 255, "%lu.%lu.%lu.%lu",
								( verInfo->dwFileVersionMS >> 16 ) & 0xffff,
								( verInfo->dwFileVersionMS >>  0 ) & 0xffff,
								( verInfo->dwFileVersionLS >> 16 ) & 0xffff,
								( verInfo->dwFileVersionLS >>  0 ) & 0xffff);
						}
					}
				}
			}
			delete[] verData;
		}
		return tmp;
	}
	#endif // _WIN

}; // crosslib_Version

#include <windows.h>
#include <wininet.h>
#include <cstdio>

#pragma comment(lib, "wininet.lib")

// Указатели на оригинальные функции из системной version.dll
HMODULE hOriginalDll = NULL;

typedef BOOL(WINAPI* pGetFileVersionInfoA)(LPCSTR, DWORD, DWORD, LPVOID);
typedef BOOL(WINAPI* pGetFileVersionInfoW)(LPCWSTR, DWORD, DWORD, LPVOID);
typedef DWORD(WINAPI* pGetFileVersionInfoSizeA)(LPCSTR, LPDWORD);
typedef DWORD(WINAPI* pGetFileVersionInfoSizeW)(LPCWSTR, LPDWORD);
typedef BOOL(WINAPI* pVerQueryValueA)(LPCVOID, LPCSTR, LPVOID*, PUINT);
typedef BOOL(WINAPI* pVerQueryValueW)(LPCVOID, LPCWSTR, LPVOID*, PUINT);
typedef BOOL(WINAPI* pGetFileVersionInfoExA)(DWORD, LPCSTR, DWORD, DWORD, LPVOID);
typedef BOOL(WINAPI* pGetFileVersionInfoExW)(DWORD, LPCWSTR, DWORD, DWORD, LPVOID);
typedef DWORD(WINAPI* pGetFileVersionInfoSizeExA)(DWORD, LPCSTR, LPDWORD);
typedef DWORD(WINAPI* pGetFileVersionInfoSizeExW)(DWORD, LPCWSTR, LPDWORD);

pGetFileVersionInfoA orig_GetFileVersionInfoA = nullptr;
pGetFileVersionInfoW orig_GetFileVersionInfoW = nullptr;
pGetFileVersionInfoSizeA orig_GetFileVersionInfoSizeA = nullptr;
pGetFileVersionInfoSizeW orig_GetFileVersionInfoSizeW = nullptr;
pVerQueryValueA orig_VerQueryValueA = nullptr;
pVerQueryValueW orig_VerQueryValueW = nullptr;
pGetFileVersionInfoExA orig_GetFileVersionInfoExA = nullptr;
pGetFileVersionInfoExW orig_GetFileVersionInfoExW = nullptr;
pGetFileVersionInfoSizeExA orig_GetFileVersionInfoSizeExA = nullptr;
pGetFileVersionInfoSizeExW orig_GetFileVersionInfoSizeExW = nullptr;

// Загружаем настоящую version.dll из System32
void LoadOriginalDll() {
    char sysPath[MAX_PATH];
    GetSystemDirectoryA(sysPath, MAX_PATH);
    strcat_s(sysPath, "\\version.dll");

    hOriginalDll = LoadLibraryA(sysPath);
    if (hOriginalDll) {
        orig_GetFileVersionInfoA = (pGetFileVersionInfoA)GetProcAddress(hOriginalDll, "GetFileVersionInfoA");
        orig_GetFileVersionInfoW = (pGetFileVersionInfoW)GetProcAddress(hOriginalDll, "GetFileVersionInfoW");
        orig_GetFileVersionInfoSizeA = (pGetFileVersionInfoSizeA)GetProcAddress(hOriginalDll, "GetFileVersionInfoSizeA");
        orig_GetFileVersionInfoSizeW = (pGetFileVersionInfoSizeW)GetProcAddress(hOriginalDll, "GetFileVersionInfoSizeW");
        orig_VerQueryValueA = (pVerQueryValueA)GetProcAddress(hOriginalDll, "VerQueryValueA");
        orig_VerQueryValueW = (pVerQueryValueW)GetProcAddress(hOriginalDll, "VerQueryValueW");
        orig_GetFileVersionInfoExA = (pGetFileVersionInfoExA)GetProcAddress(hOriginalDll, "GetFileVersionInfoExA");
        orig_GetFileVersionInfoExW = (pGetFileVersionInfoExW)GetProcAddress(hOriginalDll, "GetFileVersionInfoExW");
        orig_GetFileVersionInfoSizeExA = (pGetFileVersionInfoSizeExA)GetProcAddress(hOriginalDll, "GetFileVersionInfoSizeExA");
        orig_GetFileVersionInfoSizeExW = (pGetFileVersionInfoSizeExW)GetProcAddress(hOriginalDll, "GetFileVersionInfoSizeExW");
    }
}

// Экспортируем функции-переходники для игры
extern "C" {
    __declspec(dllexport) BOOL WINAPI GetFileVersionInfoA(LPCSTR lptstrFilename, DWORD dwHandle, DWORD dwLen, LPVOID lpData) {
        return orig_GetFileVersionInfoA ? orig_GetFileVersionInfoA(lptstrFilename, dwHandle, dwLen, lpData) : FALSE;
    }
    __declspec(dllexport) BOOL WINAPI GetFileVersionInfoW(LPCWSTR lptstrFilename, DWORD dwHandle, DWORD dwLen, LPVOID lpData) {
        return orig_GetFileVersionInfoW ? orig_GetFileVersionInfoW(lptstrFilename, dwHandle, dwLen, lpData) : FALSE;
    }
    __declspec(dllexport) DWORD WINAPI GetFileVersionInfoSizeA(LPCSTR lptstrFilename, LPDWORD lpdwHandle) {
        return orig_GetFileVersionInfoSizeA ? orig_GetFileVersionInfoSizeA(lptstrFilename, lpdwHandle) : 0;
    }
    __declspec(dllexport) DWORD WINAPI GetFileVersionInfoSizeW(LPCWSTR lptstrFilename, LPDWORD lpdwHandle) {
        return orig_GetFileVersionInfoSizeW ? orig_GetFileVersionInfoSizeW(lptstrFilename, lpdwHandle) : 0;
    }
    __declspec(dllexport) BOOL WINAPI VerQueryValueA(LPCVOID pBlock, LPCSTR lpSubBlock, LPVOID* lplpBuffer, PUINT puLen) {
        return orig_VerQueryValueA ? orig_VerQueryValueA(pBlock, lpSubBlock, lplpBuffer, puLen) : FALSE;
    }
    __declspec(dllexport) BOOL WINAPI VerQueryValueW(LPCVOID pBlock, LPCWSTR lpSubBlock, LPVOID* lplpBuffer, PUINT puLen) {
        return orig_VerQueryValueW ? orig_VerQueryValueW(pBlock, lpSubBlock, lplpBuffer, puLen) : FALSE;
    }
    __declspec(dllexport) BOOL WINAPI GetFileVersionInfoExA(DWORD dwFlags, LPCSTR lpwstrFilename, DWORD dwHandle, DWORD dwLen, LPVOID lpData) {
        return orig_GetFileVersionInfoExA ? orig_GetFileVersionInfoExA(dwFlags, lpwstrFilename, dwHandle, dwLen, lpData) : FALSE;
    }
    __declspec(dllexport) BOOL WINAPI GetFileVersionInfoExW(DWORD dwFlags, LPCWSTR lpwstrFilename, DWORD dwHandle, DWORD dwLen, LPVOID lpData) {
        return orig_GetFileVersionInfoExW ? orig_GetFileVersionInfoExW(dwFlags, lpwstrFilename, dwHandle, dwLen, lpData) : FALSE;
    }
    __declspec(dllexport) DWORD WINAPI GetFileVersionInfoSizeExA(DWORD dwFlags, LPCSTR lpwstrFilename, LPDWORD lpdwHandle) {
        return orig_GetFileVersionInfoSizeExA ? orig_GetFileVersionInfoSizeExA(dwFlags, lpwstrFilename, lpdwHandle) : 0;
    }
    __declspec(dllexport) DWORD WINAPI GetFileVersionInfoSizeExW(DWORD dwFlags, LPCWSTR lpwstrFilename, LPDWORD lpdwHandle) {
        return orig_GetFileVersionInfoSizeExW ? orig_GetFileVersionInfoSizeExW(dwFlags, lpwstrFilename, lpdwHandle) : 0;
    }
}

// Реальная проверка доступа в интернет
bool CheckInternet() {
    DWORD flags = 0;
    if (!InternetGetConnectedState(&flags, 0)) {
        return false;
    }
    // Проверяем реальный доступ к серверу (без кэша)
    return InternetCheckConnectionA("https://google.com", FLAG_ICC_FORCE_CONNECTION, 0) == TRUE;
}

// Поток проверки (нельзя делать сетевые запросы прямо внутри DllMain из-за Loader Lock)
DWORD WINAPI CheckThread(LPVOID lpParam) {
    if (!CheckInternet()) {
        MessageBoxW(
            NULL,
            L"Для запуска игры требуется подключение к интернету!",
            L"Ошибка подключения",
            MB_OK | MB_ICONERROR | MB_TOPMOST
        );
        ExitProcess(1);
    }
    return 0;
}

BOOL APIENTRY DllMain(HMODULE hModule, DWORD ul_reason_for_call, LPVOID lpReserved) {
    if (ul_reason_for_call == DLL_PROCESS_ATTACH) {
        DisableThreadLibraryCalls(hModule);
        LoadOriginalDll();
        
        HANDLE hThread = CreateThread(NULL, 0, CheckThread, NULL, 0, NULL);
        if (hThread) {
            CloseHandle(hThread);
        }
    }
    else if (ul_reason_for_call == DLL_PROCESS_DETACH) {
        if (hOriginalDll) {
            FreeLibrary(hOriginalDll);
        }
    }
    return TRUE;
}

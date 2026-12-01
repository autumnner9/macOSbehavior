// ==WindhawkMod==
// @id              steam-square-corners
// @name            Steam Square Corners Only
// @description     Forces square window corners and removes outer border only for Steam on Windows 11
// @version         1.5
// @author          autumnner9
// @include         steamwebhelper.exe
// @include         steam.exe
// @compilerOptions -ldwmapi
// ==/WindhawkMod==

#include <dwmapi.h>

#ifndef DWMWA_BORDER_COLOR
#define DWMWA_BORDER_COLOR 34
#endif

#ifndef DWMWA_COLOR_NONE
#define DWMWA_COLOR_NONE 0xFFFFFFFE
#endif

using DwmSetWindowAttribute_t = decltype(&DwmSetWindowAttribute);
DwmSetWindowAttribute_t DwmSetWindowAttribute_Original;

using ShowWindow_t = decltype(&ShowWindow);
ShowWindow_t ShowWindow_Original;

using SetWindowPos_t = decltype(&SetWindowPos);
SetWindowPos_t SetWindowPos_Original;

using CreateWindowExW_t = decltype(&CreateWindowExW);
CreateWindowExW_t CreateWindowExW_Original;

void ForceSquareCorners(HWND hwnd) {
    if (!hwnd || !IsWindow(hwnd)) return;
    DWM_WINDOW_CORNER_PREFERENCE pref = DWMWCP_DONOTROUND;
    COLORREF borderColor = DWMWA_COLOR_NONE;
    if (DwmSetWindowAttribute_Original) {
        DwmSetWindowAttribute_Original(hwnd, DWMWA_WINDOW_CORNER_PREFERENCE, &pref, sizeof(pref));
        DwmSetWindowAttribute_Original(hwnd, DWMWA_BORDER_COLOR, &borderColor, sizeof(borderColor));
    } else {
        DwmSetWindowAttribute(hwnd, DWMWA_WINDOW_CORNER_PREFERENCE, &pref, sizeof(pref));
        DwmSetWindowAttribute(hwnd, DWMWA_BORDER_COLOR, &borderColor, sizeof(borderColor));
    }
}

HRESULT WINAPI DwmSetWindowAttribute_Hook(HWND hwnd, DWORD dwAttribute, LPCVOID pvAttribute, DWORD cbAttribute) {
    if (dwAttribute == DWMWA_WINDOW_CORNER_PREFERENCE) {
        DWM_WINDOW_CORNER_PREFERENCE pref = DWMWCP_DONOTROUND;
        return DwmSetWindowAttribute_Original(hwnd, dwAttribute, &pref, sizeof(pref));
    }
    if (dwAttribute == DWMWA_BORDER_COLOR) {
        COLORREF borderColor = DWMWA_COLOR_NONE;
        return DwmSetWindowAttribute_Original(hwnd, dwAttribute, &borderColor, sizeof(borderColor));
    }
    return DwmSetWindowAttribute_Original(hwnd, dwAttribute, pvAttribute, cbAttribute);
}

HWND WINAPI CreateWindowExW_Hook(DWORD dwExStyle, LPCWSTR lpClassName, LPCWSTR lpWindowName, DWORD dwStyle, int X, int Y, int nWidth, int nHeight, HWND hWndParent, HMENU hMenu, HINSTANCE hInstance, LPVOID lpParam) {
    HWND hwnd = CreateWindowExW_Original(dwExStyle, lpClassName, lpWindowName, dwStyle, X, Y, nWidth, nHeight, hWndParent, hMenu, hInstance, lpParam);
    if (hwnd) ForceSquareCorners(hwnd);
    return hwnd;
}

BOOL WINAPI ShowWindow_Hook(HWND hwnd, int nCmdShow) {
    BOOL res = ShowWindow_Original(hwnd, nCmdShow);
    ForceSquareCorners(hwnd);
    return res;
}

BOOL WINAPI SetWindowPos_Hook(HWND hwnd, HWND hWndInsertAfter, int X, int Y, int cx, int cy, UINT uFlags) {
    BOOL res = SetWindowPos_Original(hwnd, hWndInsertAfter, X, Y, cx, cy, uFlags);
    if (!(uFlags & SWP_NOSIZE) || !(uFlags & SWP_NOMOVE) || (uFlags & SWP_FRAMECHANGED)) {
        ForceSquareCorners(hwnd);
    }
    return res;
}

BOOL CALLBACK EnumWindowsProc(HWND hwnd, LPARAM lParam) {
    DWORD pid = 0;
    GetWindowThreadProcessId(hwnd, &pid);
    if (pid == GetCurrentProcessId()) {
        ForceSquareCorners(hwnd);
    }
    return TRUE;
}

BOOL Wh_ModInit() {
    HMODULE hDwmapi = LoadLibraryW(L"dwmapi.dll");
    if (hDwmapi) {
        void* pDwmSet = (void*)GetProcAddress(hDwmapi, "DwmSetWindowAttribute");
        if (pDwmSet) {
            Wh_SetFunctionHook(pDwmSet, (void*)DwmSetWindowAttribute_Hook, (void**)&DwmSetWindowAttribute_Original);
        }
    }

    Wh_SetFunctionHook((void*)CreateWindowExW, (void*)CreateWindowExW_Hook, (void**)&CreateWindowExW_Original);
    Wh_SetFunctionHook((void*)ShowWindow, (void*)ShowWindow_Hook, (void**)&ShowWindow_Original);
    Wh_SetFunctionHook((void*)SetWindowPos, (void*)SetWindowPos_Hook, (void**)&SetWindowPos_Original);

    EnumWindows(EnumWindowsProc, 0);
    return TRUE;
}

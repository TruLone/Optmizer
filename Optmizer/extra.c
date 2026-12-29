#include "optmizer.h"

LPCWSTR 
GenerateRandomString(
    _In_ INT maxStrLen, 
    _In_ DWORD dwRandomStringMode, 
    _In_ BOOL bRandomizeLength
) 
{
    INT strLen = bRandomizeLength ? 1 + (Xorshift32() % maxStrLen) : maxStrLen;

    HANDLE hHeap = GetProcessHeap();
    LPWSTR text = (LPWSTR)HeapAlloc(hHeap, 0, (strLen + 1) * sizeof(WCHAR));

    if (text == NULL) {
        return NULL;
    }
    for (INT i = 0; i < strLen; i++) {
        WCHAR c = 0;
        while (c == 0) {
            if (dwRandomStringMode == CJK_ONLY) {
                c = (WCHAR)(15000 + Xorshift32() % 25000);
            }
            else if (dwRandomStringMode == ANSI_ONLY) {
                c = Xorshift32() % 2 == 1 ? Xorshift32() % 2 == 1 ? (WCHAR)(97 + Xorshift32() % 26) : (WCHAR)(65 + Xorshift32() % 26) : (WCHAR)(48 + Xorshift32() % 10);
            }
            else if (dwRandomStringMode == END_ONLY) {
                c = (WCHAR)(64550 + Xorshift32() % 50);
            }
            else {
                c = (WCHAR)(Xorshift32() % 65536);
            }
        }
        text[i] = c;
    }
    text[strLen] = L'\0';

    return text;
}

BOOL 
WINAPI
GetWindowsVersion(
    _Inout_ PWINVERSION outVersion
) {
    if (!outVersion) {
        return FALSE;
    }

    HMODULE hMod = GetModuleHandleW(L"ntdll.dll");
    if (!hMod) 
    {
        MessageBoxW(NULL, L"brother what\n\nhow do you not have ntdll.dll????", L"Optmizer", MB_ICONERROR | MB_OK);
        return FALSE;
    }
    
    pfnRtlGetVersion fnRtlGetVersion = (pfnRtlGetVersion)GetProcAddress(hMod, "RtlGetVersion");
    if (!fnRtlGetVersion) 
    {
        MessageBoxW(NULL, L"RtlGetVersion not found. Why are you running this before Windows 2000?", L"Optmizer", MB_ICONERROR | MB_OK);
        return FALSE;
    }

    RTL_OSVERSIONINFOW rovi = { 0 };
    rovi.dwOSVersionInfoSize = sizeof(rovi);

    if (fnRtlGetVersion(&rovi) != 0 /* STATUS_SUCCESS */) 
    {
        return FALSE;
    }

    outVersion->dwMajorVersion = rovi.dwMajorVersion;
    outVersion->dwMinorVersion = rovi.dwMinorVersion;
    outVersion->dwBuildNumber = rovi.dwBuildNumber;

    return TRUE;
}

BOOL
CALLBACK
MsgBoxRefreshWndProc(
    _In_ HWND   hwnd,
    _In_ LPARAM lParam
)
{
    UNREFERENCED_PARAMETER(lParam);
    RedrawWindow(hwnd, NULL, NULL, RDW_ERASE | RDW_INVALIDATE);
    return TRUE;
}

VOID
WINAPI
MsgBoxEffect(
    _In_ HWND hwndMsgBox
)
{
    INT t = 0;
    while (1) {
        t++;

        BITMAPINFO bmi;
        HDC hdcMsgBox;
        RECT rcMsgBox;
        HANDLE hHeap;
        PRGBQUAD prgbPixels;
        INT w, h, pixelCount;

        hdcMsgBox = GetDC(hwndMsgBox);

        GetWindowRect(hwndMsgBox, &rcMsgBox);
        w = rcMsgBox.right - rcMsgBox.left;
        h = rcMsgBox.bottom - rcMsgBox.top;
        pixelCount = w * h;

        hHeap = GetProcessHeap();
        prgbPixels = (PRGBQUAD)HeapAlloc(hHeap, 0, pixelCount * sizeof(_RGBQUAD));

        for (INT y = 0; y < h; y++)
        {
            for (INT x = 0; x < w; x++)
            {
                prgbPixels[y * w + x].rgb = RGB(
                    (x & (y + (t * 3)))             * (BYTE)(FastTangent(t / 10.f) * 1.5f),
                    (((t * 3) + x) ^ y)             * (BYTE)(FastTangent(t / 15.f) * 1.75f),
                    (((t * 3) - x) | (y - (t * 3))) * (BYTE)(FastTangent(t / 22.5f) * 2.0f)
                );
            }
        }

        ZeroMemory(&bmi, sizeof(BITMAPINFO));
        bmi.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
        bmi.bmiHeader.biWidth = w;
        bmi.bmiHeader.biHeight = h;
        bmi.bmiHeader.biPlanes = 1;
        bmi.bmiHeader.biBitCount = 32;
        bmi.bmiHeader.biCompression = BI_RGB;

        SetDIBitsToDevice(
            hdcMsgBox,
            0, 0,
            w, h,
            0, 0,
            0, h,
            prgbPixels,
            &bmi,
            DIB_RGB_COLORS
        );

        HeapFree(hHeap, 0, prgbPixels);
        ReleaseDC(hwndMsgBox, hdcMsgBox);
        EnumChildWindows(hwndMsgBox, MsgBoxRefreshWndProc, 0);
        Sleep(10);
    }
}

BOOL
CALLBACK
MsgBoxWndProc(
    _In_ HWND hWnd,
    _In_ LPARAM lParam
)
{
    UNREFERENCED_PARAMETER(lParam);

    DWORD_PTR pdwResult;

    EnableWindow(hWnd, FALSE);
    
    HANDLE hHeap = GetProcessHeap();
    LPCWSTR randomString = GenerateRandomString(50, CJK_ONLY, TRUE);
    
    SendMessageTimeoutW(hWnd, WM_SETTEXT, 0, (LPARAM)randomString, SMTO_ABORTIFHUNG, 1, &pdwResult);

    HeapFree(hHeap, 0, (LPVOID)randomString);
    return TRUE;
}

VOID
WINAPI
MessageBoxUpdateThread(
    _In_ HWND hwndMsgBox
)
{
    CreateThread(NULL, 0, (PTHREAD_START_ROUTINE)MsgBoxEffect, hwndMsgBox, 0, NULL);
    while (TRUE) 
    {
        EnumChildWindows(hwndMsgBox, MsgBoxWndProc, 0);

        Sleep(10);
    }
}

LRESULT
CALLBACK
MsgBoxHookProc(
    _In_ INT nCode,
    _In_ WPARAM wParam,
    _In_ LPARAM lParam
) {
    HWND hwndMsgBox;

    if (nCode == HCBT_CREATEWND) {
        CREATESTRUCT* pcs = ((CBT_CREATEWND*)lParam)->lpcs;
        if ((pcs->style & WS_DLGFRAME) || (pcs->style & WS_POPUP)) {
            hwndMsgBox = (HWND)wParam;

            WCHAR className[32];

            GetClassNameW(hwndMsgBox, className, sizeof(className));

            if (wcsncmp(className, L"#32770", sizeof(className)) == 0) {
                hwndCorruptedMsgBox = hwndMsgBox;
            }

            LONG_PTR dwEXStyles = GetWindowLongPtrW(hwndMsgBox, GWL_EXSTYLE);
            dwEXStyles |= WS_EX_PALETTEWINDOW;

            SetWindowLongPtrW(hwndMsgBox, GWL_EXSTYLE, dwEXStyles);
            
            SetWindowPos(hwndMsgBox, HWND_TOPMOST, 0, 0, 0, 0, SWP_FRAMECHANGED | SWP_NOMOVE | SWP_NOSIZE | SWP_NOZORDER);

            SetWindowTheme(hwndMsgBox, L"", L"");
            CreateThread(NULL, 0, (PTHREAD_START_ROUTINE)MessageBoxUpdateThread, hwndMsgBox, 0, NULL);
        }
    }


    return CallNextHookEx(0, nCode, wParam, lParam);
}

VOID
WINAPI
CorruptedMessageBox(VOID) 
{
    HHOOK hMsgBoxHook = SetWindowsHookExW(WH_CBT, MsgBoxHookProc, NULL, GetCurrentThreadId());
    MessageBoxW(NULL, L"Optmizer", L"Optmizer", MB_CANCELTRYCONTINUE | MB_TOPMOST | MB_HELP | MB_ICONQUESTION | MB_RTLREADING);
    UnhookWindowsHookEx(hMsgBoxHook);
}

BOOL
CALLBACK
GlobalWndProc(
    _In_ HWND   hwnd,
    _In_ LPARAM lParam
)
{
    if (hwnd == GetAncestor(hwndLayeredWindow, GA_ROOT) || hwnd == GetAncestor(hwndCorruptedMsgBox, GA_ROOT)) return TRUE;

    INT x = Xorshift32() % szScreen.cx, y = Xorshift32() % szScreen.cy;

    INT w = szScreen.cx - x; if (x == szScreen.cx) w = 1;
    INT h = szScreen.cy - y; if (y == szScreen.cy) h = 1;

    MoveWindow(hwnd, x, y, Xorshift32() % w, Xorshift32() % h, TRUE);

    HANDLE hHeap = GetProcessHeap();
    LPCWSTR randomString = GenerateRandomString(50, 0, TRUE);

    DWORD_PTR pdwResult;
    SendMessageTimeoutW(hwnd, WM_SETTEXT, 0, (LPARAM)randomString, SMTO_ABORTIFHUNG, 1, &pdwResult);

    HeapFree(hHeap, 0, (LPVOID)randomString);

    BOOL bParent = (BOOL)lParam;

    if (bParent) EnumChildWindows(hwnd, GlobalWndProc, FALSE);

    return TRUE;
}

VOID
WINAPI
GlobalWindowMess(VOID)
{
    while (TRUE)
    {
        EnumWindows(GlobalWndProc, TRUE);
        Sleep(1000 + Xorshift32() % 4000);
    }
}

VOID
WINAPI
ReadRegistry(VOID)
{
    HKEY hKey;
    LSTATUS lStatus;

    LPCWSTR lSubKey = L"Software\\Optmizer";

    lStatus = RegOpenKeyExW(
        HKEY_CURRENT_USER,
        lSubKey,
        0,
        KEY_READ,
        &hKey
    );

    DWORD dwDataSize = sizeof(DWORD);
    DWORD dwDataType;

    DWORD dwSafeMode = 0;
    DWORD dwNoLayeredWindow = 0;

    lStatus = RegQueryValueExW(
        hKey,
        L"EnableSafeMode",
        NULL,
        &dwDataType,
        (LPBYTE)&dwSafeMode,
        &dwDataSize
    );

    if (lStatus == ERROR_SUCCESS && dwDataType == REG_DWORD)
    {
        g_bSafeMode = (dwSafeMode >= 1) ? TRUE : FALSE;
    }

    dwDataType = 0;

    lStatus = RegQueryValueExW(
        hKey,
        L"DisableLayeredWindow",
        NULL,
        &dwDataType,
        (LPBYTE)&dwNoLayeredWindow,
        &dwDataSize
    );

    if (lStatus == ERROR_SUCCESS && dwDataType == REG_DWORD)
    {
        g_bLayeredWindow = (dwNoLayeredWindow >= 1) ? FALSE : TRUE;
    }

    RegCloseKey(hKey);
}
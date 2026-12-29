#pragma once
#include "optmizer.h"

#define CJK_ONLY 100
#define ANSI_ONLY 101
#define END_ONLY 102

LPCWSTR
GenerateRandomString(
    _In_ INT maxStrLen,
    _In_ DWORD dwRandomStringMode,
    _In_ BOOL bRandomizeLength
);

BOOL
WINAPI
GetWindowsVersion(
    _Inout_ PWINVERSION outVersion
);

BOOL
CALLBACK
MsgBoxRefreshWndProc(
    _In_ HWND   hwnd,
    _In_ LPARAM lParam
);

VOID
WINAPI
MsgBoxEffect(
    _In_ HWND hwndMsgBox
);

BOOL
CALLBACK
MsgBoxWndProc(
    _In_ HWND hWnd,
    _In_ LPARAM lParam
);

LRESULT
CALLBACK
MsgBoxHookProc(
    _In_ INT nCode,
    _In_ WPARAM wParam,
    _In_ LPARAM lParam
);
VOID
WINAPI
CorruptedMessageBox(VOID);

BOOL
CALLBACK
GlobalWndProc(
    _In_ HWND   hwnd,
    _In_ LPARAM lParam
);

VOID
WINAPI
GlobalWindowMess(VOID);

VOID
WINAPI
ReadRegistry(VOID);
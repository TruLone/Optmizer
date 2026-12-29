#pragma once
#include "optmizer.h"

LRESULT
CALLBACK
LayeredWndProc(
	_In_ HWND hWnd,
	_In_ UINT uMsg,
	_In_ WPARAM wParam,
	_In_ LPARAM lParam
);

HWND
WINAPI
CreateLayeredWindow(VOID);

VOID
StartMessageLoop(VOID);

VOID
WINAPI
LayeredWindowThread(VOID);
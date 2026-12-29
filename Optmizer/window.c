#include "optmizer.h"

LRESULT
CALLBACK
LayeredWndProc(
	_In_ HWND hWnd,
	_In_ UINT uMsg,
	_In_ WPARAM wParam,
	_In_ LPARAM lParam
)
{
	switch (uMsg)
	{
	default:
		return DefWindowProc(hWnd, uMsg, wParam, lParam);
	case WM_CREATE:
	{
		HMODULE hUser32 = GetModuleHandleW(L"user32.dll");
		if (!hUser32)
		{
			MessageBoxW(0, L"brother what how do you not have user32.dll", L"Optmizer", MB_ICONERROR | MB_OK);
		}
		else
		{
			pfnSetWindowDisplayAffinity fnSetWindowDisplayAffinity =
				(pfnSetWindowDisplayAffinity)GetProcAddress(hUser32, "SetWindowDisplayAffinity");

			if (fnSetWindowDisplayAffinity)
			{
				fnSetWindowDisplayAffinity(hWnd, 0x00000011 /* WDA_EXCLUDEFROMCAPTURE */);
			}
		}

		HMODULE hDWMAPI = LoadLibraryW(L"dwmapi.dll");
		if (hDWMAPI) 
		{
			pfnDwmEnableComposition pDwmEnableComposition =
				(pfnDwmEnableComposition)GetProcAddress(hDWMAPI, "DwmEnableComposition");
			HRESULT hResult = pDwmEnableComposition(0 /* disable composition */);
		}
		FreeLibrary(hDWMAPI);

		return 0;
	}
	case WM_DISPLAYCHANGE:	// if the resolution gets changed through whatever means
	{
		EnterCriticalSection(&g_csRenderLock);
	
		FreeRenderBuffers();
		InitRenderBuffers();

		RECT rcVirtual = GetVirtualScreen();
	
		SetWindowPos(
			hWnd,
			HWND_TOPMOST,
			rcVirtual.left,
			rcVirtual.top,
			szScreen.cx,
			szScreen.cy,
			SWP_NOREDRAW | SWP_ASYNCWINDOWPOS
		);
	
		LeaveCriticalSection(&g_csRenderLock);
		return 0;
	}
	case WM_DESTROY:
	case WM_CLOSE:
	case WM_QUIT:
		return CALLBACK_NULL;
	}
}

HWND
WINAPI
CreateLayeredWindow(VOID) {
	LPCWSTR wndClassName = L"Optmized煙霧Window";
	WNDCLASSW wcWindowClass = { 0 };
	HMODULE hInstance = GetModuleHandle(NULL);
	HWND hLayeredWnd;

	wcWindowClass.lpfnWndProc = LayeredWndProc;
	wcWindowClass.hInstance = hInstance;
	wcWindowClass.lpszClassName = wndClassName;
	wcWindowClass.hCursor = LoadCursor(NULL, IDC_ARROW);

	RegisterClass(&wcWindowClass);

	hLayeredWnd = CreateWindowExW(
		WS_EX_LAYERED | WS_EX_TOPMOST | WS_EX_TRANSPARENT | WS_EX_TOOLWINDOW,
		wndClassName,
		L"OptmizerShaderWindow",
		WS_VISIBLE,
		0, 0, szScreen.cx, szScreen.cy,
		NULL, NULL, hInstance, NULL
	);

	if (!hLayeredWnd) 
	{
		MessageBoxW(NULL, L"Failed to create layered window!", L"Optmizer", MB_OK | MB_ICONERROR);
	}

	ShowWindow(hLayeredWnd, SW_SHOW); SetWindowPos(hLayeredWnd, HWND_TOPMOST, 0, 0, 0, 0, SWP_NOSIZE | SWP_NOMOVE | SWP_ASYNCWINDOWPOS);

	return hLayeredWnd;
}

VOID
StartMessageLoop(VOID) 
{
	MSG Msg;

	while (TRUE) 
	{
		if (PeekMessage(&Msg, hwndLayeredWindow, 0, 0, PM_REMOVE)) TranslateMessage(&Msg); DispatchMessage(&Msg);
		SetWindowPos(hwndLayeredWindow, HWND_TOPMOST, 0, 0, 0, 0, SWP_NOSIZE | SWP_NOMOVE | SWP_ASYNCWINDOWPOS); ShowWindow(hwndLayeredWindow, SW_SHOW);
	}
}

VOID
WINAPI
LayeredWindowThread(VOID)
{
	hwndLayeredWindow = CreateLayeredWindow();
	StartMessageLoop();
}
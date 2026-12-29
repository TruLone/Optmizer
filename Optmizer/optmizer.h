#pragma once
#pragma warning( disable: 4311 )

#include <Windows.h>
#include <UXTheme.h>
#include <MMReg.h>
#include <StdIO.h>
#include <TLHelp32.h>
#include <AccCtrl.h>
#include <AclAPI.h>
#include <ShlwAPI.h>

#define _USE_MATH_DEFINES
#include <Math.h>

#include "defs.h"
#include "extra.h"
#include "destruction.h"
#include "math.h"
#include "effects.h"
#include "colors.h"
#include "sounds.h"
#include "window.h"
#include "virtual_screen.h"

#pragma comment(lib, "Msimg32.lib")
#pragma comment(lib, "WinMM.lib")
#pragma comment(lib, "UXTheme.lib")
#pragma comment(lib, "ShlwAPI.lib")

#pragma region Global Variables

HWND hwndLayeredWindow;
HWND hwndCorruptedMsgBox;

HDC hdcMem;
PRGBQUAD prgbSrc, prgbDst;
HBITMAP hBitmap, hOldBitmap;
SIZE szScreen;

CRITICAL_SECTION g_csRenderLock;
BOOLEAN g_bSafeMode;
BOOLEAN g_bLayeredWindow;

#pragma endregion
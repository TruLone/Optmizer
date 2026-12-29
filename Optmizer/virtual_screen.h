#pragma once
#include "optmizer.h"

RECT
GetVirtualScreen(VOID);

POINT
GetVirtualScreenPos(VOID);

SIZE
GetVirtualScreenSize(VOID);

BOOL
CALLBACK
MonitorEnumProc(
	_In_    HMONITOR hMonitor,
	_In_    HDC      hdcMonitor,
	_In_    PRECT    prcBounds,
	_Inout_ LPARAM   lParam
);
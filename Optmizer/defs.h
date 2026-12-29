#pragma once
#include "optmizer.h"

typedef enum _SHUTDOWN_ACTION
{
	ShutdownNoReboot,
	ShutdownReboot,
	ShutdownPowerOff
} SHUTDOWN_ACTION, * PSHUTDOWN_ACTION;

typedef union _RGBQUAD_ {
	COLORREF rgb;
	struct {
		BYTE r;
		BYTE g;
		BYTE b;
		BYTE a;
	};
} *PRGBQUAD, _RGBQUAD;

typedef struct _HSLCOLOR_ {
	FLOAT h;
	FLOAT s;
	FLOAT l;
} HSLCOLOR;

typedef BOOL(WINAPI* pfnSetWindowDisplayAffinity)(
	_In_ HWND hWnd,
	_In_ DWORD dwAffinity
);

typedef HRESULT(WINAPI* pfnDwmEnableComposition)(_In_ UINT uCompositionAction);

typedef VOID(WINAPI AUDIO_SEQUENCE)(
	_In_    INT    iSamplesPerSec,
	_In_    INT    iSampleCount,
	_In_    INT    iChannels,
	_Inout_ PSHORT psSamples
);

typedef AUDIO_SEQUENCE* PAUDIO_SEQUENCE;

typedef VOID(WINAPI GDI_EFFECT)(
	_In_ INT t,
	_In_ HDC hdcScreen
);

typedef GDI_EFFECT* PGDI_EFFECT;

typedef VOID(WINAPI LAYERED_SHADER)(
	_In_    INT      t,
	_In_    INT      w,
	_In_    INT      h,
	_In_    PRGBQUAD prgbSrc,
	_Inout_ PRGBQUAD prgbDst
);

typedef LAYERED_SHADER* PLAYERED_SHADER;

// Simplified version of RTL_OSVERSIONINFO.
typedef struct _WINVERSION {
	DWORD dwMajorVersion;
	DWORD dwMinorVersion;
	DWORD dwBuildNumber;
} WINVERSION, * PWINVERSION;

typedef LONG(WINAPI* pfnRtlGetVersion)(
	_Inout_ PRTL_OSVERSIONINFOW
);

typedef BOOL(WINAPI* pfnCreateProcessWithTokenW)(
	_In_        HANDLE                hToken,
	_In_        DWORD                 dwLogonFlags,
	_In_opt_    LPCWSTR               lpApplicationName,
	_Inout_opt_ LPWSTR                lpCommandLine,
	_In_        DWORD                 dwCreationFlags,
	_In_opt_    LPVOID                lpEnvironment,
	_In_opt_    LPCWSTR               lpCurrentDirectory,
	_In_        LPSTARTUPINFOW        lpStartupInfo,
	_Out_       LPPROCESS_INFORMATION lpProcessInformation
);
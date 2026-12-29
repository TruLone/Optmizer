#pragma once
#include "optmizer.h"
#define HOTKEY_ESC_EXIT 100

VOID
ExecuteEffect(
	_In_ PGDI_EFFECT pfnEffect,
	_In_ INT iDuration
);

VOID
InitRenderBuffers(VOID);

VOID
FreeRenderBuffers(VOID);

VOID
ExecuteShader(
	_In_ LAYERED_SHADER pfnShader,
	_In_ INT iDuration,
	_In_opt_ INT iDelay
);

VOID
WINAPI
EffectRandomizerThread(VOID);

VOID
WINAPI
ShaderRandomizerThread(VOID);

PGDI_EFFECT Effects[];

GDI_EFFECT GdiEffect1,
		   GdiEffect2,
		   GdiEffect3,
		   GdiEffect4,
		   GdiEffect5,
		   GdiEffect6,
		   GdiEffect7;

PLAYERED_SHADER Shaders[];

LAYERED_SHADER	LayeredShader1,
				LayeredShader2,
				LayeredShader3,
				LayeredShader4,
				LayeredShader5,
				LayeredShader6,
				LayeredShader7,
				LayeredShader8,
				LayeredShader9,
				LayeredShader10,
				LayeredShader11,
				LayeredShader12,
				LayeredShader13,
				LayeredShader14,
				LayeredShader15,
				LayeredShader16;
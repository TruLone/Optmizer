#pragma once
#include "optmizer.h"

#define M_PIf 3.1415927f

#define M_PI_SQf 9.869604f

#define M_TAUf 6.2831855f

#define M_PI_2f 1.57079635f

VOID
SXorshift32(
	_In_ DWORD dwSeed
);

DWORD
Xorshift32(VOID);

VOID
Reflect2D(
	_Inout_ PINT x,
	_Inout_ PINT y,
	_In_     INT w,
	_In_     INT h
);

FLOAT
FastSine(
	_In_ FLOAT f
);

FLOAT
FastCosine(
	_In_ FLOAT f
);

FLOAT
FastTangent(
	_In_ FLOAT f
);

VOID
Rotate2D(
	_Inout_ PFLOAT x,
	_Inout_ PFLOAT y,
	_In_ FLOAT cex,
	_In_ FLOAT cey,
	_In_ FLOAT fAngle
);

VOID
InitializeLookupTable(VOID);

#define FRAC(x) ((x) - floorf(x))
#define Phase(t, freq, sampleCount) \
    (FRAC((FLOAT)(freq) * (FLOAT)(t) / (FLOAT)(sampleCount)))

#define SineWave(t, freq, sampleCount) \
    FastSine(M_TAUf * Phase(t, freq, sampleCount))

#define CosineWave(t, freq, sampleCount) \
    FastCosine(M_TAUf * Phase(t, freq, sampleCount))

#define SquareWave(t, freq, sampleCount) \
    (((BYTE)(250.f * Phase(t, freq, sampleCount)) % 2) == 0 ? 1.f : -1.f)

#define SawtoothWave(t, freq, sampleCount) \
    (2.f * Phase(t, freq, sampleCount) - 1.f)

#define FallingSaw(t, freq, sampleCount) \
    (1.f - 2.f * Phase(t, freq, sampleCount))

#define TriangleWave(t, freq, sampleCount) \
    (4.f * fabsf(Phase(t, freq, sampleCount) - 0.5f) - 1.f)

#define FMWave(t, freq, sampleCount, modFreq, modIndex) \
    FastSine(M_TAUf * Phase(t, freq, sampleCount) \
        + (FLOAT)(modIndex) * FastSine(M_TAUf * (FLOAT)(modFreq) * (FLOAT)(t) / (FLOAT)(sampleCount)))
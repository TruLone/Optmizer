#include "optmizer.h"

DWORD xs;
static FLOAT sfLookupTable[4096];

VOID
SXorshift32(
	_In_ DWORD dwSeed
)
{
	xs = dwSeed;
}

DWORD
Xorshift32(VOID)
{
	xs ^= xs << 13;
	xs ^= xs >> 17;
	xs ^= xs << 5;

	return xs;
}

VOID
Reflect2D(
	_Inout_ PINT x,
	_Inout_ PINT y,
	_In_     INT w,
	_In_     INT h
)
{
#define Reflect( v, maxv ) ( abs( v ) / ( maxv ) % 2 ? ( maxv ) - abs( v ) % ( maxv ) : abs( v ) % ( maxv ) );
	*x = Reflect(*x, w - 1);
	*y = Reflect(*y, h - 1);
#undef Reflect
}

FLOAT
FastSine(
	_In_ FLOAT f
)
{
	INT i = (INT)(f / (2.f * M_PIf) * (FLOAT)_countof(sfLookupTable));
	return sfLookupTable[i % _countof(sfLookupTable)];
}

FLOAT
FastCosine(
	_In_ FLOAT f
)
{
	return FastSine(f + M_PIf / 2.f);
}

FLOAT
FastTangent(
	_In_ FLOAT f
)
{
	FLOAT fSine = FastSine(f);
	FLOAT fCosine = FastCosine(f);

	if (fCosine == 0.0f) return 1.633e+16f;
	return fSine / fCosine;
}

VOID
Rotate2D(
	_Inout_ PFLOAT x,
	_Inout_ PFLOAT y,
	_In_ FLOAT cex,
	_In_ FLOAT cey,
	_In_ FLOAT fAngle
) {
	FLOAT dx = *x - cex;
	FLOAT dy = *y - cey;
	FLOAT c = FastCosine(fAngle);
	FLOAT s = FastSine(fAngle);

	*x = (dx * c - dy * s) + cex;
	*y = (dx * s + dy * c) + cey;
}

VOID
InitializeLookupTable(VOID)
{
	for (INT i = 0; i < _countof(sfLookupTable); i++)
		sfLookupTable[i] = sinf((FLOAT)i / (FLOAT)_countof(sfLookupTable) * M_PIf * 2.f);
}
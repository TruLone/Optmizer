#pragma once
#include "optmizer.h"

HSLCOLOR
RGBToHSL(
	_In_ _RGBQUAD rgb
);

_RGBQUAD
HSLToRGB(
	_In_ HSLCOLOR hsl
);
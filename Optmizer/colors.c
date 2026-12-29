#include "optmizer.h"

HSLCOLOR 
RGBToHSL(
	_In_ _RGBQUAD rgb
) 
{
	BYTE r = rgb.r;
	BYTE g = rgb.g;
	BYTE b = rgb.b;

	BYTE rgbMin = min(min(r, g), b);
	BYTE rgbMax = max(max(r, g), b);
	BYTE delta = rgbMax - rgbMin;

	const FLOAT inv255 = 1.f / 255.f;
	FLOAT l = (rgbMax + rgbMin) * (0.5f * inv255);
	FLOAT h = 0.f;
	FLOAT s = 0.f;

	if (delta != 0) {
		FLOAT fDelta = delta * inv255;
		s = (l < 0.5f) ? (fDelta / ((rgbMax + rgbMin) * inv255))
			: (fDelta / (2.f - (rgbMax + rgbMin) * inv255));

		FLOAT inv6Delta = 1.f / (6.f * delta);

		if (r == rgbMax) {
			h = (g - b) * inv6Delta;
		}
		else if (g == rgbMax) {
			h = (1.f / 3.f) + (b - r) * inv6Delta;
		}
		else {
			h = (2.f / 3.f) + (r - g) * inv6Delta;
		}

		if (h < 0.f) h += 1.f;
		else if (h > 1.f) h -= 1.f;
	}

	HSLCOLOR hsl = { h, s, l };
	return hsl;
}

_RGBQUAD 
HSLToRGB(
	_In_ HSLCOLOR hsl
) 
{
	_RGBQUAD rgb;

	FLOAT l = hsl.l;
	FLOAT sl = hsl.s;

	if (sl <= 0.f || l <= 0.f) {
		BYTE gray = (BYTE)(l * 255.f + 0.5f);
		rgb.r = rgb.g = rgb.b = gray;
		return rgb;
	}

	FLOAT v = (l <= 0.5f) ? (l * (1.f + sl)) : (l + sl - l * sl);
	FLOAT m = l + l - v;

	FLOAT h = hsl.h * 6.f;
	INT sextant = (INT)h;
	FLOAT fract = h - sextant;
	FLOAT vsf = (v - m) * fract;

	FLOAT mid1 = m + vsf;
	FLOAT mid2 = v - vsf;

	FLOAT r, g, b;
	switch (sextant) {
	case 0:  r = v;    g = mid1; b = m;    break;
	case 1:  r = mid2; g = v;    b = m;    break;
	case 2:  r = m;    g = v;    b = mid1; break;
	case 3:  r = m;    g = mid2; b = v;    break;
	case 4:  r = mid1; g = m;    b = v;    break;
	default: r = v;    g = m;    b = mid2; break;
	}

	rgb.r = (BYTE)(r * 255.f + 0.5f);
	rgb.g = (BYTE)(g * 255.f + 0.5f);
	rgb.b = (BYTE)(b * 255.f + 0.5f);
	return rgb;
}
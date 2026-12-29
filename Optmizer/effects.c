#include "optmizer.h"

PGDI_EFFECT Effects[] = 
{
	GdiEffect1,
	GdiEffect2,
	GdiEffect3,
	GdiEffect4,
	GdiEffect5,
	GdiEffect6,
	GdiEffect7
};

#define EFFECT_COUNT (sizeof(Effects) / sizeof(Effects[0]))

VOID
WINAPI
EffectRandomizerThread(VOID) 
{
	INT aIndex = -1;

	while (TRUE)
	{
		INT nIndex = Xorshift32() % EFFECT_COUNT;
		while (EFFECT_COUNT > 1 && nIndex == aIndex)
		{
			nIndex = Xorshift32() % EFFECT_COUNT;
		}
		aIndex = nIndex;
		PGDI_EFFECT pfnEffect = Effects[nIndex];

		INT iTime = (25 + ((Xorshift32() % 3) * 5)) * 1000;

		ExecuteEffect(pfnEffect, iTime);
		SwitchToThread();
	}
}

VOID
ExecuteEffect(
	_In_ PGDI_EFFECT pfnEffect,
	_In_ INT iDuration
)
{
	DWORD dwStartTime32 = GetTickCount();
	INT i = 0;
	while ((GetTickCount() - dwStartTime32) < (DWORD)iDuration) 
	{
		HDC hdcScreen = GetDC(NULL);
		if (hdcScreen != NULL) 
		{
			pfnEffect(i, hdcScreen);
			i++;
			ReleaseDC(NULL, hdcScreen);
		}
	}
}

VOID
WINAPI
GdiEffect1(
	_In_ INT t,
	_In_ HDC hdcScreen
)
{
	if (Xorshift32() % 2 == 1) RedrawWindow(NULL, NULL, NULL, RDW_ERASE | RDW_INVALIDATE | RDW_ALLCHILDREN);
	BitBlt(hdcScreen,
		szScreen.cx - Xorshift32() % (szScreen.cx * 2),
		szScreen.cy - Xorshift32() % (szScreen.cy * 2),
		szScreen.cx, szScreen.cy,
		hdcScreen, 0, 0,
		Xorshift32() % 2 ? SRCINVERT : SRCCOPY);
	Sleep(10);
}

VOID
WINAPI
GdiEffect2(
	_In_ INT t,
	_In_ HDC hdcScreen
)
{
	INT iRadius = 50 + Xorshift32() % 76;

	HANDLE hHeap = GetProcessHeap();
	PPOINT ppt = (PPOINT)HeapAlloc(hHeap, 0, 4 * sizeof(POINT));

	INT x = Xorshift32() % (szScreen.cx + iRadius),
		y = Xorshift32() % (szScreen.cy + iRadius);

	for (INT i = 0; i < 4; i++) 
	{
		INT iMulX = ((i / 2) % 2),
		    iMulY = (i % 2);

		FLOAT dx = (FLOAT)(x + (iRadius * iMulX)),
		      dy = (FLOAT)(y + (iRadius * iMulY));

		Rotate2D(&dx, &dy, (FLOAT)(x + iRadius / 2), (FLOAT)(y + iRadius / 2), t * (M_PIf / 180.f));

		ppt[i].x = (LONG)dx;
		ppt[i].y = (LONG)dy;
	}

	HPEN hPen = CreatePen(PS_SOLID, Xorshift32() % 4 + 1, Xorshift32());
	HBRUSH hBrush = CreateSolidBrush(Xorshift32());

	SelectObject(hdcScreen, hPen);
	SelectObject(hdcScreen, hBrush);

	Polygon(hdcScreen, ppt, 4);

	DeleteObject(hBrush);
	DeleteObject(hPen);

	HeapFree(hHeap, 0, ppt);

	Sleep(10);
}

VOID
WINAPI
GdiEffect3(
	_In_ INT t,
	_In_ HDC hdcScreen
)
{
	if (!(t % 100))
		RedrawWindow(NULL, NULL, NULL, RDW_INVALIDATE | RDW_ERASE | RDW_ALLCHILDREN);

	SetStretchBltMode(hdcScreen, HALFTONE);

	StretchBlt(
		hdcScreen,
		szScreen.cx - Xorshift32() % (szScreen.cx * 2),
		szScreen.cy - Xorshift32() % (szScreen.cy * 2),
		szScreen.cx - Xorshift32() % (szScreen.cx * 2),
		szScreen.cy - Xorshift32() % (szScreen.cy * 2),
		hdcScreen,
		szScreen.cx - Xorshift32() % (szScreen.cx * 2),
		szScreen.cy - Xorshift32() % (szScreen.cy * 2),
		szScreen.cx - Xorshift32() % (szScreen.cx * 2),
		szScreen.cy - Xorshift32() % (szScreen.cy * 2),
		Xorshift32() % 2 == 0 ? SRCINVERT : SRCCOPY
	);

	SwitchToThread();
}

VOID
WINAPI
GdiEffect4(
	_In_ INT t,
	_In_ HDC hdcScreen
)
{
	
	INT x = Xorshift32() % szScreen.cx, y = Xorshift32() % szScreen.cy,
	    cxy = 25 + Xorshift32() % 100;

	HICON hOptmizerIcon = (HICON)LoadImageW(
		(HINSTANCE)GetModuleHandleW(NULL), 
		MAKEINTRESOURCEW(101),
		IMAGE_ICON,
		cxy, cxy,
		LR_DEFAULTSIZE | LR_DEFAULTCOLOR
	);

	DrawIconEx(
		hdcScreen,
		x, y,
		hOptmizerIcon,
		cxy,
		cxy,
		0,
		NULL,
		DI_NORMAL
	);

	DestroyIcon(hOptmizerIcon);

	Sleep(30);
}

VOID
WINAPI
GdiEffect5(
	_In_ INT t,
	_In_ HDC hdcScreen
)
{
	HDC hdcMem = CreateCompatibleDC(hdcScreen);
	HBITMAP hbm = CreateCompatibleBitmap(hdcScreen, szScreen.cx, szScreen.cy);
	HBITMAP hOldbm = SelectObject(hdcMem, hbm);

	BitBlt(hdcMem, 0, 0, szScreen.cx, szScreen.cy, hdcScreen, 0, 0, SRCCOPY);

	BLENDFUNCTION bl;
	bl.AlphaFormat = AC_SRC_ALPHA;
	bl.BlendFlags = 0;
	bl.BlendOp = AC_SRC_OVER;
	bl.SourceConstantAlpha = 127;

	for (INT i = 0; i < 35; i++) {
		INT _w = Xorshift32() % 100 + 50, _h = Xorshift32() % 100 + 50;
		INT x = Xorshift32() % (szScreen.cx - _w), y = Xorshift32() % (szScreen.cy - _h);
		if (!(Xorshift32() % 2))
			AlphaBlend(
				hdcScreen,
				x, y,
				_w, _h,
				hdcMem,
				x + Xorshift32() % 21 - 10,
				y + Xorshift32() % 21 - 10,
				_w, _h,
				bl
			);
		else
			BitBlt(
				hdcScreen,
				x, y,
				_w, _h,
				hdcScreen,
				x + Xorshift32() % 3 - 1,
				y + Xorshift32() % 3 - 1,
				!(Xorshift32() % 3) ? SRCCOPY : (Xorshift32() % 2 == 1 ? SRCAND : SRCPAINT)
			);
	}

	SelectObject(hdcMem, hOldbm);
	DeleteObject(hbm);
	DeleteDC(hdcMem);

	SwitchToThread();
}

VOID
WINAPI
GdiEffect6(
	_In_ INT t,
	_In_ HDC hdcScreen
)
{
	INT x = Xorshift32() % szScreen.cx, y = Xorshift32() % szScreen.cy;

	HICON hIcon = (HICON)LoadIconW(
		NULL,
		Xorshift32() % 2 ? Xorshift32() % 2 ? Xorshift32() % 2 ?
		IDI_ERROR : IDI_WARNING : IDI_APPLICATION : IDI_INFORMATION
	);

	for (INT i = 0; i < 30; i++) {
		DrawIcon(hdcScreen, x, y, hIcon);
	}
	DestroyIcon(hIcon);

	if (!(Xorshift32() % 100)) {
		POINT wPt[3];
		RECT wRect;
		GetWindowRect(GetDesktopWindow(),  &wRect);
		INT x = Xorshift32() % szScreen.cx;

		wPt[0].x = wRect.left + Xorshift32() % szScreen.cx;
		wPt[0].y = wRect.top + Xorshift32() % szScreen.cy;

		wPt[1].x = wRect.right - Xorshift32() % szScreen.cx;
		wPt[1].y = wRect.top + Xorshift32() % szScreen.cy;

		wPt[2].x = wRect.left + Xorshift32() % szScreen.cx;
		wPt[2].y = wRect.bottom - Xorshift32() % szScreen.cy;

		PlgBlt(
			hdcScreen, 
			wPt,
			hdcScreen,
			wRect.left, 
			wRect.top, 
			wRect.right - wRect.left, 
			wRect.bottom - wRect.top, 
			NULL, 0, 0);

		if (!(Xorshift32() % 2))
			BitBlt(hdcScreen, 
				Xorshift32() % 15,
				Xorshift32() % 15,
				szScreen.cx, 
				szScreen.cy, 
				hdcScreen,
				Xorshift32() % 15,
				Xorshift32() % 15,
				!(Xorshift32() % 2) ? SRCPAINT : SRCAND);
	}

	Sleep(1);
}

VOID
WINAPI
GdiEffect7(
	_In_ INT t,
	_In_ HDC hdcScreen
)
{
	HDC hdcMem = CreateCompatibleDC(hdcScreen);

	HBITMAP hbm = CreateCompatibleBitmap(hdcScreen, szScreen.cx, szScreen.cy);
	HBITMAP hOldbm = SelectObject(hdcMem, hbm);

	if (Xorshift32() % 2 ) RedrawWindow(NULL, NULL, NULL, RDW_ERASE | RDW_INVALIDATE | RDW_ALLCHILDREN);

	for (INT i = 0; i <= 6; i++) {
		INT nRand = Xorshift32() % 1000;
		StretchBlt(
			hdcMem,
			0, 0,
			(INT)(szScreen.cx * ((nRand + 500) / 1000.f)),
			(INT)(szScreen.cy * ((nRand + 500) / 1000.f)),
			hdcScreen,
			(i - 2) * 100, (i - 2) * 100,
			(INT)(szScreen.cx / ((nRand + 500) / 1000.f)),
			(INT)(szScreen.cy / ((nRand + 500) / 1000.f)),
			Xorshift32() % 2 ? SRCERASE : SRCINVERT);
	}

	BitBlt(hdcScreen,
		0,
		0,
		szScreen.cx,
		szScreen.cy,
		hdcMem,
		0,
		0,
		SRCCOPY
	);

	SelectObject(hdcMem, hOldbm);
	DeleteObject(hbm);
	DeleteDC(hdcMem);

	Sleep(200 + Xorshift32() % 300);
}

PLAYERED_SHADER Shaders[] =
{
	LayeredShader1,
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
	LayeredShader16
};

#define SHADER_COUNT (sizeof(Shaders) / sizeof(Shaders[0]))

VOID 
InitRenderBuffers(VOID) 
{
	HDC hdcScreen = GetDC(NULL);
	hdcMem = CreateCompatibleDC(hdcScreen);
	szScreen = GetVirtualScreenSize();

	BITMAPINFO bmi = { 0 };
	bmi.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
	bmi.bmiHeader.biCompression = BI_RGB;
	bmi.bmiHeader.biBitCount = 32;
	bmi.bmiHeader.biPlanes = 1;
	bmi.bmiHeader.biWidth = szScreen.cx;
	bmi.bmiHeader.biHeight = szScreen.cy;

	hBitmap = CreateDIBSection(
		hdcScreen, 
		&bmi, 
		DIB_RGB_COLORS, 
		(VOID**)&prgbDst, 
		NULL, 
		0
	);
	hOldBitmap = (HBITMAP)SelectObject(hdcMem, hBitmap);

	HANDLE hHeap = GetProcessHeap();
	SIZE_T nSize = szScreen.cx * szScreen.cy * sizeof(_RGBQUAD);
	prgbSrc = HeapAlloc(hHeap, 0, nSize);

	ReleaseDC(NULL, hdcScreen);

	if (g_bSafeMode) 
	{
		RegisterHotKey(NULL, HOTKEY_ESC_EXIT, MOD_NOREPEAT, VK_ESCAPE);
	}

}

VOID 
FreeRenderBuffers(VOID) 
{
	if (hdcMem) 
	{
		SelectObject(hdcMem, hOldBitmap);
		DeleteObject(hBitmap);
		DeleteDC(hdcMem);

		HANDLE hHeap = GetProcessHeap();
		HeapFree(hHeap, 0, prgbSrc);
	}
}

VOID
ExecuteShader(
	_In_ LAYERED_SHADER pfnShader,
	_In_ INT iDuration,
	_In_opt_ INT iDelay
)
{
	DWORD dwStartTime32 = GetTickCount();
	INT t;
	HDC hdcScreen;

	t = 1;
	hdcScreen = GetDC(NULL);

	while ((GetTickCount() - dwStartTime32) < (DWORD)iDuration) 
	{
		
		if (g_bSafeMode) 
		{
			if (GetAsyncKeyState(VK_ESCAPE) & 0x8000) 
			{
				RedrawWindow(NULL, NULL, NULL, RDW_ERASE | RDW_INVALIDATE | RDW_ALLCHILDREN);
				ExitProcess(0);
				break;
			}
		}
		EnterCriticalSection(&g_csRenderLock);

		if (prgbSrc != NULL || prgbDst != NULL) 
		{
			BitBlt(hdcMem, 0, 0, szScreen.cx, szScreen.cy, hdcScreen, 0, 0, SRCCOPY);

			SIZE_T nSize = szScreen.cx * szScreen.cy * sizeof(_RGBQUAD);
			RtlCopyMemory(prgbSrc, prgbDst, nSize);

			pfnShader(t, szScreen.cx, szScreen.cy, prgbSrc, prgbDst);

			SIZE sizeWnd = { szScreen.cx, szScreen.cy };
			POINT ptSrc = { 0, 0 };

			BLENDFUNCTION blend;
			blend.BlendOp = AC_SRC_OVER;
			blend.BlendFlags = 0;
			blend.SourceConstantAlpha = 255;

			if (g_bLayeredWindow) 
			{
				UpdateLayeredWindow(hwndLayeredWindow, hdcScreen, NULL, &sizeWnd, hdcMem, &ptSrc, 0, &blend, ULW_ALPHA);
			}
			else 
			{
				BitBlt(hdcScreen, 0, 0, szScreen.cx, szScreen.cy, hdcMem, 0, 0, SRCCOPY);
			}
			
		}

		LeaveCriticalSection(&g_csRenderLock);

		t++;

		if (iDelay) Sleep(iDelay);
		else		SwitchToThread();
	}

	ReleaseDC(NULL, hdcScreen);
}

VOID
WINAPI
ShaderRandomizerThread(VOID) 
{
	INT aIndex = -1;

	while (TRUE) 
	{
		INT nIndex = Xorshift32() % SHADER_COUNT;
		while (SHADER_COUNT > 1 && nIndex == aIndex) 
		{
			nIndex = Xorshift32() % SHADER_COUNT;
		}
		aIndex = nIndex;

		PLAYERED_SHADER pfnShader = Shaders[aIndex];

		INT iDuration = 15 * 1000;

		ExecuteShader(pfnShader, iDuration, 0);
	}
}

VOID 
WINAPI
LayeredShader1(
	_In_    INT      t,
	_In_    INT      w,
	_In_    INT      h,
	_In_    PRGBQUAD prgbSrc,
	_Inout_ PRGBQUAD prgbDst
) 
{
	FLOAT a = (FLOAT)((FLOAT)t / 7.5f),  b = (FLOAT)((FLOAT)t / 17.5f),
		  c = (FLOAT)((FLOAT)t / 13.5f), d = (FLOAT)((FLOAT)t / 11.5f);

	DWORD rgbMax = RGB(255, 255, 255);

#pragma omp parallel for num_threads(4) simd schedule(static)
	for (INT i = 0; i < w * h; i++)
	{
		INT x = i % w, y = i / w;

		UINT u = x + (INT)(
			FastSine(a + (y / 80.f)) * 40.f +
			(FastCosine(b + (y / (FastTangent(c) * 5.f))) * FastSine(d) * 40.f)
			);
		UINT v = y;

		Reflect2D(&u, &v, w, h);

		_RGBQUAD rgbDst = prgbSrc[v * w + u];

		DWORD tick = GetTickCount();

		BYTE monoRgb = (BYTE)((rgbDst.rgb * rgbMax) - (1 + t * tick)) & (t * 0x404040);
		
		COLORREF rgbFinal = RGB(
			monoRgb,
			monoRgb,
			monoRgb
		);

		rgbDst.rgb = rgbFinal;

		prgbDst[x + w * y] = rgbDst;
	}
}

VOID
WINAPI
LayeredShader2(
	_In_    INT      t,
	_In_    INT      w,
	_In_    INT      h,
	_In_    PRGBQUAD prgbSrc,
	_Inout_ PRGBQUAD prgbDst
)
{
	DWORD rgbMax = RGB(255, 255, 255);

#pragma omp parallel for num_threads(4) simd schedule(static)
	for (INT i = 0; i < w * h; i++)
	{
		INT x = i % w, y = i / w;

		UINT u = x + t * 15;
		UINT v = y & (y + t);

		Reflect2D(&u, &v, w, h);

		_RGBQUAD rgbDst = prgbSrc[v * w + u];

		COLORREF baseRgb = rgbDst.rgb;

		COLORREF rgbFinal = RGB(
			(BYTE)((baseRgb * rgbMax) - powf((FLOAT)t, 1.1f)),
			(BYTE)((baseRgb * rgbMax) - powf((FLOAT)t, 1.2f)),
			(BYTE)((baseRgb * rgbMax) - powf((FLOAT)t, 1.3f))
		);

		rgbDst.rgb &= rgbFinal;

		prgbDst[x + w * y] = rgbDst;
	}
}

VOID
WINAPI
LayeredShader3(
	_In_    INT      t,
	_In_    INT      w,
	_In_    INT      h,
	_In_    PRGBQUAD prgbSrc,
	_Inout_ PRGBQUAD prgbDst
)
{
	INT a = t * (1 + (t / 64));

#pragma omp parallel for num_threads(4) simd schedule(static)
	for (INT i = 0; i < w * h; i++)
	{
		INT x = i % w, y = i / w;

		UINT u = (x - a) + (w * 10);
		UINT v = (y - a) + (h * 10);

		u %= w;
		v %= h;

		DWORD sum = prgbSrc[v * w + u].rgb + prgbDst[v * w + u].rgb;

		prgbDst[x + w * y].rgb = sum - (prgbSrc[y * w + x].rgb & 0xFFFFFF) / 0x404040;
	}
}

VOID
WINAPI
LayeredShader4(
	_In_    INT      t,
	_In_    INT      w,
	_In_    INT      h,
	_In_    PRGBQUAD prgbSrc,
	_Inout_ PRGBQUAD prgbDst
)
{
	FLOAT a = (FLOAT)((FLOAT)t / 8.f), b = (FLOAT)((FLOAT)t / 12.5f),
		c = (FLOAT)((FLOAT)t / 32.5f), d = (FLOAT)((FLOAT)t / 27.5f);

	DWORD rgbMax = RGB(255, 255, 255);

#pragma omp parallel for num_threads(4) simd schedule(static)
	for (INT i = 0; i < w * h; i++)
	{
		INT x = i % w, y = i / w;

		UINT u = (UINT)(x +
			((FastSine((a * 2.f) + (y / 40.f)) +
			(FastCosine((b * 4.f) + (y / (80.f + (FastSine(d) * 40.f)))))
				) * FastSine(c) + FastSine(b)) * 40.f);
		UINT v = (UINT)(y +
			((FastCosine((b * 2.f) + (x / 40.f)) +
				(FastSine((a * 4.f) + (x / (80.f + (FastCosine(c) * 40.f)))))
				) * FastCosine(d) + FastSine(a)) * 40.f);

		Reflect2D(&u, &v, w, h);

		_RGBQUAD rgbDst = prgbSrc[v * w + u];

		rgbDst.rgb = RGB(
			rgbDst.r / (FastSine(a)		* 3.f),
			rgbDst.g / (FastCosine(b)	* 3.f),
			rgbDst.b / (FastCosine(FastSine(c) + d)	* 3.f)
		);

		prgbDst[x + w * y] = rgbDst;
	}
}

VOID
WINAPI
LayeredShader5(
	_In_    INT      t,
	_In_    INT      w,
	_In_    INT      h,
	_In_    PRGBQUAD prgbSrc,
	_Inout_ PRGBQUAD prgbDst
)
{
	FLOAT a = FastSine(t / 4.f) / 2.f + 0.5f;

#pragma omp parallel for num_threads(4) simd schedule(static)
	for (INT i = 0; i < w * h; i++) 
	{
		INT x = i % w, y = i / w;

		HSLCOLOR hsl = RGBToHSL(prgbSrc[y * w + x]);
		hsl.h = fmodf(hsl.h + (FLOAT)(t / 4.f) + (FLOAT)((y + (x + FastSine(x / 40.f) * 80.f)) / 512.f), 1.f);
		hsl.s = a;

		_RGBQUAD rgb = HSLToRGB(hsl);

		prgbDst[x + w * y] = rgb;
	}
}

VOID
WINAPI
LayeredShader6(
	_In_    INT      t,
	_In_    INT      w,
	_In_    INT      h,
	_In_    PRGBQUAD prgbSrc,
	_Inout_ PRGBQUAD prgbDst
)
{
	FLOAT a = t / 10.f,
		  b = FastSine(a), c = FastCosine(a),
		  d = t * 100.f;

#pragma omp parallel for num_threads(4) simd schedule(static)
	for (INT i = 0; i < w * h; i++)
	{
		INT x = i % w, y = i / w;

		INT cex = x - w / 2, cey = y - h / 2;

		INT rx = (INT)(cex + ((cex + cey) * c)),
			ry = (INT)(cey + ((cex + cey) * b));

		UINT u = (UINT)(rx * b / M_PI_2f + d);
		UINT v = (UINT)(ry * c / M_PI_2f + d);

		_RGBQUAD rgbDst = prgbSrc[x + w * y];

		Reflect2D(&u, &v, w, h);

		prgbDst[x + w * y].rgb &= Xorshift32();
		prgbDst[u + w * v] = rgbDst;
	}
}

VOID
WINAPI
LayeredShader7(
	_In_    INT      t,
	_In_    INT      w,
	_In_    INT      h,
	_In_    PRGBQUAD prgbSrc,
	_Inout_ PRGBQUAD prgbDst
)
{
	FLOAT a = 48.f, b = 5.f,
		  c = FastSine((FLOAT)t / a), d = FastCosine((FLOAT)t / a);

	INT yShift = 10 - Xorshift32() % 20;

#pragma omp parallel for num_threads(4) simd schedule(static)
	for (INT i = 0; i < w * h; i++)
	{
		INT x = i % w, y = i / w;

		if (!x) yShift = 10 - Xorshift32() % 20;

		FLOAT dx = FMWave((t * a) + (y * b), 1.f, w, c, d * 10.f) * (c * 50.f),
			  dy = FMWave((t * a) + (x * b), 1.f, w, d, c * 10.f) * (d * 50.f);

		UINT u = (UINT)(x + dx);
		UINT v = (UINT)(y + dy);

		Reflect2D(&u, &v, w, h);

		_RGBQUAD rgbDst = prgbSrc[u + w * v];

		DWORD tick = GetTickCount() << 16;

		rgbDst.rgb &= RGB(
			(FastSine(M_TAUf * Phase(t / 3.75f, 3.f, 255.f))) * ((tick % 255) + yShift),
			(FastSine(M_TAUf * Phase(t / 2.50f, 3.f, 255.f))) * ((tick % 255) + yShift),
			(FastSine(M_TAUf * Phase(t / 1.25f, 3.f, 255.f))) * ((tick % 255) + yShift)
		);

		prgbDst[x + w * y] = rgbDst;
	}
}

VOID
WINAPI
LayeredShader8(
	_In_    INT      t,
	_In_    INT      w,
	_In_    INT      h,
	_In_    PRGBQUAD prgbSrc,
	_Inout_ PRGBQUAD prgbDst
)
{
	FLOAT a = FastSine((FLOAT)t / 36.f), b = FastCosine((FLOAT)t / 42.f);

#pragma omp parallel for num_threads(4) simd schedule(static)
	for (INT i = 0; i < w * h; i++)
	{
		INT x = i % w, y = i / w,
			cey = y - h / 2;

		UINT u = (UINT)((x * (b * 3.f))),
			 v = (UINT)(cey * a * 3.f);

		Reflect2D(&u, &v, w, h);

		prgbDst[x + w * y] = prgbSrc[u + w * v];
	}
}

VOID
WINAPI
LayeredShader9(
	_In_    INT      t,
	_In_    INT      w,
	_In_    INT      h,
	_In_    PRGBQUAD prgbSrc,
	_Inout_ PRGBQUAD prgbDst
)
{
	FLOAT a = (FLOAT)t / 8.f, b = (FLOAT)t / 12.f, c = (FLOAT)t / 4.f;

#pragma omp parallel for num_threads(4) simd schedule(static)
	for (INT i = 0; i < w * h; i++)
	{
		INT x = i % w, y = i / w;

		FLOAT fSine1 = FastSine(a + (y) / 40.f),
			  fSine2 = FastCosine(b + (x+y) / 80.f),
			  fSine3 = FastSine(c + (x-y) / 125.f);

		UINT u = (UINT)(x + FastTangent(fSine1 * fSine2 * fSine3) * 80.f),
			 v = y;

		Reflect2D(&u, &v, w, h);

		_RGBQUAD rgbDst;

		rgbDst.rgb = (
			prgbSrc[v * w + u].rgb +
			prgbSrc[y * w + u].rgb +
			prgbSrc[v * w + x].rgb +
			prgbSrc[y * w + x].rgb
		);

		HSLCOLOR hsl	= RGBToHSL(rgbDst);
		hsl.h			= fmodf(hsl.h + b, 1.f);
		hsl.s			/= FastSine(a) * 5.f + 5.f;

		rgbDst = HSLToRGB(hsl);

		prgbDst[x + w * y] = rgbDst;
	}
}

//Windows彡96 - Optmized煙霧 album cover shader xd
VOID
WINAPI
LayeredShader10(
	_In_    INT      t,
	_In_    INT      w,
	_In_    INT      h,
	_In_    PRGBQUAD prgbSrc,
	_Inout_ PRGBQUAD prgbDst
)
{
	FLOAT a = (FLOAT)t / 10.f, b = (FLOAT)t / 12.f, c = (FLOAT)t / 8.f;

#pragma omp parallel for num_threads(4) simd schedule(static)
	for (INT i = 0; i < w * h; i++)
	{
		INT x = i % w, y = i / w;

		FLOAT fSine1 = FastCosine(a + (y) / 20.f),
			  fSine2 = FastSine(c + (x+y) / 211.f)	* FastCosine(b - (x - y - y)	/ 241.f),
			  fSine3 = FastCosine(b + x / 194.f)	* FastSine(c + (x - y)			/ 292.f);

		UINT u = (UINT)(x - FastTangent(fSine1 * fSine2 * fSine3)	* FastSine(c + y / 350.f) * 60.f),
			 v = (UINT)(y + FastTangent(fSine1 * fSine2 * fSine3)	* FastCosine(c - x / 350.f) * 180.f);

		Reflect2D(&u, &v, w, h);

		_RGBQUAD rgbDst;

		rgbDst.rgb = (
			prgbSrc[v * w + u].rgb &
			prgbSrc[y * w + u].rgb |
			prgbSrc[v * w + x].rgb &
			prgbSrc[y * w + x].rgb
		);

		rgbDst.rgb |= RGB(180, 120, 60);

		prgbDst[x + w * y] = rgbDst;
	}
}

VOID
WINAPI
LayeredShader11(
	_In_    INT      t,
	_In_    INT      w,
	_In_    INT      h,
	_In_    PRGBQUAD prgbSrc,
	_Inout_ PRGBQUAD prgbDst
)
{
	FLOAT a = (FLOAT)t * 4.f;

#pragma omp parallel for num_threads(4) simd schedule(static)
	for (INT i = 0; i < w * h; i++)
	{
		INT x = i % w, y = i / w;

		UINT u = x + x % (((INT)(fabsf(FastSine((x - y + a) / 80.f) * 200.f)) % 200) + 1),
			 v = y ^ (t / 3);

		Reflect2D(&u, &v, w, h);

		_RGBQUAD rgbDst = prgbSrc[v * w + u];

		DWORD rgb = -(t << 15) | (t * 4) | (t << 7);

		rgbDst.rgb &= ((DWORD)(prgbSrc) | (DWORD)(prgbDst) | (DWORD)(w * h * t * rgbDst.rgb)) & rgb;

		prgbDst[x + w * y] = rgbDst;
	}
}

VOID
WINAPI
LayeredShader12(
	_In_    INT      t,
	_In_    INT      w,
	_In_    INT      h,
	_In_    PRGBQUAD prgbSrc,
	_Inout_ PRGBQUAD prgbDst
)
{
	FLOAT a = (FLOAT)t / 30.f,
		b = FastSine(a), c = FastCosine(a);

	HSLCOLOR hsl;
	hsl.h = fmodf(a, 1.f);
	hsl.s = 1.f;
	hsl.l = 0.5f;

	_RGBQUAD rgb = HSLToRGB(hsl);

#pragma omp parallel for num_threads(4) simd schedule(static)
	for (INT i = 0; i < w * h; i++)
	{
		INT x = i % w, y = i / w;

		UINT u = (UINT)(x + y * b),
			 v = (UINT)(y + x * c);

		Reflect2D(&u, &v, w, h);

		_RGBQUAD rgbDst;

		rgbDst.rgb = (
			prgbSrc[v * w + u].rgb &
			(prgbSrc[y * w + u].rgb |
			prgbSrc[v * w + x].rgb)
		);

		prgbDst[x + w * y].rgb = rgb.rgb | rgbDst.rgb;
	}
}

VOID
WINAPI
LayeredShader13(
	_In_    INT      t,
	_In_    INT      w,
	_In_    INT      h,
	_In_    PRGBQUAD prgbSrc,
	_Inout_ PRGBQUAD prgbDst
)
{
	FLOAT a = (FLOAT)t / 20.f,
		  b = FastSine(a);

#pragma omp parallel for num_threads(4) simd schedule(static)
	for (INT i = 0; i < w*h; i++)
	{
		INT x = i % w, y = i / w;

		UINT u = (UINT)(x * b);

		u %= w;

		_RGBQUAD rgbDst = prgbSrc[y * w + u];

		DWORD rgb = -(t << 17) | (t << 6) | (t << 9);

		DWORD pseudoRGB = (((((x + (t * 5)) >> 2) ^ ((y) >> 2)) + (t * 3)) | (((((x) >> 2) ^ ((y + (t * 5)) >> 2))) << 9) | (((((x) >> 2) ^ (((t * 8) - y) >> 2))) << 17));

		rgbDst.rgb &= rgb & pseudoRGB;

		prgbDst[x + w * y] = rgbDst;
	}
}

VOID
WINAPI
LayeredShader14(
	_In_    INT      t,
	_In_    INT      w,
	_In_    INT      h,
	_In_    PRGBQUAD prgbSrc,
	_Inout_ PRGBQUAD prgbDst
)
{
	FLOAT a = (FLOAT)t / 6.f,
		b = FastSine(a), c = FastCosine(a);

#pragma omp parallel for num_threads(4) simd schedule(static)
	for (INT i = 0; i < w * h; i++)
	{
		INT t1 = t % 17,
			t2 = t % 13,
			t3 = t % 7;

		INT x = i % w, y = i / w;

		UINT u = x ^ t;
		UINT v = (UINT)(y + SawtoothWave(x / 5.f + ((a * 5.f) * b), 30.f, h) * c * 50.f);

		Reflect2D(&u, &v, w, h);

		_RGBQUAD rgbDst = prgbSrc[v * w + u];

		//HSLCOLOR hsl = RGBToHSL(rgbDst);

		COLORREF rgb = RGB(((x * t1) + (y * t2)) >> 2, ((x * t2) + (y * t3)) >> 2, ((x * t1) + (x * t3)) >> 2);

		rgbDst.rgb = (rgb ^ (rgbDst.rgb)) & ((DWORD)prgbSrc * t * 0x30201);

		prgbDst[x + w * y] = rgbDst;
	}
}

VOID
WINAPI
LayeredShader15(
	_In_    INT      t,
	_In_    INT      w,
	_In_    INT      h,
	_In_    PRGBQUAD prgbSrc,
	_Inout_ PRGBQUAD prgbDst
)
{
	INT a = (t / 25) % 16;

#pragma omp parallel for num_threads(4) simd schedule(static)
	for (INT i = 0; i < w * h; i++)
	{
		INT x = i % w, y = i / w;

		_RGBQUAD rgbDst = prgbSrc[y * w + x];

		DWORD pseudoRGB = (
			((x >> 2) + (t * 2)) | 
			(((t * 0xDE) + ((x >> 2) + (y >> 2))) << 10) | 
			(((y >> 2) + (t * 2)) << 18)
		);

		DWORD shift = (t << 16) | (t << a);

		rgbDst.rgb &= pseudoRGB & shift;

		prgbDst[x + w * y] = rgbDst;
	}
}

VOID
WINAPI
LayeredShader16(
	_In_    INT      t,
	_In_    INT      w,
	_In_    INT      h,
	_In_    PRGBQUAD prgbSrc,
	_Inout_ PRGBQUAD prgbDst
)
{
	if (!(Xorshift32() % 2))
	{
		for (INT i = 0; i < w * h; i++)
		{
			INT x = i % w, y = i / w;

			UINT u = x + t * 100;
			u %= w;

			_RGBQUAD rgbDst = prgbSrc[y * w + u];

			rgbDst.rgb -= prgbSrc[y * w + x].rgb | prgbDst[y * w + u].rgb | prgbDst[y * w + x].rgb;

			prgbDst[x + w * y] = rgbDst;
		}
	}
	else if (!(Xorshift32() % 3)) 
	{
		INT xshift = 25 - Xorshift32() % 50;
		INT yshift = 15 - Xorshift32() % 30;

		for (INT i = 0; i < w * h; i++)
		{
			INT x = i % w, y = i / w;

			if (!(x) && !(Xorshift32() % 45)) xshift = 25 - Xorshift32() % 50;
			if (!(y) && !(Xorshift32() % 35)) yshift = 15 - Xorshift32() % 30;

			UINT u = x + xshift*8;
			UINT v = y + yshift*5;

			Reflect2D(&u, &v, w, h);

			_RGBQUAD rgbDst = prgbSrc[v * w + u];

			DWORD tick = GetTickCount() << 8;

			rgbDst.rgb ^= 
				prgbDst[v * w + u].rgb & 
				((Xorshift32() % 64) * 0x60606) ^ (RGB(t / 3.5, 0, t) | tick) |
				RGB(x + t, (x + t) << 2, (x + t) << 4);

			prgbDst[x + w * y] = rgbDst;
		}
	}
	else 
	{
		for (INT i = 0; i < w * h; i++)
		{
			prgbDst[i].rgb = Xorshift32() & Xorshift32() & Xorshift32();
		}
	}
	Sleep(100);
}
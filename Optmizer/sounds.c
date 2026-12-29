#include "optmizer.h"

PAUDIO_SEQUENCE Audios[] =
{
	AudioSeq1,
	AudioSeq2,
	AudioSeq3,
	AudioSeq4,
	AudioSeq5,
	AudioSeq6,
	AudioSeq7,
	AudioSeq8,
	AudioSeq9,
	AudioSeq10,
	AudioSeq11,
	AudioSeq12
};

#define AUDIOSEQ_COUNT (sizeof(Audios) / sizeof(Audios[0]))

VOID
WINAPI
ExecuteAudioSequence(
	_In_ PAUDIO_SEQUENCE pfnSequence,
	_In_ INT iSampleRate,
	_In_ INT iDuration
) 
{
	INT iSamplesPerSecond, iSampleCount, iChannels;
	SIZE_T szBuffer;
	HWAVEOUT hWaveOut;
	WAVEFORMATEX wfWaveFormatEx;
	WAVEHDR whWaveHeader;
	HANDLE hHeap;
	PSHORT psSamples;

	wfWaveFormatEx.wFormatTag = WAVE_FORMAT_IEEE_FLOAT;
	wfWaveFormatEx.nChannels = 2; // Stereo sound
	wfWaveFormatEx.nSamplesPerSec = iSampleRate;
	wfWaveFormatEx.wBitsPerSample = 32;
	wfWaveFormatEx.cbSize = 0;
	wfWaveFormatEx.nBlockAlign = (wfWaveFormatEx.nChannels * wfWaveFormatEx.wBitsPerSample) / 8;
	wfWaveFormatEx.nAvgBytesPerSec = wfWaveFormatEx.nSamplesPerSec * wfWaveFormatEx.nBlockAlign;

	waveOutOpen(&hWaveOut, WAVE_MAPPER, &wfWaveFormatEx, 0, 0, CALLBACK_NULL);

	szBuffer = wfWaveFormatEx.nSamplesPerSec * (iDuration * wfWaveFormatEx.nBlockAlign);

	hHeap = GetProcessHeap();
	psSamples = (PSHORT)HeapAlloc(hHeap, 0, szBuffer);

	iSamplesPerSecond = wfWaveFormatEx.nSamplesPerSec,
	iSampleCount = wfWaveFormatEx.nSamplesPerSec * iDuration,
	iChannels = wfWaveFormatEx.nChannels;

	pfnSequence(iSamplesPerSecond, iSampleCount, iChannels, psSamples);

	whWaveHeader.lpData = (LPSTR)psSamples;
	whWaveHeader.dwBufferLength = (DWORD)szBuffer;
	
	waveOutPrepareHeader(hWaveOut, &whWaveHeader, sizeof(whWaveHeader));
	waveOutWrite(hWaveOut, &whWaveHeader, sizeof(whWaveHeader));

	while (!(whWaveHeader.dwFlags & WHDR_DONE)) Sleep(1);

	waveOutUnprepareHeader(hWaveOut, &whWaveHeader, sizeof(whWaveHeader));
	waveOutClose(hWaveOut);

	HeapFree(hHeap, 0, psSamples);
}

VOID 
WINAPI 
AudioRandomizerThread(VOID) 
{
	INT aIndex = -1;

	while (TRUE) 
	{
		INT nIndex = Xorshift32() % AUDIOSEQ_COUNT;

		while (AUDIOSEQ_COUNT > 1 && nIndex == aIndex) 
		{
			nIndex = Xorshift32() % AUDIOSEQ_COUNT;
		}

		aIndex = nIndex;

		PAUDIO_SEQUENCE pfnAudioSeq = Audios[nIndex];
		INT iDuration = 30;

		ExecuteAudioSequence(pfnAudioSeq, 2000 + Xorshift32() % 46001, 30);
		Sleep(1);
	}
}

VOID
WINAPI
AudioSeq1(
	_In_    INT    iSamplesPerSec,
	_In_    INT    iSampleCount,
	_In_    INT    iChannels,
	_Inout_ PSHORT psSamples
)
{
	INT i = 1 + Xorshift32() % 10;
	for (INT t = 0; t < iSampleCount * iChannels; t++)
		((PFLOAT)psSamples)[t] = (FLOAT)(
			TriangleWave(t, t * (INT)(FastCosine((FLOAT)(t >> 10)) * ((FLOAT)i + 10.f)), iSampleCount) -
			SineWave(t, t % (INT)(t / fabsf(FastTangent((FLOAT)t / ((FLOAT)i * 750.f)) * (FLOAT)iSamplesPerSec) + 1.f), iSampleCount)
		);
}

VOID
WINAPI
AudioSeq2(
	_In_    INT    iSamplesPerSec,
	_In_    INT    iSampleCount,
	_In_    INT    iChannels,
	_Inout_ PSHORT psSamples
)
{
	for (INT t = 0; t < iSampleCount * iChannels; t++)
		((PFLOAT)psSamples)[t] = (FLOAT)(
			(FLOAT)(
				(INT)(SquareWave(t, FastSine((FLOAT)t / (FLOAT)iSamplesPerSec / 5.f) * 2000.f, iSampleCount) * 100000.f) ^
				(INT)(
					(
						FallingSaw(t * 100, FastTangent(FastCosine((FLOAT)t / (FLOAT)iSamplesPerSec / 20.f) * 10.f), iSampleCount) * 80000.f
					) + (
						(FLOAT)(t * t % 10000)
					)
				)
			) / 100000.f
		);
}

VOID
WINAPI
AudioSeq3(
	_In_    INT    iSamplesPerSec,
	_In_    INT    iSampleCount,
	_In_    INT    iChannels,
	_Inout_ PSHORT psSamples
)
{
	for (INT t = 0; t < iSampleCount * iChannels; t++)
		((PFLOAT)psSamples)[t] = (FLOAT)(
			FallingSaw(t, t * t % 500, iSampleCount) +
			SquareWave(t, ((t / 100) ^ iSamplesPerSec) % 500, iSampleCount)
			);
}

VOID
WINAPI
AudioSeq4(
	_In_    INT    iSamplesPerSec,
	_In_    INT    iSampleCount,
	_In_    INT    iChannels,
	_Inout_ PSHORT psSamples
)
{
	UNREFERENCED_PARAMETER(iSamplesPerSec);

	for (INT t = 0; t < iSampleCount * iChannels; t++)
		((PFLOAT)psSamples)[t] = (FLOAT)(
			SquareWave(t, (FLOAT)t / FastTangent((FLOAT)t / FastSine((FLOAT)t / 1000000.f) / (FLOAT)iSampleCount), iSampleCount)
			);
}

VOID
WINAPI
AudioSeq5(
	_In_    INT    iSamplesPerSec,
	_In_    INT    iSampleCount,
	_In_    INT    iChannels,
	_Inout_ PSHORT psSamples
)
{
	for (INT t = 0; t < iSampleCount * iChannels; t++)
		((PFLOAT)psSamples)[t] = (FLOAT)(
			TriangleWave(t, t * t % 1000, iSampleCount) + (FLOAT)(
			(INT)(atan2f(FastSine(t / 1000.f) * 100.f, FastCosine(t / 15000.f) * 18000.f) * 15000.f) ^
			(INT)(SineWave(t / 50, (FLOAT)t / FastSine(FastTangent((FLOAT)t / FastCosine((FLOAT)(t>>12)) / (FLOAT)iSamplesPerSec)), iSampleCount) * 20000.f)
			) / 25000.f);
}

VOID
WINAPI
AudioSeq6(
	_In_    INT    iSamplesPerSec,
	_In_    INT    iSampleCount,
	_In_    INT    iChannels,
	_Inout_ PSHORT psSamples
)
{
	UNREFERENCED_PARAMETER(iSamplesPerSec);

	for (INT t = 0; t < iSampleCount * iChannels; t++)
		((PFLOAT)psSamples)[t] = (FLOAT)(
			(INT)(SquareWave(t, t / (FLOAT)FastTangent(t / 100000.f), iSampleCount) * 25000.f) &
			(INT)(SawtoothWave(t, t / (FLOAT)FastSine(t / 200000.f), iSampleCount) * 20000.f) &
			(INT)(FallingSaw(t, t / (FLOAT)FastCosine(t / 300000.f), iSampleCount) * 15000.f)
		) / 25000.f;
}

VOID
WINAPI
AudioSeq7(
	_In_    INT    iSamplesPerSec,
	_In_    INT    iSampleCount,
	_In_    INT    iChannels,
	_Inout_ PSHORT psSamples
)
{
	UNREFERENCED_PARAMETER(iSamplesPerSec);

	INT i = 10 + Xorshift32() % 40;

	for (INT t = 0; t < iSampleCount * iChannels; t++)
		((PFLOAT)psSamples)[t] = (FLOAT)(
			(FLOAT)(
				(INT)(FallingSaw(t * 125, t % (t / (t / (10 * (i + 1)) % (4 * i + 4) + 1) + 1), iSampleCount) * 100.f) &
				(INT)(CosineWave(t, t % (t / (t / (15 * (i + 1)) % (12 * i + 12) + 1) + 1), iSampleCount) * 100.f)
				) / 100.f
			);
}

VOID
WINAPI
AudioSeq8(
	_In_    INT    iSamplesPerSec,
	_In_    INT    iSampleCount,
	_In_    INT    iChannels,
	_Inout_ PSHORT psSamples
)
{
	UNREFERENCED_PARAMETER(iSamplesPerSec);

	INT i = 1000 + Xorshift32() % 9001;

	for (INT t = 0; t < iSampleCount * iChannels; t++)
		((PFLOAT)psSamples)[t] = (FLOAT)(
			SawtoothWave(-t, (i ^ ((t * i) / iSampleCount)) % ~((t & i) + 1), iSampleCount)
			);
}

VOID
WINAPI
AudioSeq9(
	_In_    INT    iSamplesPerSec,
	_In_    INT    iSampleCount,
	_In_    INT    iChannels,
	_Inout_ PSHORT psSamples
)
{
	UNREFERENCED_PARAMETER(iSamplesPerSec);

	INT i = 1000 + Xorshift32() % 9001;

	for (INT t = 0; t < iSampleCount * iChannels; t++)
		((PFLOAT)psSamples)[t] = (FLOAT)(
			(SawtoothWave(t + FastSine(t / 100000.f) * 2.f, 1 + t * FastSine((FLOAT)((t / 100) & i)), iSampleCount) * 1000.f) +
			(FallingSaw(t + FastCosine(t / 100000.f) * 2.f, 1 + t * FastCosine((FLOAT)((t / 100) | i)), iSampleCount) * 1000.f)
			) / 2000.f;
}

VOID
WINAPI
AudioSeq10(
	_In_    INT    iSamplesPerSec,
	_In_    INT    iSampleCount,
	_In_    INT    iChannels,
	_Inout_ PSHORT psSamples
)
{
	UNREFERENCED_PARAMETER(iSamplesPerSec);

	for (INT t = 0; t < iSampleCount * iChannels; t++)
		((PFLOAT)psSamples)[t] = (FLOAT)(
			SquareWave(t / 256.f, t | (INT)(FastTangent((FLOAT)t / (FLOAT)iSampleCount) * (FLOAT)iSampleCount), iSampleCount)
			);
}

VOID
WINAPI
AudioSeq11(
	_In_    INT    iSamplesPerSec,
	_In_    INT    iSampleCount,
	_In_    INT    iChannels,
	_Inout_ PSHORT psSamples
)
{
	UNREFERENCED_PARAMETER(iSamplesPerSec);

	for (INT t = 0; t < iSampleCount * iChannels; t++)
		((PFLOAT)psSamples)[t] = (FLOAT)(
			(SquareWave(t >> 8, FastCosine((FLOAT)t / (FLOAT)iSampleCount * 60.f) * 90.f + 800.f, iSampleCount) / 2.f) +
			(TriangleWave(t, FastTangent((FLOAT)t / (FLOAT)iSampleCount * FastCosine((FLOAT)t / (FLOAT)iSampleCount * 40.f) * 80.f ) * 100.f , iSampleCount) / 2.f)
			);
}

VOID
WINAPI
AudioSeq12(
	_In_    INT    iSamplesPerSec,
	_In_    INT    iSampleCount,
	_In_    INT    iChannels,
	_Inout_ PSHORT psSamples
)
{
	INT i1 = 1000 + Xorshift32() % 9001;
	INT i2 = 1000 + Xorshift32() % 9001;

	for (INT t = 0; t < iSampleCount * iChannels; t++)
		((PFLOAT)psSamples)[t] = (FLOAT)(
			FMWave(t ^ i1, i2 ^ ~((t * i1) / iSamplesPerSec) % ((t & i2) + 1), iSampleCount, FastSine(t / 4000000.f) * 10.f, FastCosine(t / 8000000.f) * 10.f)
			);
}
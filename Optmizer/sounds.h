#pragma once
#include "optmizer.h"

VOID
WINAPI
ExecuteAudioSequence(
	_In_ PAUDIO_SEQUENCE pfnSequence,
	_In_ INT iSampleRate,
	_In_ INT iDuration
);

VOID
WINAPI
AudioRandomizerThread(VOID);

PAUDIO_SEQUENCE Audios[];

AUDIO_SEQUENCE AudioSeq1,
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
			   AudioSeq12;
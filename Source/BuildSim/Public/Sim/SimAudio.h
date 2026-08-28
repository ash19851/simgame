#pragma once

#include "CoreMinimal.h"
#include "Kismet/GameplayStatics.h"
#include "Sound/SoundWave.h"

/**
 * Plays a one-shot 2D ui sound from /Game/Art/Audio/S_<Name> (phase 21).
 * The wavs are synthesized by Tools/gen_audio.py and imported headlessly;
 * a missing asset warns once and the game just stays silent (same pattern
 * as the MIC static-cache loaders).
 *
 * Shared header (inline) because identical file-local copies in different
 * .cpp files collide when the unity build lumps those files into one TU.
 */
inline void PlayUiSound(UObject* WorldContext, const TCHAR* Name)
{
	static TMap<FName, USoundWave*> Cache;
	const FName Key(Name);
	USoundWave* Snd = nullptr;
	if (USoundWave** Cached = Cache.Find(Key))
	{
		Snd = *Cached;
	}
	else
	{
		Snd = LoadObject<USoundWave>(nullptr,
			*FString::Printf(TEXT("/Game/Art/Audio/S_%s.S_%s"), Name, Name));
		Cache.Add(Key, Snd);
		if (!Snd)
		{
			static bool bWarned = false;
			if (!bWarned)
			{
				bWarned = true;
				UE_LOG(LogTemp, Warning, TEXT("S_%s.wav missing — ui sounds stay silent"), Name);
			}
		}
	}
	if (Snd)
	{
		UGameplayStatics::PlaySound2D(WorldContext, Snd);
	}
}

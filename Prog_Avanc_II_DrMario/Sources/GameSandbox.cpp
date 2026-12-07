#include "GameSandbox.h"
#include "Engine.h"
#include "ISfx.h"

ISfx* GameSandbox::Sound()
{
	return homer::Engine::Get()->Sound();
}

void GameSandbox::PlaySFX(size_t soundId)
{
	if (soundId != 0)
	{
		Sound()->PlaySFX(soundId);
	}	
}

void GameSandbox::StopMusic()
{
	Sound()->StopMusic();
}
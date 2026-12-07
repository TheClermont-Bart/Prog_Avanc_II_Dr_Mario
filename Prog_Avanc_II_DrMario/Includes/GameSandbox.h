#pragma once
#include <cstddef>

class ISfx;

class GameSandbox
{
public:
	virtual ~GameSandbox() = default;
	virtual void Trigger() = 0;
protected:
	ISfx* Sound();
	void PlaySFX(size_t soundId);
	void StopMusic();
};
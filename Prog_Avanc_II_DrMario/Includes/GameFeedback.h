#pragma once
#include "GameSandbox.h"

class GameFeedback : public GameSandbox
{
public:
	void SetSound(size_t soundId) { m_soundId = soundId; }

	void Trigger() override { PlaySFX(m_soundId); }
private:
	size_t m_soundId = 0;
};
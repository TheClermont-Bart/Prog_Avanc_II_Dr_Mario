#include "PlayerController.h"
#include "Engine.h"
#include "Game.h"

void PlayerController::Update(float deltaTime)
{
	if (m_game == nullptr)
	{
		return;
	}

	bool left = Input()->IsKeyDown(static_cast<int>(EKey::EKEY_A));
	bool right = Input()->IsKeyDown(static_cast<int>(EKey::EKEY_D));
	bool rotate = Input()->IsKeyDown(static_cast<int>(EKey::EKEY_SPACE));
	bool down = Input()->IsKeyDown(static_cast<int>(EKey::EKEY_S));

	if (left && !m_leftWasDown)
	{
		m_game->TryMovePill(-1, 0);
	}

	if (right && !m_rightWasDown)
	{
		m_game->TryMovePill(1, 0);
	}

	if (rotate && !m_rotateWasDown)
	{
		m_game->TryRotatePill();
	}

	m_game->SetDrop(down);

	m_leftWasDown = left;
	m_rightWasDown = right;
	m_rotateWasDown = rotate;
    
}

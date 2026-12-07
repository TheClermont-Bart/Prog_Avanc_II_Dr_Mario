#pragma once
#include "Component.h"
#include "IUpdateable.h"

class Game;

class PlayerController : public Component, public IUpdateable
{
public:
	PlayerController() =  default;
	void Init(Game* game) { m_game = game; }
	void Update(float deltaTime) override;
private:
	Game* m_game = nullptr;
	bool m_leftWasDown = false;
	bool m_rightWasDown = false;
	bool m_rotateWasDown = false;
};
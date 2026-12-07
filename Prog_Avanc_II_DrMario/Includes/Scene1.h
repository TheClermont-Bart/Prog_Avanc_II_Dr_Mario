#pragma once
#include "BaseScene.h"
#include "IGameObserver.h"
#include "GameFeedback.h"

class Game;
class Hud;

class Scene1 : public homer::BaseScene, public IGameObserver
{
public:
	Scene1() = default;
	~Scene1() override = default;
	void Load() override;
	void Draw() override;
	void Update(float deltaTime) override;
	void Unload() override;
	void OnGameOver() override;
	void OnScoreChanged(int score) override;
	void OnPillRotated() override;
	void OnPillLock() override;
private:
	Game* m_game = nullptr;
	Hud* m_hud = nullptr;
	GameFeedback m_clearFeedback;
	GameFeedback m_rotateFeedback;
	GameFeedback m_lockFeedback;
	size_t m_texBackground = 0;
	size_t m_musicId = 0;
	void DrawBackground();
};
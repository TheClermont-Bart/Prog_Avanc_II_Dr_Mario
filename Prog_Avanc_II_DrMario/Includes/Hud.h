#pragma once
#include "Component.h"
#include "IGameObserver.h"
#include "IDrawable.h"
#include <string>

class Game;

class Hud : public Component, public IDrawable, public IGameObserver
{
public:
	void Start() override;
	void Draw() override;

	void OnScoreChanged(int score) override;
	void OnLevelChange(int level, bool showClear) override;
	void OnSpeedChanged(int speed) override;
	void OnVirusCountChanged(int total, int blue, int red, int yellow) override;
private:
	size_t m_fontId = 0;
	int m_score = 0;
	int m_level = 0;
	int m_speed = 0;
	int m_totalViruses = 0;
	int m_virusBlue = 0;
	int m_virusYellow = 0;
	int m_virusRed = 0;
	bool m_showLevel = false;
	void DrawCentered(const std::string& text, float centerX, float y);
};
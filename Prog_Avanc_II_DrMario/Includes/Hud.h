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
	/// <summary>
	/// called when the score changes
	/// </summary>
	/// <param name="score"></param>
	void OnScoreChange(int score) override;
	/// <summary>
	/// called when the level changes
	/// </summary>
	/// <param name="level"></param>
	/// <param name="showClear"></param>
	void OnLevelChange(int level, bool showClear) override;
	/// <summary>
	/// called when the speed changes
	/// </summary>
	/// <param name="speed"></param>
	void OnSpeedChanged(int speed) override;
	/// <summary>
	/// called when the virus count changes
	/// </summary>
	/// <param name="total"></param>
	/// <param name="blue"></param>
	/// <param name="red"></param>
	/// <param name="yellow"></param>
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
	/// <summary>
	/// draws centered text
	/// </summary>
	/// <param name="text"></param>
	/// <param name="centerX"></param>
	/// <param name="y"></param>
	void DrawCentered(const std::string& text, float centerX, float y);
};
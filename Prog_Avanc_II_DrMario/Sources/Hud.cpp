#include "Hud.h"
#include "Engine.h"
#include <string>

void Hud::Start()
{
	m_fontId = Gfx()->LoadFont("assets/DeathStar.otf", 36);
}

void Hud::DrawCentered(const std::string& text, float centerX, float y)
{
	int w = 0;
	int h = 0;
	Gfx()->GetTextSize(text, m_fontId, &w, &h);
	Gfx()->DrawString(text, m_fontId, centerX - w * 0.5f, y, Color(255, 255, 255, 255));
}

void Hud::Draw()
{
	if (m_fontId != static_cast<size_t>(-1))
	{
		const float leftCenterX = 220.0f;
		DrawCentered(std::to_string(m_score), leftCenterX, 275.0f);
		DrawCentered(std::to_string(m_level), leftCenterX, 325.0f);
		DrawCentered(std::to_string(m_speed), leftCenterX, 375.0f);
		DrawCentered(std::to_string(m_totalViruses), leftCenterX, 430.0f);
		Gfx()->DrawString(std::to_string(m_virusBlue), m_fontId, 585.0f, 400.0f, Color(255, 255, 255, 255));
		Gfx()->DrawString(std::to_string(m_virusRed), m_fontId, 585.0f, 440.0f, Color(255, 255, 255, 255));
		Gfx()->DrawString(std::to_string(m_virusYellow), m_fontId, 585.0f, 480.0f, Color(255, 255, 255, 255));
	}

	if (m_showLevel)
	{
		const std::string msg = "LEVEL " + std::to_string(m_level);
		int w = 0;
		int h = 0;
		Gfx()->GetTextSize(msg, m_fontId, &w, &h);

		const float x = (homer::Engine::Get()->WindowWidth() - w) * 0.5f;
		const float y = (homer::Engine::Get()->WindowHeight() - h) * 0.5f;
		Gfx()->DrawString(msg, m_fontId, x, y, Color(255, 255, 255, 255));
	}
}

void Hud::OnScoreChanged(int score)
{
	m_score = score;
}

void Hud::OnSpeedChanged(int speed)
{
	m_speed = speed;
}

void Hud::OnVirusCountChanged(int total, int blue, int red, int yellow)
{
	m_totalViruses = total;
	m_virusBlue = blue;
	m_virusRed = red;
	m_virusYellow = yellow;
}

void Hud::OnLevelChange(int level, bool showClear)
{
	m_level = level;
	m_showLevel = showClear;
}





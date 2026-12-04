#include "Scene1.h"
#include "Engine.h"
#include "PlayerController.h"
#include "Animation.h"
#include "Collider.h"
#include <string>

void Scene1::Load()
{
	m_engine = homer::Engine::Get();
	m_fontId = Gfx()->LoadFont("assets/DeathStar.otf", 36);
}

void Scene1::Draw()
{
	size_t bg = Gfx()->LoadTexture("images/level_background_resize.png");
	RectF dst{
		0.0f,
		0.0f,
		static_cast<float>(homer::Engine::Get()->WindowWidth()),
		static_cast<float>(homer::Engine::Get()->WindowHeight())
	};
	Gfx()->DrawTexture(bg, dst, Color(255, 255, 255, 255));

	if (m_fontId != static_cast<size_t>(-1))
	{
		const std::string text_score = std::to_string(m_score);
		const std::string text_level = std::to_string(m_level);
		const std::string text_speed = std::to_string(m_speed);
		const std::string text_total_virus = std::to_string(m_total_virus);
		const std::string text_virus_blue = std::to_string(m_virus_blue);
		const std::string text_virus_yellow = std::to_string(m_virus_yellow);
		const std::string text_virus_red = std::to_string(m_virus_red);
		int w = 0;
		int h = 0;
		Gfx()->GetTextSize(text_score, m_fontId, &w, &h);
		Gfx()->GetTextSize(text_level, m_fontId, &w, &h);
		Gfx()->GetTextSize(text_speed, m_fontId, &w, &h);
		Gfx()->GetTextSize(text_total_virus, m_fontId, &w, &h);
		Gfx()->GetTextSize(text_virus_blue, m_fontId, &w, &h);
		Gfx()->GetTextSize(text_virus_yellow, m_fontId, &w, &h);
		Gfx()->GetTextSize(text_virus_red, m_fontId, &w, &h);

		Gfx()->DrawString(text_score, m_fontId, 205.0f, 275.0f, Color(255, 255, 255, 255));
		Gfx()->DrawString(text_level, m_fontId, 205.0f, 325.0f, Color(255, 255, 255, 255));
		Gfx()->DrawString(text_speed, m_fontId, 205.0f, 375.0f, Color(255, 255, 255, 255));
		Gfx()->DrawString(text_total_virus, m_fontId, 205.0f, 430.0f, Color(255, 255, 255, 255));
		Gfx()->DrawString(text_virus_blue, m_fontId, 585.0f, 400.0f, Color(255, 255, 255, 255));
		Gfx()->DrawString(text_virus_yellow, m_fontId, 585.0f, 440.0f, Color(255, 255, 255, 255));
		Gfx()->DrawString(text_virus_red, m_fontId, 585.0f, 480.0f, Color(255, 255, 255, 255));
	}
}

void Scene1::Update(float deltaTime)
{
	if (Input()->IsKeyDown(static_cast<int>(EKey::EKEY_BACKSPACE)))
	{
		World()->Load("Scene0");
	}
}



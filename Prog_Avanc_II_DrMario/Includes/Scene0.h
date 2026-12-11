#pragma once
#include "BaseScene.h"

class Scene0 : public homer::BaseScene	
{
public:
	Scene0() = default;
	~Scene0() override = default;

	void Load() override;
	void Draw() override;
	void Update(float deltaTime) override;
	void Unload() override;
private:
	size_t m_texBackground = 0;
	size_t m_fontId = 0;
	size_t m_musicId = 0;
	size_t m_sfxId = 0;
	float m_flashTimer = 0.0f;
	bool m_showText = true;
	void DrawBackground();
};
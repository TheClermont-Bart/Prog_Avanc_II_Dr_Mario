#pragma once
#include "BaseScene.h"

namespace homer { class Engine; }

class Scene1 : public homer::BaseScene
{
public:
	Scene1() = default;
	~Scene1() override = default;
	void Load() override;
	void Draw() override;
	void Update(float deltaTime) override;
	void Unload() override {};
private:
	homer::Engine* m_engine = nullptr;
	size_t m_fontId = 0;
	int m_score = 0;
	int m_level = 0;
	int m_speed = 0;
	int m_total_virus = 0;
	int m_virus_blue = 0;
	int m_virus_yellow = 0;
	int m_virus_red = 0;
};
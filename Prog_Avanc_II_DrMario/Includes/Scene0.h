#pragma once
#include "BaseScene.h"
#include <map>
#include <vector>
#include <string>
#include "IGfx.h"

typedef std::vector<RectI> TTileset;
typedef std::vector<std::vector<unsigned int>> TLayer;
typedef std::map<std::string, TLayer> TTilemap;


namespace homer { class Engine; }

class Scene0 : public homer::BaseScene	
{
public:
	Scene0() = default;
	~Scene0() override = default;
	void Load() override;
	void Draw();
	void Update(float deltaTime);
	void Unload();
private:
	size_t m_fontId = 0;
	size_t m_musicId = 0;
	size_t m_sfxId = 0;
	float m_flashTimer = 0.0f;
	bool m_showText = true;
};
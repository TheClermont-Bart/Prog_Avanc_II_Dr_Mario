#include "Scene0.h"
#include "Engine.h"
#include "Sprite.h"
#include "Atlas.h"
#include "Animation.h"
#include "ISfx.h"

void Scene0::Load()
{
	homer::Entity* entity = Instantiate("Animation");
	entity->x = 585.0f;
	entity->y = 415.0f;
	Animation * anima = entity->AddComponent<Animation>();
	anima->Load("images/mario_anim.png");
	anima->InitAnimation(2, 39, 40);
	anima->AddClip("idle", 0, 2, 1.0f);
	anima->Play("idle", true);
	anima->SetScale(5.0f);

	m_musicId = homer::Engine::Get()->Sound()->LoadMusic("audio/mainmenu_ambient.mp3");
	m_sfxId = homer::Engine::Get()->Sound()->LoadSound("audio/mainmenu_click.mp3");
	homer::Engine::Get()->Sound()->PlayMusic(m_musicId, 1);

	m_fontId = Gfx()->LoadFont("assets/Super_Arcade.ttf", 48);
	m_flashTimer = 0.0f;
	m_showText = true;
}

void Scene0::Update(float deltatime)
{
	if (Input()->IsKeyDown(static_cast<int>(EKey::EKEY_RETURN)))
	{
		homer::Engine::Get()->Sound()->PlaySFX(m_sfxId);
		Unload(); //Verifier si c'est nécessaire de faire un unload ici, car le load de la scene suivante va se faire juste après
		World()->Load("Scene1");
	}

	m_flashTimer += deltatime;
	if(m_flashTimer >= 0.5f)
	{
		m_flashTimer = 0.0f;
		m_showText = !m_showText;
	}
}

void Scene0::Draw()
{
	size_t bg = Gfx()->LoadTexture("images/mainmenu_background_resize.png");
	RectF dst{
		0.0f, 
		0.0f,
		static_cast<float>(homer::Engine::Get()->WindowWidth()),
		static_cast<float>(homer::Engine::Get()->WindowHeight())
	};
	Gfx()->DrawTexture(bg, dst, Color(255, 255, 255, 255));

	if (m_showText && m_fontId != static_cast<size_t>(-1))
	{
		const std::string text = "PRESS ENTER";
		int w = 0;
		int h = 0;
		Gfx()->GetTextSize(text, m_fontId, &w, &h);

		float x = (homer::Engine::Get()->WindowWidth() - w) * 0.5f;
		float y = (homer::Engine::Get()->WindowHeight() - h) * 0.5f;
		float offset = 20.0f;
		Gfx()->DrawString(text, m_fontId, x, y-offset, Color(255, 255, 255, 255));
	}
	
}

void Scene0::Unload()
{
	homer::Engine::Get()->Sound()->StopMusic();
}

#include "Scene1.h"
#include "Engine.h"
#include "Game.h"
#include "PlayerController.h"
#include "Board.h"
#include "Hud.h"

void Scene1::Load()
{
	m_texBackground = Gfx()->LoadTexture("images/level_background_resize.png");
	
	homer::Entity* gameEntity = Instantiate("Game");
	m_game = gameEntity->AddComponent<Game>();
	
	homer::Entity* boardEntity = Instantiate("Board");
	Board* board = boardEntity->AddComponent<Board>();
	board->Init(m_game);
	board->Start();
	
	homer::Entity* playerEntity = Instantiate("PlayerController");
	PlayerController* playerController = playerEntity->AddComponent<PlayerController>();
	playerController->Init(m_game);
	
	homer::Entity* hudEntity = Instantiate("Hud");
	m_hud = hudEntity->AddComponent<Hud>();
	m_hud->Start();

	m_musicId = homer::Engine::Get()->Sound()->LoadMusic("audio/level_music.mp3");
	homer::Engine::Get()->Sound()->PlayMusic(m_musicId, -1);

	size_t clean = homer::Engine::Get()->Sound()->LoadSound("audio/mainmenu_click.mp3");
	m_clearFeedback.SetSound(clean);

	size_t rotate = homer::Engine::Get()->Sound()->LoadSound("audio/rotate.mp3");
	m_rotateFeedback.SetSound(rotate);

	size_t lock = homer::Engine::Get()->Sound()->LoadSound("audio/lock.mp3");
	m_lockFeedback.SetSound(lock);

	m_game->AddObserver(m_hud);
	m_game->AddObserver(this);

	m_game->Start();
}

void Scene1::Unload()
{
	if(m_game != nullptr)
	{
		m_game->RemoveObserver(this);
		if (m_hud != nullptr)
		{
			m_game->RemoveObserver(m_hud);
		}
		m_game = nullptr;
	}
	m_hud = nullptr;
}

void Scene1::Draw()
{
	DrawBackground();
}

void Scene1::Update(float deltaTime)
{
	if (Input()->IsKeyDown(static_cast<int>(EKey::EKEY_BACKSPACE)))
	{
		World()->Load("Scene0");
	}
}

void Scene1::OnGameOver()
{
	World()->Load("Scene0");
}

void Scene1::OnScoreChanged(int score)
{
	m_clearFeedback.Trigger();
}

void Scene1::OnPillRotated()
{
	m_rotateFeedback.Trigger();
}

void Scene1::OnPillLock()
{
	m_lockFeedback.Trigger();
}

void Scene1::DrawBackground()
{
	RectF dst{
		0.0f,
		0.0f,
		static_cast<float>(homer::Engine::Get()->WindowWidth()),
		static_cast<float>(homer::Engine::Get()->WindowHeight())
	};
	Gfx()->DrawTexture(m_texBackground, dst, Color(255, 255, 255, 255));
}
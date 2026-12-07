#include "Game.h"
#include <cstdlib>
#include <ctime>

void Game::Start()
{
	srand(static_cast<unsigned>(time(nullptr)));

	m_score = 0;
	m_level = 1;
	m_speed = 1;
	m_fallDelay = 0.5f;

	StartNewGame();
}

void Game::StartNewGame()
{
	m_isResolving = false;
	m_isPillActive = false;
	m_fallTimer = 0.0f;
	m_gravityTimer = 0.0f;
	m_isLevelClear = false;
	m_isGameOver = false;

	m_grid.ClearGrid();

	int virusCount = m_level * 3;
	SpawnViruses(virusCount);
	RefreshVirusCounts();

	m_nextPill.Spawn(0, 0, Pill::RandomColor(), Pill::RandomColor());
	SpawnNextPill();
	NotifyHudComplete();
}

void Game::NextLevel()
{
	++m_level;

	m_isResolving = false;
	m_isPillActive = false;
	m_isLevelClear = true;
	m_levelClearTimer = m_levelClearDuration;

	m_grid.ClearGrid();

	RefreshVirusCounts();
	NotifyLevelChanged();
	NotifyVirusCountChanged();
}

void Game::Update(float deltaTime)
{
	if (m_isLevelClear)
	{
		UpdateLevel(deltaTime);
		return;
	}

	if (m_isResolving)
	{
		Resolve(deltaTime);
		return;
	}

	UpdatePillFall(deltaTime);
}

bool Game::TryMovePill(int dirx, int diry)
{
	if (!m_isPillActive) return false;

	return m_activePill.MovePill(m_grid, dirx, diry);
}

bool Game::TryRotatePill()
{
	if (!m_isPillActive) return false;

	if (!m_activePill.Rotate(m_grid))
	{
		return false;
	}

	NotifyPillRotated();
	return true;
}

void Game::UpdateLevel(float deltaTime)
{
	m_levelClearTimer -= deltaTime;
	if (m_levelClearTimer > 0.0f)
	{
		return;
	}

	m_isLevelClear = false;
	StartNewGame();
}

void Game::LockPill()
{
	m_activePill.LockIn(m_grid);
	m_isPillActive = false;
	m_gravityTimer = 0.0f;

	NotifyPillLock();

	if(TryCleanMatch())
	{
		m_isResolving = true;
	}
	else
	{
		SpawnNextPill();
	}

}

void Game::SetDrop(bool enabled)
{
	m_isDropping = enabled;
}

bool Game::TryCleanMatch()
{
	int virusesCleared = 0;
	int cleared = m_grid.CleanMatchCells(virusesCleared);

	if(cleared <= 0)
	{
		return false;
	}

	AddVirusScore(virusesCleared);
	return true;
}

void Game::SpawnNextPill()
{
	m_activePill = m_nextPill.Clone();
	m_activePill.SetPosition(3, 0);
	m_activePill.SetRotation(0);

	m_nextPill.Spawn(0, 0, Pill::RandomColor(), Pill::RandomColor());

	m_isPillActive = true;
	m_fallTimer = 0.0f;

	if (!m_activePill.CanPlace(m_grid, m_activePill.GetX(), m_activePill.GetY(), m_activePill.GetRotation()))
	{
		m_isPillActive = false;
		m_isGameOver = true;
		NotifyGameOver();
	}
}

void Game::UpdatePillFall(float deltaTime)
{
	if (!m_isPillActive)
	{
		return;
	}

	float delay = m_isDropping ? 0.05f : m_fallDelay;

	m_fallTimer += deltaTime;
	if (m_fallTimer < delay)
	{
		return;
	}

	m_fallTimer = 0.0f;

	if (!TryMovePill(0, 1))
	{
		LockPill();
	}
}

void Game::RefreshVirusCounts()
{
	m_grid.CountViruses(m_virusRed, m_virusBlue, m_virusYellow);
}

void Game::SpawnViruses(int count)
{
	int minY = Grid::height / 2;      // 8 avec height = 17
	int maxY = Grid::height - 1;      // 16
	int maxVirus = count * 20;

	int placed = 0;
	int virus = 0;

	while (placed < count && virus < maxVirus)
	{
		++virus;

		int x = rand() % Grid::width;
		int y = minY + rand() % (maxY - minY + 1);

		if (m_grid.IsCellEmpty(x, y))
		{
			Cell virusCell;
			virusCell.type = CellType::Virus;
			virusCell.color = Pill::RandomColor();
			m_grid.SetCell(x, y, virusCell);
			++placed;
		}
	}
}

void Game::AddVirusScore(int virusesCleared)
{
	m_score += virusesCleared * 100;
	RefreshVirusCounts();
	NotifyScoreChanged();
	NotifyVirusCountChanged();
}

void Game::Resolve(float deltaTime)
{
	m_gravityTimer += deltaTime;
	if (m_gravityTimer < m_gravityDelay)
	{
		return;
	}
	m_gravityTimer = 0.0f;

	if (m_grid.ApplyGravity())
	{
		return;
	}

	if(TryCleanMatch())
	{
		return;
	}

	m_isResolving = false;
	if(GetTotalViruses() == 0)
	{
		NextLevel();
		return;
	}

	SpawnNextPill();
}

void Game::AddObserver(IGameObserver* observer)
{
	if(observer == nullptr)
	{
		return;
	}

	m_observers.push_back(observer);
}

void Game::RemoveObserver(IGameObserver* observer)
{
	for (auto it = m_observers.begin(); it != m_observers.end(); ++it)
	{
		if (*it == observer)
		{
			m_observers.erase(it);
			return;
		}
	}
}

void Game::NotifyScoreChanged()
{
	for (IGameObserver* obs : m_observers)
	{
		obs->OnScoreChanged(m_score);
	}
}

void Game::NotifySpeedChanged()
{
	for (IGameObserver* obs : m_observers)
	{
		obs->OnSpeedChanged(m_speed);
	}
}

void Game::NotifyVirusCountChanged()
{
	for (IGameObserver* obs : m_observers)
	{
		obs->OnVirusCountChanged(GetTotalViruses(),m_virusBlue,m_virusRed,m_virusYellow);
	}
}

void Game::NotifyLevelChanged()
{
	for (IGameObserver* obs : m_observers)
	{
		obs->OnLevelChange(m_level, m_isLevelClear);
	}
}

void Game::NotifyGameOver()
{
	for (IGameObserver* obs : m_observers)
	{
		obs->OnGameOver();
	}
}

void Game::NotifyPillRotated()
{
	for (IGameObserver* obs : m_observers)
	{
		obs->OnPillRotated();
	}
}

void Game::NotifyPillLock()
{
	for (IGameObserver* obs : m_observers)
	{
		obs->OnPillLock();
	}
}

void Game::NotifyHudComplete()
{
	NotifyScoreChanged();
	NotifyLevelChanged();
	NotifySpeedChanged();
	NotifyVirusCountChanged();
}

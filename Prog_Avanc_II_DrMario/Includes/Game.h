#pragma once
#include "Component.h"
#include "IUpdateable.h"
#include "Grid.h"
#include "Pill.h"
#include "IGameObserver.h"
#include <vector>

class Game: public Component, public IUpdateable
{
public:
	void Start() override;
	void Update(float deltaTime) override;
	void StartNewGame();
	void NextLevel();
	bool TryMovePill(int dirx, int diry);
	bool TryRotatePill();
	void SetDrop(bool enabled);
	bool IsLevelClear() const { return m_isLevelClear; }

	Grid& GetGrid() { return m_grid; }
	Pill& GetActivePill() { return m_activePill; }

	int GetScore() { return m_score; }
	int GetLevel() { return m_level; }
	int GetSpeed() { return m_speed; }
	int GetTotalViruses() { return m_virusRed + m_virusBlue + m_virusYellow; }
	bool IsGameOver() { return m_isGameOver; }
	bool IsPillActive() { return m_isPillActive; }

	void AddObserver(IGameObserver* observer);
	void RemoveObserver(IGameObserver* observer);
private:
	Grid m_grid;
	Pill m_activePill;
	Pill m_nextPill;
	bool m_isPillActive = false;
	bool m_isDropping = false;
	bool m_isResolving = false;
	bool m_isGameOver = false;
	float m_fallTimer = 0.0f;
	float m_fallDelay = 0.5f;
	float m_gravityTimer = 0.0f;
	float m_gravityDelay = 0.08f;
	int m_score = 0;
	int m_level = 1;
	int m_speed = 1;
	int m_virusRed = 0;
	int m_virusBlue = 0;
	int m_virusYellow = 0;
	bool m_isLevelClear = false;
	float m_levelClearTimer = 0.0f;
	float m_levelClearDuration = 2.0f;
	void UpdateLevel(float deltaTime);
	bool TryCleanMatch();
	void LockPill();
	void SpawnNextPill();
	void UpdatePillFall(float deltaTime);
	void SpawnViruses(int count);
	void Resolve(float deltaTime);
	void RefreshVirusCounts();
	void AddVirusScore(int virusesCleared);
	std::vector<IGameObserver*> m_observers;
	void NotifyScoreChanged();
	void NotifyLevelChanged();
	void NotifySpeedChanged();
	void NotifyVirusCountChanged();
	void NotifyGameOver();
	void NotifyPillRotated();
	void NotifyPillLock();
	void NotifyHudComplete();
};
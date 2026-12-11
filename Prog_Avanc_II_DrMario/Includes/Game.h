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
	/// <summary>
	/// starts a new game
	/// </summary>
	void StartNewGame();
	/// <summary>
	/// advances the game to the next level
	/// </summary>
	void NextLevel();
	/// <summary>
	/// attempts to move the pill by the specified direction on the grid
	/// </summary>
	/// <param name="dirx"></param>
	/// <param name="diry"></param>
	/// <returns></returns>
	bool TryMovePill(int dirx, int diry);
	/// <summary>
	/// attempts to rotate the pill on the grid
	/// </summary>
	/// <returns></returns>
	bool TryRotatePill();
	/// <summary>
	/// enables or disables the pill drop
	/// </summary>
	/// <param name="enabled"></param>
	void SetDrop(bool enabled);
	/// <summary>
	/// checks if the current level is clear
	/// </summary>
	/// <returns></returns>
	bool IsLevelClear() const { return m_isLevelClear; }
	/// <summary>
	/// gets the game grid
	/// </summary>
	/// <returns></returns>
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
	std::vector<IGameObserver*> m_observers;
	/// <summary>
	/// updates the level state
	/// </summary>
	/// <param name="deltaTime"></param>
	void UpdateLevel(float deltaTime);
	/// <summary>
	/// attempts to clean a match on the grid
	/// </summary>
	/// <returns></returns>
	bool TryCleanMatch();
	/// <summary>
	/// locks the active pill in place on the grid
	/// </summary>
	void LockPill();
	/// <summary>
	/// spawns the next pill
	/// </summary>
	void SpawnNextPill();
	/// <summary>
	/// updates the pill fall state
	/// </summary>
	/// <param name="deltaTime"></param>
	void UpdatePillFall(float deltaTime);
	/// <summary>
	/// spawns the specified number of viruses
	/// </summary>
	/// <param name="count"></param>
	void SpawnViruses(int count);
	/// <summary>
	/// resolves the game state
	/// </summary>
	/// <param name="deltaTime"></param>
	void Resolve(float deltaTime);
	/// <summary>
	/// refreshes the counts of each virus color
	/// </summary>
	void RefreshVirusCounts();
	/// <summary>
	/// adds to the score based on the number of viruses cleared
	/// </summary>
	/// <param name="virusesCleared"></param>
	void AddVirusScore(int virusesCleared);
	/// <summary>
	/// notifies observers that the score has changed
	/// </summary>
	void NotifyScoreChanged();
	/// <summary>
	/// notifies observers that the level has changed
	/// </summary>
	void NotifyLevelChanged();
	/// <summary>
	/// notifies observers that the speed has changed
	/// </summary>
	void NotifySpeedChanged();
	/// <summary>
	/// notifies observers that the virus count has changed
	/// </summary>
	void NotifyVirusCountChanged();
	/// <summary>
	/// notifies observers that the game is over
	/// </summary>
	void NotifyGameOver();
	/// <summary>
	/// notifies observers that the pill has been rotated
	/// </summary>
	void NotifyPillRotated();
	/// <summary>
	/// notifies observers that the pill has been locked in place
	/// </summary>
	void NotifyPillLock();
	/// <summary>
	/// notifies observers that the HUD has been completed
	/// </summary>
	void NotifyHudComplete();
};
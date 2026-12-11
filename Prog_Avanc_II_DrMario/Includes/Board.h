#pragma once
#include "CellType.h"
#include "Component.h"
#include "IDrawable.h"

class Game;

class Board : public Component, public IDrawable
{
public:
	void Init(Game* game) { m_game = game; }
	void Start() override;
	void Draw() override;

private:
	Game* m_game = nullptr;
	float m_gridX = 296.0f;
	float m_gridY = 91.5f;
	float m_cellSize = 26.0f;
	size_t m_texPillRed = 0;
	size_t m_texPillBlue = 0;
	size_t m_texPillYellow = 0;
	size_t m_texVirusRed = 0;
	size_t m_texVirusBlue = 0;
	size_t m_texVirusYellow = 0;
	/// <summary>
	/// draws the grid cells
	/// </summary>
	/// <param name="game"></param>
	void DrawGridCells(Game& game);
	/// <summary>
	/// draws the active pill
	/// </summary>
	/// <param name="game"></param>
	void DrawActivePill(Game& game);
	/// <summary>
	/// draws a half of a pill
	/// </summary>
	/// <param name="cellX"></param>
	/// <param name="cellY"></param>
	/// <param name="color"></param>
	void DrawPillHalf(int cellX, int cellY, PillColor color);
};
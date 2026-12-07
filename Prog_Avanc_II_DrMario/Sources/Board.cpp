#include "Board.h"
#include "Game.h"
#include "Engine.h"
#include "Grid.h"
#include "Pill.h"

void Board::Start()
{
	m_texPillRed = Gfx()->LoadTexture("images/Pills/pill_red.png");
	m_texPillBlue = Gfx()->LoadTexture("images/Pills/pill_blue.png");
	m_texPillYellow = Gfx()->LoadTexture("images/Pills/pill_yellow.png");
	m_texVirusRed = Gfx()->LoadTexture("images/Virus/virus_rouge.png");
	m_texVirusBlue = Gfx()->LoadTexture("images/Virus/virus_blue.png");
	m_texVirusYellow = Gfx()->LoadTexture("images/Virus/virus_yellow.png");
}

void Board::Draw()
{
	if(!m_game)
	{
		return;
	}

	DrawGridCells(*m_game);
	DrawActivePill(*m_game);
}

void Board::DrawGridCells(Game& game)
{
	for (int y = 0; y < Grid::height; ++y)
	{
		for (int x = 0; x < Grid::width; ++x)
		{
			const Cell& cell = game.GetGrid().GetCell(x, y);
			if (cell.type == CellType::None)
			{
				continue;
			}

			float px = m_gridX + x * m_cellSize;
			float py = m_gridY + y * m_cellSize;

			if (cell.type == CellType::Virus)
			{
				size_t texVirus = m_texVirusRed;
				if (cell.color == PillColor::Blue)   texVirus = m_texVirusBlue;
				if (cell.color == PillColor::Yellow) texVirus = m_texVirusYellow;

				RectF dst{ px, py, m_cellSize, m_cellSize };
				Gfx()->DrawTexture(texVirus, dst, Color(255, 255, 255, 255));
				continue;
			}

			if (cell.type == CellType::Pill)
			{
				DrawPillHalf(x, y, cell.color);
				continue;
			}
		}
	}
}

void Board::DrawActivePill(Game& game)
{
	if (!game.IsPillActive())
	{
		return;
	}

	Pill& pill = game.GetActivePill();
	int x1, y1, x2, y2;
	pill.GetCells(x1, y1, x2, y2);

	DrawPillHalf(x1, y1, pill.GetColor1());
	DrawPillHalf(x2, y2, pill.GetColor2());
}

void Board::DrawPillHalf(int cellX, int cellY, PillColor color)
{
	size_t texPill = m_texPillRed;
	if (color == PillColor::Blue)   texPill = m_texPillBlue;
	if (color == PillColor::Yellow) texPill = m_texPillYellow; 

	int tw = 0, th = 0;
	Gfx()->GetTexture(texPill, &tw, &th);

	float px = m_gridX + cellX * m_cellSize;
	float py = m_gridY + cellY * m_cellSize;

	RectI src{ 0, 0, tw, th / 2 }; // moitié haut du PNG
	RectF dst{ px, py, m_cellSize, m_cellSize };

	Flip flip{};
	Gfx()->DrawTexture(texPill, src, dst, 0.0, flip, Color(255, 255, 255, 255));
}
#include "Grid.h"

void Grid::ClearGrid()
{
	for(int i = 0; i < height; ++i)
	{
		for(int j = 0; j < width; ++j)
		{
			m_cells[i][j] = Cell{};
		}
	}
}

void Grid::ClearCell(int x, int y)
{
	if (!IsInBounds(x, y))
	{
		return;
	}

	int pairId = m_cells[y][x].pairId;
	int partnerX = m_cells[y][x].partnerX;
	int partnerY = m_cells[y][x].partnerY;
	m_cells[y][x] = Cell{};

	if (pairId == 0)
	{
		return;
	}

	if (IsInBounds(partnerX, partnerY) && m_cells[partnerY][partnerX].pairId == pairId)
	{
		m_cells[partnerY][partnerX].pairId = 0;
	}
}

bool Grid::IsCellEmpty(int x, int y) const
{
	if(!IsInBounds(x, y))
	{
		return false;
	}

	return m_cells[y][x].type == CellType::None;
}

bool Grid::IsInBounds(int x, int y) const
{
	return x >= 0 && x < width && y >= 0 && y < height;
}

const Cell& Grid::GetCell(int x, int y)
{
	return m_cells[y][x];
}

void Grid::SetCell(int x, int y,const Cell& cell)
{
	if(!IsInBounds(x, y))
	{
		return;
	}

	m_cells[y][x] = cell;
}

void Grid::CheckHorizontalMatch(bool toClear[height][width])
{
	for (int y = 0; y < height; ++y)
	{
		int x = 0;
		while (x < width)
		{
			if (m_cells[y][x].color == PillColor::None)
			{
				++x;
				continue;
			}

			const PillColor color = m_cells[y][x].color;
			const int start = x;

			while (x < width && m_cells[y][x].color == color)
			{
				++x;
			}

			if (x - start >= MATCH_COUNT)
			{
				for (int i = start; i < x; ++i)
				{
					toClear[y][i] = true;
				}
			}
		}
	}
}

void Grid::CheckVerticalMatch(bool toClear[height][width])
{
	for (int x = 0; x < width; ++x)
	{
		int y = 0;
		while (y < height)
		{
			if (m_cells[y][x].color == PillColor::None)
			{
				++y;
				continue;
			}

			const PillColor color = m_cells[y][x].color;
			const int start = y;

			while (y < height && m_cells[y][x].color == color)
			{
				++y;
			}

			if (y - start >= MATCH_COUNT)
			{
				for (int i = start; i < y; ++i)
				{
					toClear[i][x] = true;
				}
			}
		}
	}
}

bool Grid::DropSingle(int x, int y, bool current[height][width])
{
	if(!IsCellEmpty(x, y+1))
	{
		return false;
	}

	m_cells[y + 1][x] = m_cells[y][x];
	m_cells[y][x] = Cell{};
	current[y + 1][x] = true;

	return  true;
}

bool Grid::DropPair(int x, int y, int partnerX, int partnerY, bool current[height][width])
{
	current[y][x] = true;
	current[partnerY][partnerX] = true;

	auto canFall = [&](int cx, int cy, int ox, int oy) -> bool
		{
			int belowY = cy + 1;
			if (cx == ox && belowY == oy)
			{
				return true;
			}
			return IsCellEmpty(cx, belowY);
		};

	if (!canFall(x, y, partnerX, partnerY) || !canFall(partnerX, partnerY, x, y))
	{
		return false;
	}

	bool moveSelfFirst = (y > partnerY) || (y == partnerY && x > partnerX);

	auto moveOne = [&](int cx, int cy)
		{
			m_cells[cy + 1][cx] = m_cells[cy][cx];
			m_cells[cy][cx] = Cell{};
			current[cy + 1][cx] = true;
		};

	if (moveSelfFirst)
	{
		moveOne(x, y);
		moveOne(partnerX, partnerY);
	}
	else
	{
		moveOne(partnerX, partnerY);
		moveOne(x, y);
	}

	m_cells[y + 1][x].partnerX = partnerX;
	m_cells[y + 1][x].partnerY = partnerY + 1;

	m_cells[partnerY + 1][partnerX].partnerX = x;
	m_cells[partnerY + 1][partnerX].partnerY = y + 1;

	return true;
}

int Grid::CleanMatchCells(int& outVirusesCleared)
{
	bool toClear[height][width]{};
	outVirusesCleared = 0;

	CheckHorizontalMatch(toClear);
	CheckVerticalMatch(toClear);

	int cleared = 0;
	for (int y = 0; y < height; ++y)
	{
		for (int x = 0; x < width; ++x)
		{
			if (toClear[y][x])
			{
				if (m_cells[y][x].type == CellType::Virus)
				{
					++outVirusesCleared;
				}
				ClearCell(x, y);
				++cleared;
			}
		}
	}

	return cleared;
}

bool Grid::ApplyGravity()
{
	bool moved = false;
	bool current[height][width]{};

	for (int y = height - 2; y >= 0; --y)
	{
		for (int x = 0; x < width; ++x)
		{
			if (current[y][x] || m_cells[y][x].type != CellType::Pill)
			{
				continue;
			}

			int pairId = m_cells[y][x].pairId;
			if (pairId == 0)
			{
				if (DropSingle(x, y, current))
				{
					moved = true;
				}
				continue;
			}

			int partnerX = m_cells[y][x].partnerX;
			int partnerY = m_cells[y][x].partnerY;

			if (!IsInBounds(partnerX, partnerY) || m_cells[partnerY][partnerX].pairId != pairId)
			{
				continue;
			}

			if (DropPair(x, y, partnerX, partnerY, current))
			{
				moved = true;
			}
		}
	}

	return moved;
}

void Grid::CountViruses(int& red, int& blue, int& yellow)
{
	red = 0;
	blue = 0;
	yellow = 0;

	for (int y = 0; y < height; ++y)
	{
		for (int x = 0; x < width; ++x)
		{
			if (m_cells[y][x].type != CellType::Virus)
			{
				continue;
			}
			if (m_cells[y][x].color == PillColor::Red)
			{
				++red;
			}    
			if (m_cells[y][x].color == PillColor::Blue)
			{
				++blue;
			}   
			if (m_cells[y][x].color == PillColor::Yellow) 
			{
				++yellow; 
			}
		}
	}
}

int Grid::NextPairId()
{
	return m_nextPairId++;
}
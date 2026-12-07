#include "Pill.h"
#include "Grid.h"
#include <cstdlib>

void Pill::Spawn(int x, int y, PillColor color1, PillColor color2)
{
	m_x = x;
	m_y = y;
	m_color1 = color1;
	m_color2 = color2;
	m_rotation = 0; 
}

void Pill::GetCellsAt(int x, int y, int rotation, int& x1, int& y1, int& x2, int& y2)
{
	x1 = x;
	y1 = y;
	x2 = x;
	y2 = y;

	switch (rotation)
	{
		case 0: 
			x2 = x + 1; 
			y2 = y;
			break;
		case 1: 
			x2 = x;     
			y2 = y + 1; 
			break;
		case 2: 
			x2 = x - 1; 
			y2 = y;     
			break;
		case 3: 
			x2 = x;     
			y2 = y - 1; 
			break;
		default: 
			break;
	}
}

void Pill::GetCells(int& x1, int& y1, int& x2, int& y2)
{
	GetCellsAt(m_x, m_y, m_rotation, x1, y1, x2, y2);
}

void Pill::SetPosition(int x, int y)
{
	m_x = x;
	m_y = y;
}

void Pill::SetRotation(int rotation)
{
	m_rotation = rotation;
}

bool Pill::CanPlace(Grid& grid, int x, int y, int rotation)
{
	int x1, y1, x2, y2;
	GetCellsAt(x, y, rotation, x1, y1, x2, y2);
	return grid.IsCellEmpty(x1, y1) && grid.IsCellEmpty(x2, y2);
}

bool Pill::MovePill(Grid& grid, int dirx, int diry)
{
	int nx = m_x + dirx;
	int ny = m_y + diry;

	if (!CanPlace(grid, nx, ny, m_rotation))
	{
		return false;
	}

	SetPosition(nx, ny);
	return true;
}

bool Pill::Rotate(Grid& grid)
{
	int nextRot = (m_rotation + 1) % 4;

	if (!CanPlace(grid, m_x, m_y, nextRot))
	{
		return false;
	}

	SetRotation(nextRot);
	return true;
}

void Pill::LockIn(Grid& grid)
{
	int x1, y1, x2, y2;
	GetCells(x1, y1, x2, y2);

	int pairId = grid.NextPairId();

	Cell half1;
	half1.type = CellType::Pill;
	half1.color = m_color1;
	half1.pairId = pairId;
	half1.partnerX = x2;
	half1.partnerY = y2;
	grid.SetCell(x1, y1, half1);

	Cell half2;
	half2.type = CellType::Pill;
	half2.color = m_color2;
	half2.pairId = pairId;
	half2.partnerX = x1;
	half2.partnerY = y1;
	grid.SetCell(x2, y2, half2);
}

PillColor Pill::RandomColor()
{
	const int r = rand() % 3;

	if (r == 0) 
	{
		return PillColor::Red;
	}

	if (r == 1) 
	{
		return PillColor::Blue;
	}

	return PillColor::Yellow;
}

Pill Pill::Clone()
{
	Pill clone;
	clone.m_x = m_x;
	clone.m_y = m_y;
	clone.m_rotation = m_rotation;
	clone.m_color1 = m_color1;
	clone.m_color2 = m_color2;

	return clone;
}


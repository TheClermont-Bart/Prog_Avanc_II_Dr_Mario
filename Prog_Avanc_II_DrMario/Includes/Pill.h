#pragma once
#include "CellType.h"

class Grid;

class Pill
{
public:
	Pill() = default;

	void Spawn(int x, int y, PillColor color1, PillColor color2);

	void GetCells(int& x1, int& y1, int& x2, int& y2);
	void GetCellsAt(int x, int y, int rotation, int& x1, int& y1, int& x2, int& y2);

	int GetX() { return m_x; }
	int GetY() { return m_y; }
	int GetRotation() { return m_rotation; }
	PillColor GetColor1() { return m_color1; }
	PillColor GetColor2() { return m_color2; }
	static PillColor RandomColor();

	void SetPosition(int x, int y);	
	void SetRotation(int rotation);

	bool CanPlace(Grid& grid, int x, int y, int rotation);
	bool MovePill(Grid& grid, int dirx, int diry);
	bool Rotate(Grid& grid);
	void LockIn(Grid& grid);

	Pill Clone();
private:
	int m_x = 0;
	int m_y = 0;
	int m_rotation = 0;
	PillColor m_color1 = PillColor::None;
	PillColor m_color2 = PillColor::None;
};
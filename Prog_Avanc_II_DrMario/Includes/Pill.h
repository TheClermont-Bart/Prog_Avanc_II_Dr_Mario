#pragma once
#include "CellType.h"

class Grid;

class Pill
{
public:
	Pill() = default;
	/// <summary>
	/// spawns a new pill at the specified coordinates with the given colors
	/// </summary>
	/// <param name="x"></param>
	/// <param name="y"></param>
	/// <param name="color1"></param>
	/// <param name="color2"></param>
	void Spawn(int x, int y, PillColor color1, PillColor color2);
	/// <summary>
	/// returns the coordinates of the cells that make up the pill
	/// </summary>
	/// <param name="x1"></param>
	/// <param name="y1"></param>
	/// <param name="x2"></param>
	/// <param name="y2"></param>
	void GetCells(int& x1, int& y1, int& x2, int& y2);
	/// <summary>
	/// returns the coordinates of the cells that make up the pill at the specified position and rotation
	/// </summary>
	/// <param name="x"></param>
	/// <param name="y"></param>
	/// <param name="rotation"></param>
	/// <param name="x1"></param>
	/// <param name="y1"></param>
	/// <param name="x2"></param>
	/// <param name="y2"></param>
	void GetCellsAt(int x, int y, int rotation, int& x1, int& y1, int& x2, int& y2);

	int GetX() { return m_x; }
	int GetY() { return m_y; }
	int GetRotation() { return m_rotation; }
	PillColor GetColor1() { return m_color1; }
	PillColor GetColor2() { return m_color2; }
	static PillColor RandomColor();

	void SetPosition(int x, int y);	
	void SetRotation(int rotation);
	/// <summary>
	/// checks if the pill can be placed at the specified position and rotation on the grid
	/// </summary>
	/// <param name="grid"></param>
	/// <param name="x"></param>
	/// <param name="y"></param>
	/// <param name="rotation"></param>
	/// <returns></returns>
	bool CanPlace(Grid& grid, int x, int y, int rotation);
	/// <summary>
	/// attempts to move the pill by the specified direction on the grid
	/// </summary>
	/// <param name="grid"></param>
	/// <param name="dirx"></param>
	/// <param name="diry"></param>
	/// <returns></returns>
	bool MovePill(Grid& grid, int dirx, int diry);
	/// <summary>
	/// attempts to rotate the pill on the grid
	/// </summary>
	/// <param name="grid"></param>
	/// <returns></returns>
	bool Rotate(Grid& grid);
	/// <summary>
	/// locks the pill in place on the grid
	/// </summary>
	/// <param name="grid"></param>
	void LockIn(Grid& grid);
	/// <summary>
	/// creates a copy of the pill
	/// </summary>
	/// <returns></returns>
	Pill Clone();
private:
	int m_x = 0;
	int m_y = 0;
	int m_rotation = 0;
	PillColor m_color1 = PillColor::None;
	PillColor m_color2 = PillColor::None;
};
#pragma once
#include "CellType.h"

class Grid
{
public:
	Grid() = default;
	void ClearGrid();

	/// <summary>
	/// checks if the cell at the specified coordinates is empty
	/// </summary>
	/// <param name="x"></param>
	/// <param name="y"></param>
	/// <returns></returns>
	bool IsCellEmpty(int x, int y) const;
	/// <summary>
	/// checks if the specified coordinates are within the bounds of the grid
	/// </summary>
	/// <param name="x"></param>
	/// <param name="y"></param>
	/// <returns></returns>
	bool IsInBounds(int x, int y) const;
	/// <summary>
	/// returns the cell at the specified coordinates
	/// </summary>
	/// <param name="x"></param>
	/// <param name="y"></param>
	/// <returns></returns>
	const Cell& GetCell(int x, int y);
	/// <summary>
	/// sets the cell at the specified coordinates
	/// </summary>
	/// <param name="x"></param>
	/// <param name="y"></param>
	/// <param name="cell"></param>
	void SetCell(int x, int y,const Cell& cell);
	/// <summary>
	/// scans the grid for matches and clears them, returning the number of viruses cleared
	/// </summary>
	/// <param name="virusesCleared"></param>
	/// <returns></returns>
	int CleanMatchCells(int& virusesCleared);
	bool ApplyGravity();
	void ClearCell(int x, int y);
	/// <summary>
	/// counts the number of viruses of each color in the grid
	/// </summary>
	/// <param name="red"></param>
	/// <param name="blue"></param>
	/// <param name="yellow"></param>
	void CountViruses(int& red, int& blue, int& yellow);
	/// <summary>
	/// returns the next pair ID
	/// </summary>
	/// <returns></returns>
	int NextPairId();
	
	static const int width = 8;
	static const int height = 17;
	static const int MATCH_COUNT = 3;
private:
	Cell m_cells[height][width]{};
	int m_nextPairId = 1;
	/// <summary>
	/// checks for horizontal matches in the grid and marks them for clearing
	/// </summary>
	/// <param name="toClear"></param>
	void CheckHorizontalMatch(bool toClear[height][width]);
	/// <summary>
	/// checks for vertical matches in the grid and marks them for clearing
	/// </summary>
	/// <param name="toClear"></param>
	void CheckVerticalMatch(bool toClear[height][width]);
	/// <summary>
	/// attempts to drop a single cell down if possible
	/// </summary>
	/// <param name="x"></param>
	/// <param name="y"></param>
	/// <param name="current"></param>
	/// <returns></returns>
	bool DropSingle(int x, int y, bool current[height][width]);
	/// <summary>
	/// attempts to drop a pair of cells down if possible
	/// </summary>
	/// <param name="x"></param>
	/// <param name="y"></param>
	/// <param name="partnerX"></param>
	/// <param name="partnerY"></param>
	/// <param name="current"></param>
	/// <returns></returns>
	bool DropPair(int x, int y, int partnerX, int partnerY, bool current[height][width]);
};
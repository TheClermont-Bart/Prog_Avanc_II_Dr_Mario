#pragma once
#include "CellType.h"

class Grid
{
public:
	Grid() = default;
	void ClearGrid();

	bool IsCellEmpty(int x, int y) const;
	bool IsInBounds(int x, int y) const;
	const Cell& GetCell(int x, int y);
	void SetCell(int x, int y,const Cell& cell);
	
	int CleanMatchCells(int& outVirusesCleared);
	bool ApplyGravity();
	void ClearCell(int x, int y);
	void CountViruses(int& red, int& blue, int& yellow);
	int NextPairId();
	
	static const int width = 8;
	static const int height = 17;
	static const int MATCH_COUNT = 3;
private:
	Cell m_cells[height][width]{};
	int m_nextPairId = 1;
	void CheckHorizontalMatch(bool toClear[height][width]);
	void CheckVerticalMatch(bool toClear[height][width]);
	bool DropSingle(int x, int y, bool current[height][width]);
	bool DropPair(int x, int y, int partnerX, int partnerY, bool current[height][width]);
};
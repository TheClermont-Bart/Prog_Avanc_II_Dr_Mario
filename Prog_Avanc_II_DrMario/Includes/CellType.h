#pragma once

enum class PillColor
{
	None = 0,
	Red,
	Blue,
	Yellow
};

enum class CellType
{
	None = 0,
	Pill,
	Virus
};

struct Cell
{
	PillColor color = PillColor::None;
	CellType type = CellType::None;
	int pairId = 0;
	int partnerX = 0;
	int partnerY = 0;
};
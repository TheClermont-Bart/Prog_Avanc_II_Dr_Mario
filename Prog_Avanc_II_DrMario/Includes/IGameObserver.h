#pragma once

class IGameObserver
{
public:
	virtual ~IGameObserver() = default;
	virtual void OnScoreChanged(int score){}
	virtual void OnSpeedChanged(int speed){}
	virtual void OnLevelChange(int level, bool showClear){}
	virtual void OnVirusCountChanged(int total, int blue, int red, int yellow){}
	virtual void OnGameOver(){}
	virtual void OnPillRotated(){}
	virtual void OnPillLock(){}
};
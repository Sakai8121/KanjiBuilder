#pragma once
#include <DxLib.h>

class Time
{
public:
	Time() = default;
	~Time() = default;
	Time(const Time&) = delete;
	Time& operator=(const Time&) = delete;
	Time(Time&&) = delete;
	Time& operator=(Time&&) = delete;

	void Update();
	void Reset();
	float GetDeltaTime() const { return _deltaTime; }
	float GetTotalTime() const { return _totalTime; }
private:
	LONGLONG _prevCount = 0;
	float _deltaTime = 0.0f;
	float _totalTime = 0.0f;
};


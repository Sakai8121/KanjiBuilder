#pragma once

struct FrameTime
{
	float deltaTime;         // 倍率を掛けた時間（ゲーム内の動き用）
	float unscaledDeltaTime; // 倍率なしの実時間・上限0.1秒（UIなど）
};
#pragma once

class UI
{
private:
    int startTime;      // ゲーム開始時間
    int remainingTime;  // 残り時間

public:
    UI();

    void Update();
    void Draw()const;
    void Reset();

    int GetRemainingTime() const;
    bool IsTimeUp() const;
};
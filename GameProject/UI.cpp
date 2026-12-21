#include "DxLib.h"
#include "UI.h"
#include"config.h"
namespace
{
    constexpr int TIME_LIMIT = 120;
    constexpr int SCREEN_WIDTH = 1920;
}

UI::UI()
{
    Reset();
}

void UI::Reset()
{
    startTime = GetNowCount();
    remainingTime = TIME_LIMIT;
}

void UI::Update()
{
    // ゲーム開始から経過した秒数
    int elapsedTime = (GetNowCount() - startTime) / 1000;

    // 残り時間を計算
    remainingTime = TIME_LIMIT - elapsedTime;

    // 0秒以下にならないようにする
    if (remainingTime < 0)
    {
        remainingTime = 0;
    }
}


void UI::Draw() const
{
    int centerX = Config::Width / 2;

    int minutes = remainingTime / 60;
    int seconds = remainingTime % 60;

    unsigned int color = GetColor(255, 255, 255);

    // 残り10秒以下で赤色
    if (remainingTime <= 10)
    {
        color = GetColor(255, 0, 0);
    }

    // タイマーの背景
    DrawBox(
        centerX - 120, 5,
        centerX + 120, 80,
        GetColor(30, 30, 30),
        TRUE
    );

    // 残り時間の表示
    DrawExtendFormatString(
        centerX - GetDrawStringWidth("00:00", 5) * 3 / 2,
        15,
        3.0, 3.0,
        color,
        "%02d:%02d",
        minutes, seconds
    );
}

int UI::GetRemainingTime()const
{
    return remainingTime;
}
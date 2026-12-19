#include "DxLib.h"
#include "GameOver.h"

GameOverScene::GameOverScene()
{
    FontHandle = -1;
}

GameOverScene::~GameOverScene()
{
    // フォントの解放
    if (FontHandle != -1)
    {
        DeleteFontToHandle(FontHandle);
    }
}

void GameOverScene::Init()
{
    // ゲームオーバー画面用フォント
    FontHandle = CreateFontToHandle("メイリオ",80,3,DX_FONTTYPE_NORMAL);
}

void GameOverScene::Draw()
{
    // 背景
    DrawBox(0, 0,1920, 1080,GetColor(30, 0, 0),TRUE);

    // GAME OVER表示
    DrawStringToHandle(700, 400,"GAME OVER",GetColor(255, 50, 50),FontHandle);

    // 説明
    DrawString(800, 550,"You Were Caught...",GetColor(255, 255, 255));
}

void GameOverScene::Update()
{
    // 今後、タイトルへ戻る処理などを追加
}

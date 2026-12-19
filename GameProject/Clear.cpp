#include "DxLib.h"
#include "Clear.h"

ClearScene::ClearScene()
{
    FontHandle = -1;
}

ClearScene::~ClearScene()
{
    //フォントの解放
    if (FontHandle != -1)
    {
        DeleteFontToHandle(FontHandle);
    }
}

void ClearScene::Init()
{
    //クリア画面用フォント
    FontHandle = CreateFontToHandle("メイリオ",80,3,DX_FONTTYPE_NORMAL);
}

void ClearScene::Draw()
{
    //背景
    DrawBox(0, 0,1920,1080,GetColor(15, 20, 30),TRUE);

    //GAME CLEAR表示
    DrawStringToHandle(710,400,"GAME CLEAR!",GetColor(255, 220, 50),FontHandle);

    // 説明
    DrawString(850,550,"You Escaped!",GetColor(255, 255, 255));}

void ClearScene::Update()
{
    // 今後、タイトルへ戻る処理などを追加
}

#include"DxLib.h"
#include"Player.h"
#include"Enemy.h"
#include"StageMap.h"
#include"Config.h"
#include"GameScene.h"
#include <cstdlib>
#include <ctime>
#include "TitleScene.h"


int WINAPI WinMain(HINSTANCE, HINSTANCE, LPSTR, int)
{
	ChangeWindowMode(FALSE);

	if (DxLib_Init() == -1)	return -1;

	SetGraphMode(1920, 1080, 32);

	SetDrawScreen(DX_SCREEN_BACK);

	GameScene gameScene;

	TitleScene title(1920,1080);
	while (ProcessMessage() == 0 && CheckHitKey(KEY_INPUT_ESCAPE) == 0)
	{
		ClearDrawScreen();
		
		gameScene.Update();
		gameScene.Draw();
		// ループ内
		TitleAction result = title.Update();
		title.Draw();
		if (result == TitleAction::Start) {
			// ゲーム本編へ
		}
		else if (result == TitleAction::Exit) {
			// ループを抜けて終了
			break;
		}
		ScreenFlip();
	}

	DxLib_End();
	return 0;

}

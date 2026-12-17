#include"DxLib.h"
#include "TitleScene.h"

int WINAPI WinMain(HINSTANCE, HINSTANCE, LPSTR, int)
{
	ChangeWindowMode(TRUE);

	if (DxLib_Init() == -1)	return -1;

	SetGraphMode(1920, 1080, 32);

	SetDrawScreen(DX_SCREEN_BACK);

	TitleScene title(1920,1080);
	while (ProcessMessage() == 0 && CheckHitKey(KEY_INPUT_ESCAPE) == 0)
	{
		ClearDrawScreen();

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
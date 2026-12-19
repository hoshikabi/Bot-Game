#include"DxLib.h"
#include"Player.h"
#include"Enemy.h"
#include"StageMap.h"
#include"Config.h"
#include"GameScene.h"
#include <cstdlib>
#include <ctime>
#include "TitleScene.h"
#include"SoundManager.h"
#include"GameManager.h"


int WINAPI WinMain(HINSTANCE, HINSTANCE, LPSTR, int)
{
	ChangeWindowMode(FALSE);

	if (DxLib_Init() == -1)	return -1;

	SetGraphMode(Config::Width,Config::Height , 32);

	SetDrawScreen(DX_SCREEN_BACK);
	SetMouseDispFlag(TRUE);
	{
		GameManager manager(Config::Width, Config::Height);
		SoundManager::GetInstance().Init();
		while (ProcessMessage() == 0 && CheckHitKey(KEY_INPUT_ESCAPE) == 0)
		{

			
			if (!manager.Update()) {
				break;
			}
			ClearDrawScreen();
			manager.Draw();
			ScreenFlip();
		}
	}

		SoundManager::GetInstance().Finalize();
	DxLib_End();
	return 0;

}

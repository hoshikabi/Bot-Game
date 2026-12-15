#include"DxLib.h"
#include"Player.h"
#include"Enemy.h"
#include"StageMap.h"
#include"Config.h"


int WINAPI WinMain(HINSTANCE, HINSTANCE, LPSTR, int)
{
	ChangeWindowMode(FALSE);

	if (DxLib_Init() == -1)	return -1;

	SetGraphMode(1920, 1080, 32);

	SetDrawScreen(DX_SCREEN_BACK);
	Player* player = new Player;
	Enemy* enemy1 = new Enemy(1100.0f, 540.0f);
	Enemy* enemy2 = new Enemy(800.0f, 400.0f);
	Enemy* enemy3 = new Enemy(1200.0f, 700.0f);
	std::vector<Enemy*> enenmies = {enemy1, enemy2, enemy3};

	StageMap::GetInstance().Init();

	StageMap::GetInstance().LosdStage();


	
	while (ProcessMessage() == 0 && CheckHitKey(KEY_INPUT_ESCAPE) == 0)
	{
		ClearDrawScreen();
		StageMap::GetInstance().Draw();
		player->Update(enenmies);
		for (Enemy* e : enenmies)e->Update(*player);
		for (size_t i = 0; i < enenmies.size(); ++i)
		{
			for (size_t j = 0; j < enenmies.size(); ++j)
			{
				if (i != j)enenmies[i]->CheckHitEnemy(*enenmies[j], *player);
			}
		}
		for (Enemy* e : enenmies)e->Draw();

		

		ScreenFlip();
	}

	DxLib_End();
	return 0;

}
#include"DxLib.h"
#include"Enemy.h"
#include"Map.h"
#include <vector>
#include <cstdlib>
#include <ctime>
#include <memory>

int WINAPI WinMain(HINSTANCE, HINSTANCE, LPSTR, int)
{

	std::srand(static_cast<unsigned int>(std::time(nullptr)));

	ChangeWindowMode(TRUE);

	if (DxLib_Init() == -1)	return -1;

	SetGraphMode(1920, 1080, 32);

	SetDrawScreen(DX_SCREEN_BACK);

	float playerX = 960;
	float playerY = 540;
	//map作成
	Map map("MapData/map.csv");
	//vectorでEnemyを作る
	std::vector<std::unique_ptr<Enemy>> enemyis;

	for (int i = 0; i < 10; i++)
	{
		enemyis.push_back(
			std::make_unique<Enemy>(300 + i * 80, 300)
		);
	}

	while (ProcessMessage() == 0 && CheckHitKey(KEY_INPUT_ESCAPE) == 0)
	{
		//動くかの確認
		ClearDrawScreen();
		map.Draw();
		//キー配置
		if (CheckHitKey(KEY_INPUT_UP))
		{
			playerY -= 5;
		}
		if (CheckHitKey(KEY_INPUT_DOWN))
		{
			playerY += 5;
		}
		if (CheckHitKey(KEY_INPUT_LEFT))
		{
			playerX -= 5;
		}
		if (CheckHitKey(KEY_INPUT_RIGHT))
		{
			playerX += 5;
		}


		//呼び出す
		for (int i = 0; i < enemyis.size(); i++)
		{
			enemyis[i]->Update(playerX, playerY);
		}


		//CPU同士の当たり判定
		for (int i = 0; i < enemyis.size(); i++)
		{
			for (int j = 0; j < enemyis.size(); j++)
			{
				if (i != j)
				{
					enemyis[i]->CheckHitEnemy(*enemyis[j],playerX,playerY);
				}
			}
		}

		//描画
		DrawCircle(playerX, playerY, 32, GetColor(255, 0, 0));
		for (int i = 0; i < enemyis.size(); i++)
		{
			enemyis[i]->Draw();
		}
		

		


		ScreenFlip();
	}

	DxLib_End();
	return 0;

}
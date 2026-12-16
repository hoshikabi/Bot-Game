#include"DxLib.h"
#include"Player.h"
#include"Enemy.h"
#include"StageMap.h"
#include"Config.h"
#include <cstdlib>
#include <ctime>


int WINAPI WinMain(HINSTANCE, HINSTANCE, LPSTR, int)
{
	ChangeWindowMode(FALSE);

	if (DxLib_Init() == -1)	return -1;

	SetGraphMode(1920, 1080, 32);

	SetDrawScreen(DX_SCREEN_BACK);
	Player* player = new Player;

// DxLib_Init() の後に一度だけ実行
	std::srand(static_cast<unsigned int>(std::time(nullptr)));

	

	//マップの読み込み
	//Enemyの出現で壁かどうかを調べるので、Enemyを作るより前に読み込んでおく
	StageMap::GetInstance().Init();

	StageMap::GetInstance().LosdStage();

	std::vector<Enemy*> enenmies;
	//Enemyの数をいじれる
	for (int i = 0; i < 10; i++)
	{
		//出現する場所をランダムに決める
		int x = 100 + std::rand() % 1720;
		int y = 100 + std::rand() % 880;

		//壁の中（またはマップの外）だったら、壁じゃない場所が出るまで選び直す
		//32 はEnemyの半径
		while (Enemy::IsWall(x, y, 32) == true)
		{
			x = 100 + std::rand() % 1720;
			y = 100 + std::rand() % 880;
		}
		enenmies.push_back(new Enemy(x, y));
	}

	while (ProcessMessage() == 0 && CheckHitKey(KEY_INPUT_ESCAPE) == 0)
	{
		ClearDrawScreen();
		StageMap::GetInstance().Draw();
		player->Update(enenmies);

		int freeEnemyCount = 0;
		for (Enemy* e : enenmies)
		{
			if (e->IsFree())
			{
				freeEnemyCount++;
			}
		}

		for (Enemy* e : enenmies)
		{
			e->Update(*player, freeEnemyCount);
		}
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

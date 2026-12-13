#include"DxLib.h"
#include"Enemy.h"
#include"Map.h"
#include <vector>
#include <cstdlib>
#include <ctime>
#include <memory>
#include <cmath>

int WINAPI WinMain(HINSTANCE, HINSTANCE, LPSTR, int)
{

	std::srand(static_cast<unsigned int>(std::time(nullptr)));

	ChangeWindowMode(TRUE);

	if (DxLib_Init() == -1)	return -1;

	SetGraphMode(1920, 1080, 32);

	SetDrawScreen(DX_SCREEN_BACK);

	float playerX = 960;
	float playerY = 540;
	//プレイヤーが最後に向いていた方向（打つ方向に使う）。最初は右向き
	float faceX = 1.0f;
	float faceY = 0.0f;
	//前のフレームでスペースキーが押されていたか（押しっぱなしで連続で打たないため）
	bool wasShootKeyDown = false;
	//map作成
	Map map("MapData/map.csv");
	//vectorでEnemyを作る
	std::vector<std::unique_ptr<Enemy>> enemyis;

	for (int i = 0; i < 10; i++)
	{
		float x;
		float y;
		bool canPlace;

		do
		{
			// 画面端から64ピクセル内側の範囲で候補位置を決める
			x = 64.0f + static_cast<float>(std::rand() % (1920 - 128));
			y = 64.0f + static_cast<float>(std::rand() % (1080 - 128));
			canPlace = true;

			// Playerから十分離れているか確認する
			float playerDx = x - playerX;
			float playerDy = y - playerY;
			if (playerDx * playerDx + playerDy * playerDy < 160.0f * 160.0f)
			{
				canPlace = false;
			}

			// すでに置いたEnemyから十分離れているか確認する
			for (const auto& enemy : enemyis)
			{
				float dx = x - enemy->x;
				float dy = y - enemy->y;
				if (dx * dx + dy * dy < 80.0f * 80.0f)
				{
					canPlace = false;
					break;
				}
			}
		} while (!canPlace);

		enemyis.push_back(std::make_unique<Enemy>(x, y));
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

		//---- 打つ（仮：プレイヤーチームの処理ができたら置きかえる） ----
		//矢印キーから、今向いている方向を作る
		float inputX = 0.0f;
		float inputY = 0.0f;
		if (CheckHitKey(KEY_INPUT_LEFT))  { inputX -= 1.0f; }
		if (CheckHitKey(KEY_INPUT_RIGHT)) { inputX += 1.0f; }
		if (CheckHitKey(KEY_INPUT_UP))    { inputY -= 1.0f; }
		if (CheckHitKey(KEY_INPUT_DOWN))  { inputY += 1.0f; }
		//どれかの矢印キーが押されていたら、向きを更新する
		if (inputX != 0.0f || inputY != 0.0f)
		{
			//斜めでも長さが1になるようにそろえる
			float length = std::sqrt(inputX * inputX + inputY * inputY);
			faceX = inputX / length;
			faceY = inputY / length;
		}

		//スペースキーを「押した瞬間」だけ打つ
		bool isShootKeyDown = CheckHitKey(KEY_INPUT_SPACE) != 0;
		if (isShootKeyDown == true && wasShootKeyDown == false)
		{
			//捕まっているEnemyを1体さがして、向いている方向に打つ
			for (int i = 0; i < enemyis.size(); i++)
			{
				if (enemyis[i]->IsAttached() == true)
				{
					enemyis[i]->Shoot(faceX, faceY);
					//1回に打つのは1体だけ
					break;
				}
			}
		}
		wasShootKeyDown = isShootKeyDown;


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
		DrawCircle(static_cast<int>(playerX), static_cast<int>(playerY), 32, GetColor(255, 0, 0));
		for (int i = 0; i < enemyis.size(); i++)
		{
			enemyis[i]->Draw();
		}
		

		


		ScreenFlip();
	}

	DxLib_End();
	return 0;

}
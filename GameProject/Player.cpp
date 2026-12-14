#include"DxLib.h"
#include"Player.h"
#include"Enemy.h"
#include<cmath>
#include<vector>

namespace
{
	constexpr int SPAWN_X = 960;
	constexpr int SPAWN_Y = 540;
	constexpr float  MOVE_SPEED = 3.0f;
	constexpr float DIAGONAL_FACTOR = 0.707f;

	//引っ張った時間
	constexpr int DRAG_DURATION_MIN = 1000;
	constexpr int DRAG_DURATION_MED = 2000;
	constexpr int DRAG_DURATION_MAX = 3000;

	//時間ごとの放つ強さ
	constexpr float SHOT_POWER_MIN = 5.0f;
	constexpr float SHOT_POWER_MED = 10.0f;
	constexpr float SHOT_POWER_MAX = 15.0f;

	constexpr float MAX_SPEED = 15.0f;

	constexpr int ENEMY_COUNT = 3;
}

Player::Player() :posX(SPAWN_X), posY(SPAWN_Y) 
{
	Img = LoadGraph("Img/Player.png");

	//// 敵（仮）の配置位置
	//enemy[0] = { 1100, 540, 20 };
	//enemy[1] = { 800, 400, 20 };
	//enemy[2] = { 1200, 700, 20 };
}

Player::~Player()
{
	DeleteGraph(Img);
}

void Player::Draw()
{
	DrawExtendGraph(static_cast<int>(posX), static_cast<int>(posY), static_cast<int>(posX + size), static_cast<int>(posY + size), Img, TRUE);
	//DrawFormatString(0, 0, GetColor(255, 255, 255),"x:%d y:%d", posX, posY);
	// 敵の描画
	/*for (int i = 0; i < ENEMY_COUNT; i++)
	{
		enemy[i].EnemyColor = GetColor(0, 255, 0);

		if (enemy[i].isAttached)
		{
			enemy[i].EnemyColor = GetColor(255, 0, 0);
		}
		if (!playerhand.empty())
		{
			int selectEnemy = playerhand[choice];
			enemy[selectEnemy].EnemyColor = GetColor(255, 255, 255);
		}

		DrawCircle(enemy[i].ex,enemy[i].ey,enemy[i].er,enemy[i].EnemyColor,TRUE);*/
	/*}

	for (int i = 0; i < ENEMY_COUNT; i++)
	{
		if (enemy[i].isAttached)
		{
			DrawString(20, 20,"ATTACHED",GetColor(255, 255, 255));
			break;
		}
	}*/

	if (!playerhand.empty())
	{
		Enemy* selectEnemy = playerhand[choice];
		DrawCircle(static_cast<int>(selectEnemy->x), static_cast<int>(selectEnemy->y),
			static_cast<int>(selectEnemy->radius), GetColor(255, 255, 255), FALSE);
	}

#ifdef _DEBUG
	DrawRect(0x0000ff, false);
#endif // 

}

void Player::Update(std::vector<Enemy*>& enemies)
{
	currentMouse = GetMouseInput();
	/*MoveShotEnemy();*/
	HitEnemy(enemies);
	/*PushEnemy();*/
	ChoiceEnemy();
	ShotEnemy();
	Move();
	Draw();
	prevMouse = currentMouse;
}

void Player::Move()
{
	float curentMoveSpeed = static_cast<float>(MOVE_SPEED);
	//チャージ時の移動速度を低下
	if(isCharge)
	{
		curentMoveSpeed *= 0.8f;
	}

	if (CheckHitKey(KEY_INPUT_W))
	{
		posY -= curentMoveSpeed;
	}
	if (CheckHitKey(KEY_INPUT_S))
	{
		posY += curentMoveSpeed;
	}
	if (CheckHitKey(KEY_INPUT_A))
	{
		posX -= curentMoveSpeed;
	}
	if (CheckHitKey(KEY_INPUT_D))
	{
		posX += curentMoveSpeed;
	}

	float moveX = posX;
	float moveY = posY;
	if (posX - moveX != 0.0f && posY - moveY != 0.0f)
	{
		posX = moveX + (posX - moveX) * DIAGONAL_FACTOR;
		posY = moveY + (posY - moveY) * DIAGONAL_FACTOR;
	}
	


	if (posX < 32) posX = 32;
	if (posX > 1888) posX = 1888;

	if (posY < 32) posY = 32;
	if (posY > 1048) posY = 1048;
}



//bool Player::CheckHitCircle(const Player& player, const Enemy& enemy)
//{
//	double dx = enemy.ex - (player.posX + player.size/2);
//	double dy = enemy.ey - (player.posY + player.size/2);
//	double distance = (dx * dx) + (dy * dy);
//	double r_distance = (player.r + enemy.er);
//	if(distance <= r_distance * r_distance)
//	{
//		return true;
//	}
//	return false;
//}

void Player::HitEnemy(std::vector<Enemy*>& enemies)
{
	float playerX = GetX();
	float playerY = GetY();

	//マウスの座標とプレイヤーの中心からの方向ベクトル
	int mouseX, mouseY;
	GetMousePoint(&mouseX, &mouseY);
	float mouseDx = static_cast<float>(mouseX) - playerX;
	float mouseDy = static_cast<float>(mouseY) - playerY;
	float mouseDist = sqrtf(mouseDx * mouseDx + mouseDy * mouseDy);
	
	float aimDirX = 1.0f;
	float aimDirY = 0.0f;
	if (mouseDist > 0.001f)
	{
		aimDirX = mouseDx / mouseDist;
		aimDirY = mouseDy / mouseDist;
	}

	////選択中の敵のインデックスを取得
	//int selectEnemy = -1;
	//if (!playerhand.empty())
	//{
	//	selectEnemy = playerhand[choice];
	//}
	//handCount = 0;
	//for (int i = 0; i < 3; i++)
	//{
	//	if (!enemy[i].isAttached && !enemy[i].isShot)
	//	{
	//		if (CheckHitCircle(*this, enemy[i]))
	//		{
	//			enemy[i].isAttached = true;
	//			playerhand.push_back(i);
	//			selectEnemy = playerhand[choice];

	//			float dx = enemy[i].ex - playerX;
	//			float dy = enemy[i].ey - playerY;

	//			float distance = sqrtf(dx * dx + dy * dy);

	//			if (distance == 0)
	//			{
	//				dx = 1;
	//				dy = 0;
	//				distance = 1;
	//			}

	//			float attachDistance = r + enemy[i].er;

	//			enemy[i].offsetX =
	//				dx / distance * attachDistance;

	//			enemy[i].offsetY =
	//				dy / distance * attachDistance;
	//		}
	//	}

	//	if (enemy[i].isAttached)
	//	{
	//		//選択中の敵だけ、打つ方向をマウスの方向に合わせて位置を変える
	//		if (i == selectEnemy)
	//		{
	//			float attachDistance = r + enemy[i].er;
	//			enemy[i].offsetX = -aimDirX * attachDistance;
	//			enemy[i].offsetY = -aimDirY * attachDistance;
	//		}
	//		enemy[i].ex =
	//			static_cast<int>(playerX + enemy[i].offsetX);

	//		enemy[i].ey =
	//			static_cast<int>(playerY + enemy[i].offsetY);
	//		/*ChoiceEnemy();*/
	//	}
	//}

	for (Enemy* e : enemies)
	{
		if (e->IsAttached())
		{
			if (std::find(playerhand.begin(), playerhand.end(), e) == playerhand.end())
			{
				playerhand.push_back(e);
			}
		}
	}
	if (!playerhand.empty())
	{
		if (choice >= static_cast<int>(playerhand.size())) choice = 0;

		Enemy* selectEnemy = playerhand[choice];
		float attachDistance = r + selectEnemy->GetRadius();
		selectEnemy->SetOffset(-aimDirX * attachDistance, -aimDirY * attachDistance);
	}
}


//void Player::PushEnemy()
//{
//	for (int i = 0; i < 3; i++)
//	{
//		for (int j = i + 1; j < 3; j++)
//		{
//			// 中心座標の差
//			float dx = static_cast<float>(enemy[j].ex - enemy[i].ex);
//			float dy = static_cast<float>(enemy[j].ey - enemy[i].ey);
//			//二点間の距離
//			float distance = sqrtf(dx * dx + dy * dy);
//
//			//最小距離 
//			float minDistance =
//				static_cast<float>(enemy[i].er + enemy[j].er);
//
//			//重なっている場合
//			if (distance < minDistance)
//			{
//				//同じ座標にいる場合
//				if (distance == 0)
//				{
//					dx = 1.0f;
//					dy = 0.0f;
//					distance = 1.0f;
//				}
//
//				//重なっている距離
//				float overlap = minDistance - distance;
//
//				//押し戻し
//				float pushX = dx / distance * overlap / 2.0f;
//				float pushY = dy / distance * overlap / 2.0f;
//
//				enemy[i].ex -= static_cast<int>(ceilf(pushX));
//				enemy[i].ey -= static_cast<int>(ceilf(pushY));
//
//				enemy[j].ex += static_cast<int>(ceilf(pushX));
//				enemy[j].ey += static_cast<int>(ceilf(pushY));
//			}
//		}
//	}
//}
void Player::DrawRect(unsigned int color,bool isFill)
{
	DrawCircle(static_cast<int>(posX + size/2), static_cast<int>(posY + size/2), static_cast<int>(r), color, isFill);
}

void Player::ChoiceEnemy()
{
	handCount = static_cast<int>(playerhand.size());
	// マウスの状態を取得
	/*currentMouse = GetMouseInput();*/
	if ((currentMouse & MOUSE_INPUT_RIGHT) != 0 && (prevMouse & MOUSE_INPUT_RIGHT) == 0 && handCount > 0)
	{
		// 敵を選択するロジック
		choice = (choice + 1) % handCount;
		
	}
	DrawFormatString(20, 40, GetColor(255,0,0),"choice: %d", choice+1);
	/*prevMouse = currentMouse;*/

}

void Player::ShotEnemy()
{
	if (playerhand.empty())return;//空だった場合

	int mouseX, mouseY;
	GetMousePoint(&mouseX, &mouseY);

	/*float PlayerX = posX + size / 2.0f;
	float PlayerY = posY + size / 2.0f;*/
	float dx = static_cast<float>(mouseX) - GetX();
	float dy = static_cast<float>(mouseY) - GetY();
	float distance = sqrtf(dx * dx + dy * dy);

	float dirX = 1.0f;
	float dirY = 0.0f;
	if (distance > 0.0f)
	{
		dirX = dx / distance;
		dirY = dy / distance;
	}
	/*currentMouse = GetMouseInput();*/
	if ((currentMouse & MOUSE_INPUT_LEFT) && !(prevMouse & MOUSE_INPUT_LEFT))
	{
		isCharge = true;
		// ドラッグ開始時間を記録
		ChargeStartTime = GetNowCount();
		ChargeTime = 0;
	}
	//ドラッグ中
	if (isCharge)
	{
		ChargeTime = GetNowCount() - ChargeStartTime;

		float ratio = static_cast<float>(ChargeTime) / static_cast<float>(DRAG_DURATION_MAX);
		if (ratio > 1.0f)ratio = 1.0f;
		//時間に応じて予測線の長さを変える
		float minLength = 50.0f;//最小
		float maxLenght = 150.0f;//最大
		float prevLength = minLength + (maxLenght - minLength) * ratio;//時間に応じて滑らかに変化させる
		
		//割合に応じて色を変化
		int r = 0, g = 255, b = 0;
		if (ratio < 0.5)
		{
			r = static_cast<int>(255 * (ratio * 20.0f));
			g = 255;
		}
		else
		{
			//黄色→赤色
			r = 255;
			g = static_cast<int>(255 * (1.0f - (ratio - 0.5f) * 2.0f));
		}
		unsigned int arrowColor = GetColor(r, g, b);

		Enemy* selectEnemy = playerhand[choice];
		float startX = static_cast<float>(selectEnemy->x);
		float startY = static_cast<float>(selectEnemy->y);

		//飛ぶ方向ベクトル
		float shootDirX = -dirX;
		float shootDirY = -dirY;

		float endX = startX + shootDirX * prevLength;
		float endY = startY + shootDirY * prevLength;

		//矢印の軸
		DrawLineAA(startX, startY, endX, endY, arrowColor, 3.0f);

		//矢印の先端の頂点を計算して描画
		float headSize = 14.0f;
		float perpX = -shootDirY;
		float perpY = shootDirX;

		float tipX = endX + shootDirX * (headSize * 0.5f);
		float tipY = endY + shootDirY * (headSize * 0.5f);

		float leftX = endX - shootDirX * headSize + perpX * (headSize * 0.6f);
		float leftY = endY - shootDirY * headSize + perpY * (headSize * 0.6f);

		float rightX = endX - shootDirX * headSize - perpX * (headSize * 0.6f);
		float rightY = endY - shootDirY * headSize - perpY * (headSize * 0.6f);

		DrawTriangleAA(tipX, tipY, leftX, leftY, rightX, rightY, arrowColor, TRUE);





		/*int targetX = enemy[selectEnemy].ex + static_cast<int>(-dirX * prevLength);
		int targetY = enemy[selectEnemy].ey + static_cast<int>(-dirY * prevLength);
		DrawLine(enemy[selectEnemy].ex, enemy[selectEnemy].ey, targetX, targetY, GetColor(0, 255, 0));*/
	}




	if (!(currentMouse & MOUSE_INPUT_LEFT) && (prevMouse & MOUSE_INPUT_LEFT))	//左クリックを離した時
	{
		if (isCharge)//ドラッグ中
		{
			isCharge = false;
			ChargeTime = GetNowCount() - ChargeStartTime;


			//ドラッグ時間に応じて発射速度を変更
			float power = -SHOT_POWER_MIN;
			if (ChargeTime >= DRAG_DURATION_MAX)
			{
				power = SHOT_POWER_MAX;
			}
			else if (ChargeTime >= DRAG_DURATION_MED)
			{
				power = SHOT_POWER_MED;
			}


			Enemy*selectEnemy = playerhand[choice];
			selectEnemy->Shoot(-dirX, -dirY, power);

			playerhand.erase(playerhand.begin() + choice);
			if (playerhand.empty() || choice >= static_cast<int>(playerhand.size()))
			{
				choice = 0;
			}
		}

	}
}

	


//void Player::MoveShotEnemy()
//{
//	for (int i = 0; i < ENEMY_COUNT; i++)
//	{
//		if (enemy[i].isShot)
//		{
//			enemy[i].ex += static_cast<int>(enemy[i].vx);
//			enemy[i].ey += static_cast<int>(enemy[i].vy);
//			enemy[i].vx *= 0.98f; // 減速
//			enemy[i].vy *= 0.98f; // 減速
//
//			float currentSpeed = sqrtf(enemy[i].vx * enemy[i].vx + enemy[i].vy * enemy[i].vy);
//			if(currentSpeed < 0.5f){
//				enemy[i].vx = 0.0f;
//				enemy[i].vy = 0.0f;
//				enemy[i].isShot = false;
//			
//			}
//		}
//	}
//}

float Player::GetX()const
{
	return posX + size / 2.0f;;
}

float Player::GetY()const
{
	return posY + size / 2.0f;
}

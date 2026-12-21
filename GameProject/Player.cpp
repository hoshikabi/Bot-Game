#include"DxLib.h"
#include"Player.h"
#include"Enemy.h"
#include"Config.h"
#include<cmath>
#include<vector>
#include<algorithm>
#include"StageMap.h"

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
}

Player::~Player()
{
	DeleteGraph(Img);
}

void Player::Draw()
{
	//DrawExtendGraph(static_cast<int>(posX), static_cast<int>(posY), static_cast<int>(posX + size), static_cast<int>(posY + size), Img, TRUE);
	
	float magnification = static_cast<float>(StageMap::GetInstance().Calculation());
	DrawRotaGraph(GetX(), GetY(), 0.167f, 0.0, Img, TRUE);

	if (!playerhand.empty())
	{
		Enemy* selectEnemy = playerhand[choice];
		DrawCircle(static_cast<int>(selectEnemy->x), static_cast<int>(selectEnemy->y),
			static_cast<int>(selectEnemy->radius), GetColor(255, 255, 255), FALSE);
	}

	//手持ちの数を右下に表示する
	SetFontSize(48);
	DrawFormatString(1700, 1000, GetColor(255, 255, 255), "×%d", static_cast<int>(playerhand.size()));
	SetFontSize(16);

#ifdef _DEBUG
	DrawRect(0x0000ff, false);
#endif // 

}

void Player::Update(std::vector<Enemy*>& enemies)
{
	currentMouse = GetMouseInput();
	HitEnemy(enemies);
	ChoiceEnemy();
	ShotEnemy();
	Move();
	Draw();
	prevMouse = currentMouse;
}

void Player::Move()
{
	float currentMoveSpeed = MOVE_SPEED;

	if (isCharge)
	{
		currentMoveSpeed *= 0.8f;
	}

	float moveX = 0.0f;
	float moveY = 0.0f;

	if (CheckHitKey(KEY_INPUT_W)) moveY -= currentMoveSpeed;
	if (CheckHitKey(KEY_INPUT_S)) moveY += currentMoveSpeed;
	if (CheckHitKey(KEY_INPUT_A)) moveX -= currentMoveSpeed;
	if (CheckHitKey(KEY_INPUT_D)) moveX += currentMoveSpeed;

	// 斜め移動の速度調整
	if (moveX != 0.0f && moveY != 0.0f)
	{
		moveX *= DIAGONAL_FACTOR;
		moveY *= DIAGONAL_FACTOR;
	}

	// StageMapからマップ情報を取得
	StageMap& stageMap = StageMap::GetInstance();

	const auto& map = stageMap.GetMAP();
	int tileSize = stageMap.GetTileSize();

	// マップの横幅と左端の位置
	int mapWidth = static_cast<int>(map[0].size());
	int mapOffsetX = (Config::Width - mapWidth * tileSize) / 2;

	// 移動先が壁かどうかを調べる
	auto CanMove = [&](float x, float y)
		{
			// プレイヤーの四隅
			int left = static_cast<int>(x);
			int right = static_cast<int>(x + size - 1);
			int top = static_cast<int>(y);
			int bottom = static_cast<int>(y + size - 1);

			int gridX[2] =
			{
				(left - mapOffsetX) / tileSize,
				(right - mapOffsetX) / tileSize
			};

			int gridY[2] =
			{
				top / tileSize,
				bottom / tileSize
			};

			for (int gy : gridY)
			{
				for (int gx : gridX)
				{
					// マップの外なら移動できない
					if (gy < 0 || gy >= map.size() ||
						gx < 0 || gx >= map[gy].size())
					{
						return false;
					}

					// 2は壁なので移動できない
					if (map[gy][gx] == 2)
					{
						return false;
					}
				}
			}

			return true;
		};

	// X方向の当たり判定
	if (CanMove(posX + moveX, posY))
	{
		posX += moveX;
	}

	// Y方向の当たり判定
	if (CanMove(posX, posY + moveY))
	{
		posY += moveY;
	}
}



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
		for (Enemy* e : playerhand)
		{
			e->SetOffset(-aimDirX * attachDistance, -aimDirY * attachDistance);
		}
		
	}
}



void Player::DrawRect(unsigned int color,bool isFill)
{
	DrawCircle(static_cast<int>(posX + size/2), static_cast<int>(posY + size/2), static_cast<int>(r), color, isFill);
}

void Player::ChoiceEnemy()
{
	handCount = static_cast<int>(playerhand.size());
	// マウスの状態を取得
	if ((currentMouse & MOUSE_INPUT_RIGHT) != 0 && (prevMouse & MOUSE_INPUT_RIGHT) == 0 && handCount > 0)
	{
		// 敵を選択するロジック
		choice = (choice + 1) % handCount;
		
	}
	DrawFormatString(20, 40, GetColor(255,0,0),"choice: %d", choice+1);

}

void Player::ShotEnemy()
{
	if (playerhand.empty())return;//空だった場合

	int mouseX, mouseY;
	GetMousePoint(&mouseX, &mouseY);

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


	}




	if (!(currentMouse & MOUSE_INPUT_LEFT) && (prevMouse & MOUSE_INPUT_LEFT))	//左クリックを離した時
	{
		if (isCharge)//ドラッグ中
		{
			isCharge = false;
			ChargeTime = GetNowCount() - ChargeStartTime;


			//ドラッグ時間に応じて発射速度を変更
			float power = SHOT_POWER_MIN;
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


float Player::GetX()const
{
	return posX + size / 2.0f;;
}

float Player::GetY()const
{
	return posY + size / 2.0f;
}

int Player::GetHandCount()const
{
	return static_cast<int>(playerhand.size());
}
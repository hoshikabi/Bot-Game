#include "Enemy.h"
#include"Dxlib.h"
//#include"Player.h"
#include <cmath>
#include <cstdlib>

using namespace std;
//Enemyの初期化
Enemy::Enemy(float startX, float startY)
    : x(startX), y(startY),speed(2.0f), Runaway(200.0f),moveX(0.0f), moveY(0.0f),
    imageHandle(LoadGraph("image/Enemy.png"))
{
}
//敵の描画
void Enemy::Draw() const
{
    //逃げる範囲を可視化する（くっついている間は逃げないので描かない）
    if (isAttached == false)
    {
        //x, y は CPU の中心なので、そのまま円の中心にする
        //半径は、逃げる判定に使っている Runaway と同じにする
        //最後の FALSE で、中を塗りつぶさない輪っかになる
        DrawCircle(static_cast<int>(x), static_cast<int>(y), static_cast<int>(Runaway), GetColor(255, 0, 0), FALSE);
    }

    DrawRotaGraph(static_cast<int>(x), static_cast<int>(y), 0.167 ,0,imageHandle, TRUE);
}

bool Enemy::IsAttached() const
{
    return isAttached;
}

void Enemy::CheckHitEnemy(const Enemy &other, float playerX, float playerY)
{
    if (isAttached == true || other.IsAttached() == false)
    {
        //くっつかなくていいので終わる
        return;
    }

    // 移動後のCPUとCPU同氏の座標の差
    const float diffX = x - other.x;
    const float diffY = y - other.y;
    const float distanceSquared = diffX * diffX + diffY * diffY;//三平方の定理からそれぞれの中心からの距離を出す

    const float touchDistance = radius + other.radius;
    //中心からの距離が半径の合計以下だったら
    if (distanceSquared <= touchDistance * touchDistance)
    {
        // ここまで来たら、2つの円が触れているか、重なっている
        if (distanceSquared == 0)
        {
            x = other.x + touchDistance;
            y = other.y;
        }
        else
        {
            //Xの過ぎた分の押し戻し
            x += diffX / sqrt(distanceSquared) * (touchDistance - sqrt(distanceSquared));
            //Yの過ぎた文の押し戻し
            y += diffY / sqrt(distanceSquared) * (touchDistance - sqrt(distanceSquared));
        }
        //押し戻した後、鬼の中心から見たCPUの位置を保存する
        offsetX = x - playerX;
        offsetY = y - playerY;
		//状態をPlayerCatchに変更し、くっついたことを示す
        state = EnemyState::PlayerCatch;
        isAttached = true;
    }
}

//フレーム更新
void Enemy::Update(float playerX, float playerY)
{
	//スイッチ文で状態ごとに処理を分ける
    switch (state)
    {
    case EnemyState::Walk:
        break;
    case EnemyState::Escape:
        break;
    case EnemyState::PlayerCatch:
        break;
    case EnemyState::Fly:
        break;
    case EnemyState::EnemyCatch:
        break;
    default:
        break;
    }



    //くっついているなら
    if (isAttached == true)
    {
        x = playerX + offsetX;
        y = playerY + offsetY;
        //updateを終わらせる
        return;
    }
   
    //Playerとの距離
    float dx = x - playerX;
    float dy = y - playerY;

    //PlayerとEnemyの距離を二乗する
    float distances = dx * dx + dy * dy;

    //Playerが逃げる範囲（Runaway）に入っていたら
    if (distances < Runaway * Runaway && distances > 0.001f) 
    {
        //Playerから離れる方向へ移動
        float distance = sqrt(distances);
        moveX = dx / distance;
        moveY = dy / distance;
		//状態を逃げるに変更する
		state = EnemyState::Escape;
    }
    else 
    {
        // 方向を保つ時間が切れたら、新しい方向を選ぶ
        if (randomMoveTimer <= 0)
        {
            const float pi = 3.14159265f;
            float angle = static_cast<float>(std::rand() % 6284) / 1000.0f;

            moveX = std::cos(angle);
            moveY = std::sin(angle);

            // 30～120フレーム（約0.5～2秒）同じ方向へ進む
            randomMoveTimer = 30 + std::rand() % 91;
        }

        randomMoveTimer--;
		//状態を歩くに変更する
        state = EnemyState::Walk;
    }

    //移動前のX座標とY座標を取得する
    prevX = x;
    prevY = y;
    //speedを掛けて逃げる
    x += moveX * speed;
    y += moveY * speed;

   // 仮のプレイヤーの中心と半径
   const float playerRadius = 32.0f;

   // 移動後のCPUとプレイヤーの中心座標の差
   const float diffX = x - playerX;
   const float diffY = y - playerY;
   const float distanceSquared = diffX * diffX + diffY * diffY;//三平方の定理からそれぞれの中心からの距離を出す

   const float touchDistance = radius + playerRadius;
   //中心からの距離が半径の合計以下だったら
   if (distanceSquared <= touchDistance * touchDistance)
   {
       // ここまで来たら、2つの円が触れているか、重なっている
       if (distanceSquared == 0)
       {
           x = playerX + touchDistance;
           y = playerY;
       }
       else
       {
           //Xの過ぎた分の押し戻し
           x += diffX / sqrt(distanceSquared) * (touchDistance - sqrt(distanceSquared));
           //Yの過ぎた文の押し戻し
           y += diffY / sqrt(distanceSquared) * (touchDistance - sqrt(distanceSquared));
       }
       //押し戻した後、鬼の中心から見たCPUの位置を保存する
       offsetX = x - playerX;
       offsetY = y - playerY;
	   //状態をPlayerCatchに変更し、くっついたことを示す
       state = EnemyState::PlayerCatch;
       isAttached = true;
   }



}
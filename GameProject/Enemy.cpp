#include "Enemy.h"
#include"Dxlib.h"
#include"StageMap.h"
#include"Config.h"
#include <cmath>
#include <cstdlib>

using namespace std;
//Enemyの初期化(Enemyの速度とか変えれます）
Enemy::Enemy(float startX, float startY)
    : x(startX), y(startY),speed(1.0f), Runaway(200.0f),moveX(0.0f), moveY(0.0f), flySpeed(10.0f),
    imageHandle(LoadGraph("Img/Enemy.png"))
{
}
//敵の描画
void Enemy::Draw() const
{
    //逃げる範囲を可視化する（くっついている間は逃げないので描かない）
    if (state != EnemyState::PlayerCatch)
    {
        //x, y は CPU の中心なので、そのまま円の中心にする
        //半径は、逃げる判定に使っている Runaway と同じにする
        //最後の FALSE で、中を塗りつぶさない輪っかになる
        DrawCircle(static_cast<int>(x), static_cast<int>(y), static_cast<int>(Runaway), GetColor(255, 0, 0), FALSE);
    }

    DrawRotaGraph(static_cast<int>(x), static_cast<int>(y), 0.167 ,0,imageHandle, TRUE);
}

//プレイヤーに打たれたとき
void Enemy::Shoot(float dirX, float dirY)
{
    //捕まっているEnemyだけ打てる
    if (state != EnemyState::PlayerCatch)
    {
        return;
    }

    //飛ぶ方向を覚えておく（Fly の間はこの方向に進む）
    moveX = dirX;
    moveY = dirY;
	//飛ぶ速度を初期化する
    flySpeed = 10.0f;
    //状態を飛んでいるに変更する
    state = EnemyState::Fly;
}

bool Enemy::IsFree() const
{
	return state == EnemyState::Walk || state == EnemyState::Escape;
}

bool Enemy::IsInEscapeRange(const Player& player) const
{
    //Playerとの距離
    float dx = x - player.GetX();
    float dy = y - player.GetY();

    //PlayerとEnemyの距離を二乗する
    float distances = dx * dx + dy * dy;

    //Playerが逃げる範囲（Runaway）に入っていたら
    return distances <= Runaway * Runaway;
}

bool Enemy::IsShot() const
{
    return state == EnemyState::Fly;
}

void Enemy::CheckHitEnemy(Enemy& other, const Player& player)
{
    // PlayerにくっついているまたはとんでいるときEnemyは、その場から動かさない
    if (IsAttached() || IsShot())
    {
        return;
    }


    // 2体のEnemyの中心間の距離を調べる
    const float diffX = x - other.x;
    const float diffY = y - other.y;
    const float distanceSquared = diffX * diffX + diffY * diffY;

    // Enemy同士が触れる距離。各Enemyの半径を足す
    const float touchDistance = radius + other.radius;

    // 重なっていなければ、何もしない
    if (distanceSquared > touchDistance * touchDistance)
    {
        return;
    }

    const float distance = sqrt(distanceSquared);

    if (state != EnemyState::Stun)
    {
        if (distance == 0.0f)
        {
            // 中心が完全に同じ位置の場合は、横に押し出す
            x = other.x + touchDistance;
        }
        else
        {
            // 重なった分だけ、このEnemyを相手から遠ざける
            const float overlap = touchDistance - distance;
            x += diffX / distance * overlap;
            y += diffY / distance * overlap;
        }
    }

    
    //押し戻しで壁に入ったら戻す
    //歩く・逃げるEnemyだけ（EnemyCatch は enemyMove() を通らず prevX, prevY が古いので、呼ぶと昔の場所にワープしてしまう）
    if (Enemy::IsFree() == true)
    {
        Enemy::WallHitdirection();

    }
    // 相手がPlayerにくっついている場合は、接触したEnemyも捕まる
    if (other.IsAttached())
    {
        offsetX = x - player.GetX();
        offsetY = y - player.GetY();
        if (state == EnemyState::EnemyCatch && leader != nullptr && leader->EnemyCount > 0)
        {
			leader->EnemyCount--;
        }
        state = EnemyState::PlayerCatch;
        EnemyCount = 0;
    }
	// どちらかが飛んでいる場合は、もう一方を捕まえる
	/*if (IsShot() && other.IsFree()) // 自分が飛んでいて、相手が自由な状態なら
	{
		leader = &other; 
		offsetX = x - other.x;
		offsetY = y - other.y;
        other.EnemyCount++;
		state = EnemyState::EnemyCatch;

	}
	if (IsFree() && other.IsShot())// 相手が飛んでいて、自分が自由な状態なら
    {
		other.leader = this;
		other.offsetX = other.x - x;
		other.offsetY = other.y - y;
		this->EnemyCount++;
		other.state = EnemyState::EnemyCatch;
	}
	if (state == EnemyState::EnemyCatch && other.state == EnemyState:: Fly && leader != nullptr && leader != &other)
	{
		other.leader = leader;
		other.offsetX = other.x - leader->x;
		other.offsetY = other.y - leader->y;
		leader->EnemyCount++;
		other.state = EnemyState::EnemyCatch;
	}*/

    //スタン
    if (IsFree() && other.IsShot())
    {
        state = EnemyState::Stun;
        other.state = EnemyState::Stun;
        StunFrame = 180;
        other.StunFrame = 180;
    }
}

void Enemy::CheckHitPlayer(const Player& player)
{
    // 仮のプレイヤーの中心と半径
    const float playerRadius = 32.0f;

    // 移動後のCPUとプレイヤーの中心座標の差
    const float diffX = x - player.GetX();
    const float diffY = y - player.GetY();
    const float distanceSquared = diffX * diffX + diffY * diffY;//三平方の定理からそれぞれの中心からの距離を出す

    const float touchDistance = radius + playerRadius;
    //中心からの距離が半径の合計以下だったら
    if (distanceSquared <= touchDistance * touchDistance)
    {
        // ここまで来たら、2つの円が触れているか、重なっている
        if (distanceSquared == 0)
        {
            x = player.GetX() + touchDistance;
            y = player.GetY();
        }
        else
        {
            //Xの過ぎた分の押し戻し
            x += diffX / sqrt(distanceSquared) * (touchDistance - sqrt(distanceSquared));
            //Yの過ぎた文の押し戻し
            y += diffY / sqrt(distanceSquared) * (touchDistance - sqrt(distanceSquared));
        }
        //押し戻した後、鬼の中心から見たCPUの位置を保存する
        offsetX = x - player.GetX();
        offsetY = y - player.GetY();
        //状態をPlayerCatchに変更し、くっついたことを示す
        state = EnemyState::PlayerCatch;
        EnemyCount = 0;
    }
}

void Enemy::EnemyEscape(const Player& player, int freeEnemyCount)
{
    //Playerとの距離
    float dx = x - player.GetX();
    float dy = y - player.GetY();

    //PlayerとEnemyの距離を二乗する
    float distances = dx * dx + dy * dy;

    //Playerが逃げる範囲（Runaway）に入っていたら
    //Playerから離れる方向へ移動
    if (distances < Runaway * Runaway && distances > 0.001f)
    {
       
        float baseangle = std::atan2(dy, dx);

        float turnSign = (reinterpret_cast<uintptr_t>(this) & 2 == 0) ? 1.0 : -1.0f;

        const float angleOffset[] = {
            0.0f,
            0.52f,-0.52f,//+-30度
            1.05f,-1.05f,//+-60度
            1.57f,-1.57f,//±90度
            2.09f,-2.09f//±120度
        };

        float CheckDist = radius + 12.0f;
        bool foundSafeDir = false;

        for (float offset : angleOffset)
        {
            float signs[2] = { turnSign,-turnSign };
            int loopCount = (offset == 0.0f) ? 1 : 2;
            
            for (int i = 0; i < loopCount; ++i)
            {
                float testAngle = baseangle + offset;
                float testDirX = std::cos(testAngle);
                float testDirY = std::sin(testAngle);

                int nextX = static_cast<int>(x + testDirX * CheckDist);
                int nextY = static_cast<int>(y + testDirY * CheckDist);
                if (!Enemy::IsWall(nextX, nextY, static_cast<int>(radius)))
                {
                    moveX = testDirX;
                    moveY = testDirY;
                    foundSafeDir = true;
                    break;
                }
               
            }
            if (foundSafeDir)break;
        }
        if (!foundSafeDir)
        {
            float distance = std::sqrt(distances);
            moveX = dx / distance;
            moveY = dy / distance;
        }

    }
    Enemy::enemyMove(freeEnemyCount);
    
}

void Enemy::EnemyWalk(const Player& player, int freeEnemyCount)
{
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
	Enemy::enemyMove(freeEnemyCount);
}

void Enemy::CatchPlayer(const Player& player)
{
 
    x = player.GetX() + offsetX;
    y = player.GetY() + offsetY;

    float rate = 1.0f;
    while (Enemy::IsWall(
        static_cast<int>(x),
        static_cast<int>(y),
        static_cast<int>(radius)) && rate > 0.0f)
    {
        rate -= 0.1f;
        x = player.GetX() + offsetX * rate;
        y = player.GetY() + offsetY * rate;
    }
    
}

void Enemy::enemyMove(int freeEnemyCount)
{
    prevX = x;
    prevY = y;
    //反射処理
    if (state == EnemyState::Fly)
    {
        // XとYを別々に判定し、壁に当たった方向だけ反転させる
        const float moveAmountX = moveX * flySpeed;
        const float moveAmountY = moveY * flySpeed;

        x += moveAmountX;
        if (Enemy::IsWall(
            static_cast<int>(x),
            static_cast<int>(y),
            static_cast<int>(radius)))
        {
            x -= moveAmountX;
            moveX = -moveX;
        }

        y += moveAmountY;
        if (Enemy::IsWall(
            static_cast<int>(x),
            static_cast<int>(y),
            static_cast<int>(radius)))
        {
            y -= moveAmountY;
            moveY = -moveY;
        }

        return;
    }

    // 自由に動ける敵が減るほど速度を上げる
    //↓初期のEnemyの数に合わせる
    constexpr int INITIAL_FREE_ENEMY_COUNT = 10;
    //↓一体減るごとにこの数字分スピードが加算される
    constexpr float SPEED_UP_PER_MISSING_ENEMY = 0.8f;

    int missingCount = INITIAL_FREE_ENEMY_COUNT - freeEnemyCount;
    if (missingCount < 0) missingCount = 0;

    float speedMultiplier =
        1.0f + missingCount * SPEED_UP_PER_MISSING_ENEMY;

    float moveStep = speed * speedMultiplier;
  
    x += moveX * moveStep;
    if (Enemy::IsWall(static_cast<int>(x), static_cast<int>(y), static_cast<int>(radius)))
    {
        x = prevX;
    }
    y += moveY * moveStep;
    if (Enemy::IsWall(static_cast<int>(x), static_cast<int>(y), static_cast<int>(radius)))
    {
        y = prevY;
    }
  
}

void Enemy::CatchEnemy()
{
	x = leader->x + offsetX;
	y = leader->y + offsetY;
}

//フレーム更新
void Enemy::Update(const Player& player, int freeEnemyCount)
{
	//スイッチ文で状態ごとに処理を分ける
    switch (state)
    {
	case EnemyState::Walk: //歩く状態の処理
		Enemy::EnemyWalk(player, freeEnemyCount);
        if (Enemy::IsInEscapeRange(player) == true && state == EnemyState::Walk)
        {
            state = EnemyState::Escape;
        }
        Enemy::CheckHitPlayer(player);
        break;

	case EnemyState::Escape: //逃げる状態の処理
		Enemy::EnemyEscape(player, freeEnemyCount);
        if (Enemy::IsInEscapeRange(player) != true && state == EnemyState::Escape)
        {
			state = EnemyState::Walk;
        }
        Enemy::CheckHitPlayer(player);
        break;

	case EnemyState::PlayerCatch: //くっついた状態の処理
        Enemy::CatchPlayer(player);
        break;

	case EnemyState::Fly://飛ぶ状態の処理
        enemyMove(freeEnemyCount);
		//飛んでいる間は徐々に速度を落とす
		flySpeed -= 0.05f;
		if (flySpeed <= 0.0f)//速度が0になったら歩く状態に戻す
		{
			flySpeed = 0.0f;
			state = EnemyState::Walk;
		}
        break;

	case EnemyState::EnemyCatch://CPUにくっついた状態の処理
		if (leader == nullptr)//リーダーがいない場合は何もしない
        {
            break;
        }
        if (leader->state == EnemyState::PlayerCatch)
        {
			offsetX = x - player.GetX();
			offsetY = y - player.GetY();
			state = EnemyState::PlayerCatch;
			Enemy::CheckHitPlayer(player);
            break;
        }
		//リーダーがいる場合はリーダーの位置にくっつく
        CatchEnemy();

    case EnemyState::Stun:
        StunFrame -= 1;
        if (StunFrame == 0)
        {
            state = EnemyState::Walk;
        }
        Enemy::CheckHitPlayer(player);
        break;
    }
}

void Enemy::SetOffset(float offX, float offY)
{
	offsetX = offX;
	offsetY = offY;
}

float Enemy::GetRadius()const { return radius; }

void Enemy::Shoot(float dirX, float dirY, float power) {
    // 捕まっているEnemyだけ打てる
    if (state != EnemyState::PlayerCatch)
    {
        return;
    }

    // 飛ぶ方向を覚えておく（Fly の間はこの方向に進む）
    moveX = dirX;
    moveY = dirY;

    // 飛ぶ速度を power に合わせて設定する（例：power をそのまま使うか倍率をかける）
    flySpeed = power; // ※もし遅すぎる/速すぎる場合は power * 0.1f などで調整してください

    // 状態を飛んでいるに変更する
    state = EnemyState::Fly;
}

//指定した場所(x, y)にEnemyを置いたとき、壁かマップの外にかかるかを調べる
//static なので、Enemyを作る前（出現の場所を決めるとき）でも Enemy::IsWall(x, y, 半径) で呼べる
//壁かマップの外にかかっていたら true、かかっていなければ false を返す
bool Enemy::IsWall(int x, int y, int radius)
{
    //マップの情報と、1マスの大きさを取得する
    StageMap& stagemap = StageMap::GetInstance();
    const auto& map = stagemap.GetMAP();
    int TileSize = stagemap.GetTileSize();

    //マップは画面の真ん中に寄せて描かれているので、左側の空白の大きさを計算する
    int MapWidth = static_cast<int>(map[0].size());
    int mapOffsetX = (Config::Width - MapWidth * TileSize) / 2;

    //x, y は中心なので、半径を使って四隅（左・右・上・下の端）を出す
    //右と下は -1 して、ちょうどマスの境目のときに隣のマスを調べないようにする
    int left = static_cast<int>(x - radius);
    int right = static_cast<int>(x + radius - 1);
    int top = static_cast<int>(y - radius);
    int bottom = static_cast<int>(y + radius - 1);

    //四隅が何列目かを出す（左の空白を引いてから、1マスの大きさで割る）
    int GridX[2] =
    {
        (right - mapOffsetX) / TileSize,
        (left - mapOffsetX) / TileSize
    };

    //四隅が何行目かを出す（1マスの大きさで割る）
    int GridY[2] =
    {
        top / TileSize,
        bottom / TileSize
    };

    //列2つ × 行2つ ＝ 四隅のマスを全部調べる
    for (int gy : GridY)
    {
        for (int gx : GridX)
        {
            // マップの外なら移動できない
            //（先に調べないと、map[gy][gx] でない場所を見てしまい落ちる）
            if (gy < 0 || gy >= map.size() ||
                gx < 0 || gx >= map[gy].size())
            {
                return true;
            }

            // 2は壁なので移動できない
            if (map[gy][gx] == 2)
            {
                return true;
            }
        }
    }
    //四隅のどこも壁ではなかった
    return false;
}

//動いた後（または押された後）に呼ぶ
//今の位置で四隅のどこかが壁かマップの外にかかっていたら、動く前の位置（prevX, prevY）に戻す
//prevX, prevY は enemyMove() で動く前に保存しているので、自分で動くEnemyのときだけ呼ぶ
void Enemy::WallHitdirection()
{
    //マップの情報と、1マスの大きさを取得する
    StageMap& stagemap = StageMap::GetInstance();
    const auto& map = stagemap.GetMAP();
    int TileSize = stagemap.GetTileSize();

    //マップは画面の真ん中に寄せて描かれているので、左側の空白の大きさを計算する
    int MapWidth = static_cast<int>(map[0].size());
    int mapOffsetX = (Config::Width - MapWidth * TileSize) / 2;

    //x, y は中心なので、半径を使って四隅（左・右・上・下の端）を出す
    int left = static_cast<int>(x - radius);
    int right = static_cast<int>(x + radius -1);
    int top = static_cast<int>(y - radius);
    int bottom = static_cast<int>(y + radius -1);

    //四隅が何列目か・何行目かを出す
    int GridX[2] =
    {
        (right - mapOffsetX) / TileSize,
        (left - mapOffsetX) / TileSize
    };

    int GridY[2] = 
    {
        top / TileSize,
        bottom / TileSize
    };

    for (int gy : GridY)
    {
        for (int gx : GridX)
        {
            // マップの外なら移動できない → 動く前の位置に戻して終わる
            //（return しないと、下の map[gy][gx] でない場所を見てしまい落ちる）
            if (gy < 0 || gy >= map.size() ||
                gx < 0 || gx >= map[gy].size())
            {
                x = prevX;
                y = prevY;
                return;
            }

            // 2は壁なので移動できない → 動く前の位置に戻して終わる
            if (map[gy][gx] == 2)
            {
                x = prevX;
                y = prevY;
                return;
            }
        }
    }
}

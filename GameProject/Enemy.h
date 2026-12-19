#pragma once
#include"EnemyState.h"
#include"Player.h"
//class Player;

class Enemy
{
public:
    //コンストラクタ
    Enemy(float x, float y);
    //Enemyの更新
    void Update(const Player& player, int freeEnemyCount);
    //座標取得
    float x;
    float y;
    float radius = 32.0f;
    //描画
    void Draw() const;
	//鬼に捕まっているか
    bool IsAttached() const
    {
        return state == EnemyState::PlayerCatch;
    }
    //逃げる範囲に入っているか判定する
    bool IsInEscapeRange(const Player& player)const;
    //飛んでいるかを判定する
    bool IsShot() const;
    //CPU 同士の当たり判定の関数を作る
    void CheckHitEnemy(Enemy& other, const Player& player);
    //プレイヤーに打たれたときに呼ぶ（dirX, dirY は飛ぶ方向。長さ1にしてから渡す）
    void Shoot(float dirX, float dirY);
    //Enemyが逃げているまたは歩いているを判定する
    bool IsFree() const;
    void SetOffset(float offX, float offY);
    float GetRadius()const;
    void Shoot(float dirX, float dirY, float power);
    //(x, y) に半径 radius のEnemyを置いたとき、壁かマップの外にかかるか（かかるなら true）
    //static なので Enemy を作る前でも Enemy::IsWall(x, y, 半径) で呼べる（出現の場所選びに使う）
    static bool IsWall(int x, int y, int radius);
private:
    EnemyState state = EnemyState::Walk;
    //円の半径
    //移動速度
    float speed;
    //Playerが一定の距離に来ると逃げる
    float Runaway;
	//飛んでいるときの移動速度
	float flySpeed = 10.0f;
    //Enemyの移動方向
    float moveX;
    float moveY;
    //移動前の座標
    float prevX;
    float prevY;
    // PlayerCatch のとき：鬼から見たずれ
    // EnemyCatch のとき：リーダーから見たずれ
    float offsetX;
    float offsetY;
    //リーダーを覚える変数
    Enemy* leader = nullptr;
	//Enemyのくっついている数を数える変数
	int EnemyCount = 0;

    int randomMoveTimer = 100;

    int imageHandle;

    int StunFrame = 0;

    //当たった瞬間
    void CheckHitPlayer(const Player& player);
    //Enemyが逃げる処理を作る
    void EnemyEscape(const Player& player, int freeEnemyCount);
    //Enemyが歩く処理を作る
    void EnemyWalk(const Player& player, int freeEnemyCount);
    //EnemyがPlayerにくっつく処理を作る
    void CatchPlayer(const Player& player);
    //Enemyが動く関数
    void enemyMove(int freeEnemyCount);
	//Enemyをくっつける関数
    void CatchEnemy();
    //壁の当たり判定：動いた後に壁かマップの外にかかっていたら、prevX, prevY に戻す
    void WallHitdirection();
};

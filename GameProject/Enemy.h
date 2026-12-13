#pragma once
#include"EnemyState.h"
class Player;

class Enemy
{
public:
    //コンストラクタ
    Enemy(float x, float y);
    //Enemyの更新
    void Update(float playerX, float playerY);
    //座標取得
    float x;
    float y;
    //描画
    void Draw() const;
	//鬼に捕まっているか
    bool IsAttached() const
    {
        return state == EnemyState::PlayerCatch;
    }
    //逃げる範囲に入っているか判定する
    bool IsInEscapeRange(float playerX, float playerY)const;
    //飛んでいるかを判定する
    bool IsShot() const;
    //CPU 同士の当たり判定の関数を作る
    void CheckHitEnemy(Enemy& other, float playerX, float playerY);
    //プレイヤーに打たれたときに呼ぶ（dirX, dirY は飛ぶ方向。長さ1にしてから渡す）
    void Shoot(float dirX, float dirY);
    //Enemyが逃げているまたは歩いているを判定する
    bool IsFree() const;
private:
    EnemyState state = EnemyState::Walk;
    //円の半径
    float radius = 32.0f;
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

    //当たった瞬間
    void CheckHitPlayer(float playerX, float playerY);
    //Enemyが逃げる処理を作る
    void EnemyEscape(float playerX, float playerY);
    //Enemyが歩く処理を作る
    void EnemyWalk(float playerX, float playerY);
    //EnemyがPlayerにくっつく処理を作る
    void CatchPlayer(float playerX, float playerY);
    //Enemyが動く関数
    void enemyMove();
	//Enemyをくっつける関数
	void CatchEnemy();
};
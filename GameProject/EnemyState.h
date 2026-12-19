#pragma once
/// <summary>
/// 状態管理
/// </summary>
enum class EnemyState
{
	Walk, //ランダムで歩く
	Escape,//逃げる
	PlayerCatch,//ぷれいやーに捕まる
	Fly,//ぷれいやーに飛ばされる
	EnemyCatch,//Enemy同士でくっつく
	Stun,//スタンさせる
};

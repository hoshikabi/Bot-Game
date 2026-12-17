#pragma once
#include<vector>
#include"DxLib.h"
//とりあえず５用意しとく
enum class Stage
{
	STAGE1,
	STAGE2,
	STAGE3,
	STAGE4,
	STAGE5
};

class StageMap
{
private:
	//描画するマップ
	std::vector<std::vector<int>>MAP;

	//あらかじめ保存されたマップ
	std::vector<std::vector<int>>MAP1;
	std::vector<std::vector<int>>MAP2;
	int MAP_HIGHT;
	int OneBlockSize;//読み込んだマップのサイズ次第で一マスの大きさを変える
	int  TileSize = 0;

	//＝＝＝＝＝＝＝＝＝＝＝＝＝＝＝＝＝＝＝＝＝＝＝＝＝＝＝＝＝＝＝
	//試運転してる変数
	//＝＝＝＝＝＝＝＝＝＝＝＝＝＝＝＝＝＝＝＝＝＝＝＝＝＝＝＝＝＝＝
	
	int GroundColor = GetColor(206, 230, 193);
	int WallColor = GetColor(150, 75, 0);

	//＝＝＝＝＝＝＝＝＝＝＝＝＝＝＝＝＝＝＝＝＝＝＝＝＝＝＝＝＝＝＝
	Stage stage = Stage::STAGE1;

public:
	void Init();
	void LosdStage();
	void Draw();

	int Calculation();//一マスの大きさを計算

	const std::vector<std::vector<int>>& GetMAP() const
	{
		return MAP;
	}
	int GetTileSize() { return TileSize; }
	static StageMap& GetInstance();
};


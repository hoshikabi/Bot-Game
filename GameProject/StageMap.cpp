#include"Dxlib.h"
#include<fstream>
#include<sstream>
#include<string>
#include<vector>
#include"StageMap.h"
#include"Config.h"

StageMap& StageMap::GetInstance()   
{
	static StageMap instance;
	return instance;
}

void StageMap::Init()
{
	//初期化
	MAP1.clear();
	MAP2.clear();
	//std::ifstream 適当な変数名("CSVの保存場所");←これでファイルを読み込む
	std::ifstream stage1("StageMap/Stage1.csv");
	std::ifstream stage2("StageMap/Stage2.csv");

	//ステージ1のCSVファイルを読み込む
	std::string line;
	for (; std::getline(stage1, line);)//Stage1の中身をlineが読み取れなくなるまでループ
	{
		std::stringstream ss(line);//lineの中身をssにストリームとして保存
		std::vector<int>Line_X;
		std::string MapData;

		for (;std::getline(ss, MapData, ',');)//ssの数字を,区切りで1つずつ読み取っていく
		{
			Line_X.push_back(std::stoi(MapData));//数字を1つずつ入れていく
		}
		MAP1.emplace_back(Line_X);//mapに保存（次の列に保存）
	}

	//ステージ2のCSVファイルを読み込む
	for (; std::getline(stage2, line);)//Stage1の中身をlineが読み取れなくなるまでループ
	{
		std::stringstream ss(line);//lineの中身をssにストリームとして保存
		std::vector<int>Line_X;
		std::string MapData;

		for (;std::getline(ss, MapData, ',');)//ssの数字を,区切りで1つずつ読み取っていく
		{
			Line_X.push_back(std::stoi(MapData));//数字を1つずつ入れていく
		}
		MAP2.emplace_back(Line_X);//mapに保存（次の列に保存）
	}

	//読み込んだファイルを閉じる
	stage1.close();
	stage2.close();
}

void StageMap::LosdStage()
{
	switch (stage)
	{
	case Stage::STAGE1:
	{
		MAP = MAP1;
		break;
	}
	case Stage::STAGE2:
	{
		MAP = MAP2;
		break;
	}
	}
	MAP_HIGHT = MAP.size();
	TileSize = Config::Height / MAP_HIGHT;//一マスの大きさを計算(グリッド方式の際に使用)
	OneBlockSize = TileSize;
}

void StageMap::Draw()
{
	for (int y = 0; y < MAP.size(); y++)
	{
		for (int x = 0; x < MAP[y].size(); x++)
		{
			switch (MAP[y][x])
			{
			case 0://空気（仮）
			{
				break;
			}
			case 1://地面（仮）
			{
				DrawBox(((Config::Width - MAP[y].size() * OneBlockSize) / 2) + x * OneBlockSize,
					y * OneBlockSize,
					((Config::Width - MAP[y].size() * OneBlockSize) / 2) + x * OneBlockSize + OneBlockSize,
					y * OneBlockSize + OneBlockSize,
					GroundColor, TRUE);
				break;
			}
			case 2://壁（仮）
			{
				DrawBox(((Config::Width - MAP[y].size() * OneBlockSize) / 2) + x * OneBlockSize,
					y * OneBlockSize,
					((Config::Width - MAP[y].size() * OneBlockSize) / 2) + x * OneBlockSize + OneBlockSize,
					y * OneBlockSize + OneBlockSize,
					WallColor, TRUE);
				break;
			}
			}
		}
	}
}

//これをDrawRotaGraph3の拡大率に用いるとサイズに合わせて描画できる
int StageMap::Calculation()
{
	//そのマップの一マスの大きさ÷Defaultの大きさで倍率をDrawRotaGraph3の倍率を出す
	return TileSize / Config::DefaultSize;//一マスの大きさを計算
}
#pragma once
#include<graphics.h>
#include<vector>
#include<iostream>
using namespace std;
#include<fstream>
extern ofstream outfile;

struct ChessPos
{
	int row;
	int col;
};

typedef enum
{
	CHESS_WHITE=-1,
	CHESS_BLACK=1
} chess_kind;

class Chess
{
public:
	Chess(int g, int margin_l, int margin_t, float chesspiece_size);
	void init();
	void chessDown(ChessPos* p, chess_kind kind);//落子
	bool clickBoard(int x, int y, ChessPos* p);//检查点击位置是否有效
	int getSize();
	bool isOver();
	int getElement(int i, int j);

private:
	vector<vector<int>> map;
	IMAGE image_white;
	IMAGE image_black;
	int margin_left;
	int margin_top;
	int grade;
	float chessPieceSize;
	bool playFlag;
	void updateMap(ChessPos* p);
	//检查是否已经结束
	bool checkWin();

	//记录最后一个落子的位置
	ChessPos lastPos;
};


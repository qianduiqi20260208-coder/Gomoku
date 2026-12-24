#include "Chess.h"
#include<mmsyscom.h>
#pragma comment(lib,"winmm.lib")
#include<math.h>
#include<fstream>
#include<conio.h>

std::ofstream outfile("output.txt"); // 打开或创建名为 "output.txt" 的文件
void putimagePNG(int x, int y, IMAGE* picture) //x为载入图片的X坐标，y为Y坐标
{
	// 变量初始化
	DWORD* dst = GetImageBuffer();    // GetImageBuffer()函数，用于获取绘图设备的显存指针，EASYX自带
	DWORD* draw = GetImageBuffer();
	DWORD* src = GetImageBuffer(picture); //获取picture的显存指针
	int picture_width = picture->getwidth(); //获取picture的宽度，EASYX自带
	int picture_height = picture->getheight(); //获取picture的高度，EASYX自带
	int graphWidth = getwidth();       //获取绘图区的宽度，EASYX自带
	int graphHeight = getheight();     //获取绘图区的高度，EASYX自带
	int dstX = 0;    //在显存里像素的角标

	// 实现透明贴图 公式： Cp=αp*FP+(1-αp)*BP ， 贝叶斯定理来进行点颜色的概率计算
	for (int iy = 0; iy < picture_height; iy++)
	{
		for (int ix = 0; ix < picture_width; ix++)
		{
			int srcX = ix + iy * picture_width; //在显存里像素的角标
			int sa = ((src[srcX] & 0xff000000) >> 24); //0xAArrggbb;AA是透明度
			int sr = ((src[srcX] & 0xff0000) >> 16); //获取RGB里的R
			int sg = ((src[srcX] & 0xff00) >> 8);   //G
			int sb = src[srcX] & 0xff;              //B
			if (ix >= 0 && ix <= graphWidth && iy >= 0 && iy <= graphHeight && dstX <= graphWidth * graphHeight)
			{
				dstX = (ix + x) + (iy + y) * graphWidth; //在显存里像素的角标
				int dr = ((dst[dstX] & 0xff0000) >> 16);
				int dg = ((dst[dstX] & 0xff00) >> 8);
				int db = dst[dstX] & 0xff;
				draw[dstX] = ((sr * sa / 255 + dr * (255 - sa) / 255) << 16)  //公式： Cp=αp*FP+(1-αp)*BP  ； αp=sa/255 , FP=sr , BP=dr
					| ((sg * sa / 255 + dg * (255 - sa) / 255) << 8)         //αp=sa/255 , FP=sg , BP=dg
					| (sb * sa / 255 + db * (255 - sa) / 255);              //αp=sa/255 , FP=sb , BP=db
			}
		}
	}
}

Chess::Chess(int g, int margin_l, int margin_t, float chesspiece_size)
{
	//棋盘的规格
	this->grade = g;
	this->margin_left = margin_l;
	this->margin_top = margin_t;
	this->chessPieceSize = chesspiece_size;

	for (int i = 0; i < grade; i++)
	{
		vector<int> row;
		for (int j = 0; j < grade; j++)
		{
			row.push_back(0);
		}
		map.push_back(row);
	}

	playFlag = CHESS_BLACK;
}

void Chess::init()
{
	initgraph(897,895);
	loadimage(0, "res/棋盘2.jpg");

	mciSendString("play res/start.wav", 0, 0, 0);

	//加载白棋和黑棋图片
	loadimage(&image_black, "res/black.png", chessPieceSize, chessPieceSize, true);
	loadimage(&image_white, "res/white.png", chessPieceSize, chessPieceSize, true);

	//棋盘清零
	for (int i = 0; i < grade; i++)
	{
		for (int j = 0; j < grade; j++)
		{
			map[i][j] = 0;
		}
	}
	playFlag = true;
}

void Chess::chessDown(ChessPos* p, chess_kind kind)
{
	int x = margin_left+p->col*chessPieceSize-0.5*chessPieceSize;
	int y = margin_top+p->row*chessPieceSize-0.5*chessPieceSize;
	if (kind == CHESS_BLACK)
	{
		//putimage(x, y, &image_black);
		putimagePNG(x, y, &image_black);
	}
	else {
		//putimage(x, y, &image_white);
		putimagePNG(x, y, &image_white);
	}
	updateMap(p);
}

//判断落子的合法性
bool Chess::clickBoard(int x, int y, ChessPos* p)
{
	int res = false;
	do {
		//判断是否是在左上角落子
		//计算左上角点的坐标
		int c = (x - margin_left) / chessPieceSize;
		int r = (y - margin_top) / chessPieceSize;
		int leftTopX=margin_left+c*chessPieceSize;
		int leftTopY=margin_top+r*chessPieceSize;

		int offset = chessPieceSize * 0.4;
		int distance = sqrt((x - leftTopX) * (x - leftTopX) + (y - leftTopY) * (y - leftTopY));

		printf("offset:%d,distance:%d\n", offset, distance);
		if (distance < offset && map[r][c] == 0)
		{
			res = true;
			p->col = c;
			p->row = r;
			break;
		}

		//判断是否是在右上角落子
		int rightTopX = leftTopX + chessPieceSize;
		int rightTopY = leftTopY;
		distance = sqrt((x - rightTopX) * (x - rightTopX) + (y - rightTopY) * (y - rightTopY));
		if (distance < offset && map[r][c+1] == 0)
		{
			res = true;
			p->col = c+1;
			p->row = r;
			break;
		}

		//判断是否是在左下角落子
		int leftDownX = leftTopX;
		int leftDownY = leftTopY + chessPieceSize;
		distance = sqrt((x - leftDownX) * (x - leftDownX) + (y - leftDownY) * (y - leftDownY));
		if (distance < offset && map[r+1][c]==0)
		{
			res = true;
			p->col = c;
			p->row = r+1;
			break;
		} 
		
		//判断是否是在右下角落子
		int rightDownX = leftTopX + chessPieceSize;
		int rightDownY = leftTopY + chessPieceSize;
		distance = sqrt((x - rightDownX) * (x - rightDownX) + (y - rightDownY) * (y - rightDownY));
		if (distance < offset && map[r+1][c+1]==0)
		{
			res = true;
			p->col = c+1;
			p->row = r+1;
		}

	} while (0);

	return res;
}

int Chess::getSize()
{
	return grade;
}

bool Chess::isOver()
{
	if (checkWin())
	{
		Sleep(1500);
		if (playFlag == false)
		{
			//黑棋赢了
			mciSendString("play res/不错.mp3", 0, 0, 0);
			loadimage(0, "res/胜利.jpg");

		}
		else {
			//白棋赢了
			mciSendString("play res/失败.mp3", 0, 0, 0);
			loadimage(0, "res/失败.jpg");
		}
		_getch();
		return true;
	}
	return false;
}

int Chess::getElement(int i, int j)
{
	return map[i][j];
}

void Chess::updateMap(ChessPos* p)
{
	lastPos = *p;
	//cout << "p->row:" << p->row << " p->col:" << p->col << endl;
	map[p->row][p->col] = playFlag ? CHESS_BLACK : CHESS_WHITE;
	playFlag = !playFlag;
}

bool Chess::checkWin()
{
	int row = lastPos.row;
	int col = lastPos.col;

	//检查水平方向
	for (int i = 0; i < 5; i++)
	{
		if (col-i+4<grade&&col-i>=0&&
			map[row][col-i] == map[row][col-i + 1] &&
			map[row][col-i] == map[row][col-i+ 2] &&
			map[row][col-i] == map[row][col-i + 3] &&
			map[row][col-i] == map[row][col-i + 4])
		{
			return true;
		}
	}

	//检查垂直方向
	for (int i = 0; i < 5; i++)
	{
		if (row-i>=0&&row-i+4<grade&&
			map[row-i][col]==map[row-i+1][col]
			&&map[row-i][col]==map[row-i+2][col]
			&&map[row-i][col]==map[row-i+3][col]
			&&map[row-i][col]==map[row-i+4][col])
		{
			return true;
		}
	}

	//检查副对角线
	for (int i = 0; i < 5; i++)
	{
		if (row-i>=0&&row-i+4<grade&&
			map[row-i][col-i] == map[row-i + 1][col-i + 1] &&
			map[row-i][col-i] == map[row-i + 2][col-i + 2] &&
			map[row-i][col-i] == map[row-i + 3][col-i + 3]&&
			map[row-i][col-i]==map[row-i+4][col-i+4])
		{
			return true;
		}
	}

	//检查主对角线
	for (int i = 0; i < 5; i++)
	{
		if (row+i<grade&&row+i-4>=0&&col-i>=0&&col-i+4<grade&&
			map[row+i][col-i]==map[row+i-1][col-i+1]&&
			map[row+i][col-i] == map[row+i - 2][col-i + 2] &&
			map[row+i][col-i] == map[row+i - 3][col-i + 3] &&
			map[row+i][col-i] == map[row+i - 4][col-i + 4] )
		{
			return true;
		}
	}

	return false;
}

#pragma once
#include "AI.h"
#include "Chess.h"
#include "Man.h"
class GameControl
{
public:
	GameControl(Chess* chess, Man* man, AI* ai);
	void play();//开始对局
private:
	Chess* chess;
	Man* man;
	AI* ai;
};


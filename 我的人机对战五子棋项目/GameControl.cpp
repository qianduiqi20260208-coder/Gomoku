#include "GameControl.h"

GameControl::GameControl(Chess* chess, Man* man, AI* ai)
{
	this->ai = ai;
	this->man = man;
	this->chess = chess;
	man->init(this->chess);
	ai->init(this->chess);
}

void GameControl::play()
{
	//ÆåÅÌ³õÊ¼»¯
	chess->init();
	while (1)
	{
		man->go();
		if (chess->isOver())
		{
			chess->init();
			continue;
		}
		ai->go();
		if (chess->isOver())
		{
			chess->init();
			continue;
		}
	}
}

int main()
{
    Chess chess(13, 44, 43, 67.3f);
    Man man;
    AI ai;
    GameControl game(&chess, &man, &ai);
    game.play();
    return 0;
}

#include"Engine.h"

namespace U3D
{
	CPlant::CPlant()
	{
		board = new CBoard("res/Ê÷.png", 50, 100, 1);
		board->setParent(this);
		addElement(board);
		objectType = -1;
	}

	CPlant::CPlant(char*flieName, float wid, float hei, float s)
	{
		board = new CBoard(flieName, wid, hei, s);
		board->setParent(this);
		addElement(board);
		setAABBCollider(board->getLenght(), board->getWidth(), board->getHeigth(), board->getPosition());
		objectType = -1;
	}


	void CPlant::update()
	{

	}

	CPlant::~CPlant()
	{
		//delete board;
	}
}
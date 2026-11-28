#include "stdafx.h"

static float dirSpeed = 6.0f;

CEnemy::CEnemy()
{
}

CEnemy::CEnemy(char *fileName)
{
	enemy = new CAnimateModel;
	enemy->load(fileName);
	enemy->setAnimate(0);
	enemy->calculateBounds(&minPoint, &maxPoint);
	enemy->setScale(50, 50, 50);
	setPosition(8000, 160, 8000);
	
	if (strcmp(fileName, "res/model/Ö÷½Ç/NPC.OBJ") == 0)
	{
		setAABBCollider(200, 200, 1000,Vector3D(0,0,0));
	}
	else
	{
		setAABBCollider(minPoint, maxPoint);
	}

	addElement(enemy);
	//enemy->load("res/model/dwarf/dwarf.x");
	//enemy->setAnimSpeed(100);
}

void CEnemy::update()
{
	if (strcmp(name, "NPC") == 0)
	{
	}
	else
	{
		setZ(getPosition().z + dirSpeed);
		if (getPosition().z > 10000)
		{
			setAngleY(180);
			dirSpeed = -5;
		}
		else if (getPosition().z < 100)
		{
			dirSpeed = 5;
			setAngleY(0);
		}
	}

}


CEnemy::~CEnemy()
{
}

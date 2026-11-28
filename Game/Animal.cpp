#include "stdafx.h"


float CAnimal::nowDir = 0.0f;

CAnimal::CAnimal()
{
}

CAnimal::CAnimal(char*filePaht)
{
	animal = new CAnimateModel;
	animal->load(filePaht);
	animal->calculateBounds(&minPoint, &maxPoint);
	animal->setAnimate(0);
	animal->setAnimSpeed(50);
	setAABBCollider(minPoint, maxPoint);
	addElement(animal);
}

void CAnimal::update()
{
// 	if (strcmp(name, "гу") == 0)
// 	{
// 		setZ(getPosition().z+nowDir);
// 
// 		if (getPosition().z > 5500)
// 		{
// 			nowDir = -5;
// 		}
// 		else if (getPosition().z < 200)
// 		{
// 			nowDir = 5;
// 		}
// 
// 	}
}


CAnimal::~CAnimal()
{
}

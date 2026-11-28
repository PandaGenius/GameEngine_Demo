#include "stdafx.h"

Star::Star()
{

}

Star::Star(Vector3D center, float rad, char *fileName)
{
	objectType = 4;
	firstPos = center;
	setPosition(center);
	m_star = new U3D::CBall(Vector3D(0,0,0),rad, fileName);
	addElement("ÐÇ³½", m_star);

}


void Star::update()
{
	float speed =10.0f;
	pos.z+=speed;

	if (getPosition().z >= 0)
	{
		isActivate = false;
	}

}

void Star::reset()
{
	setPosition(firstPos);
	int c = StarPool::getInstance()->getStarCount()-1;
	StarPool::getInstance()->setStarCount(c);

	if (strcmp(name, "ÐÇÇò") == 0)
	{
		CPlateForm::getInstance()->setGameMode(FALLING);
	}
}


Star::~Star()
{


}




StarPool*StarPool::instance = NULL;
StarPool::StarPool()
{

}

StarPool*StarPool::getInstance()
{
	if (instance == NULL)
		instance = new StarPool;

	return instance;
}


void StarPool::init()
{
	int max_deep = -1000;
	starInitPos[0] = Vector3D(-100, 100, max_deep);
	starInitPos[1] = Vector3D(0, 100, max_deep);
	starInitPos[2] = Vector3D(100, 100, max_deep);
	starInitPos[3] = Vector3D(-100, 0, max_deep);
	starInitPos[4] = Vector3D(100, 0, max_deep);
	starInitPos[5] = Vector3D(-100, -100, max_deep);
	starInitPos[6] = Vector3D(0, -100, max_deep);
	starInitPos[7] = Vector3D(100, -100, max_deep);
	starInitPos[8] = Vector3D(0, 0, max_deep);


	for (int i = 0; i < 50; ++i)
	{
		int s = rand() %7;
		if (i == 49)
		{
			Star *star = new Star(starInitPos[8],earthSize, "res/ÆäËû/µØÇò.png");
			star->setName("ÐÇÇò");
			starList.push_back(star);
		}
		else
		{
			Star *star = new Star(starInitPos[s], starSzie,"res/ÆäËû/ÔÉÊ¯.png");
			star->setName("ÐÇ³½");
			starList.push_back(star);
		}
	}

}


Star* StarPool::popStar()
{
	Star*star = *(starList.begin());
	starList.pop_front();
	starList.push_back(star);
	starLocation++;
	starCount++;
	
	return star;
}


StarPool::~StarPool()
{
	list<Star*>::iterator d;
	for (d = starList.begin();d!=starList.end();)
	{
		delete(*d);
		starList.erase(d++);
	}
}

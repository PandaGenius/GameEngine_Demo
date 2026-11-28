#include "stdafx.h"

static float x = 0.5;
static float y = 0.5;
static float angle=0;
static float zoomX=0.01;
static float zoomY=0.01;

CPlayer::CPlayer()
{
	 pic1 = new  CPicture("À¯±ÊÐ¡ÐÂ.png");
	 addElement(pic1);
}

CPlayer::CPlayer(char* fileName)
{
	pic1 = new CPicture(fileName);
	addElement(pic1);
}

void CPlayer::update()
{
	pic1->setScale(0.5, 0.5);

	/*pic1->setAngle(angle);
	x+= zoomX;
	y+= zoomY;
	
	angle++;
	if (angle >= 360){angle = 0;}
	if (x <= 0.1) { zoomX = 0.01; }
	if (y <= 0.1) { zoomY = 0.01; }
	if (x >= 1) { zoomX = -0.01; }
	if (y >= 1) { zoomY = -0.01; }*/
}

CPlayer::~CPlayer()
{
}
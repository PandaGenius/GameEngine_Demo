#pragma once

class InSpaceScene:public U3D::CScene
{
	CCTexture *drive;
	U3D::CSkyBox *UniverseSky;		//”Ó÷ÊÃÏø’∫–
	Star *stars;					//–«≥Ω
	int currentStarNum =0;
	bool my_talk=true;
	bool fscanf_talk = true;
	bool isPlaybaojing = false;

public:
	void _draw2D();
	void update();


	void intoStar();//Ω¯»Î–««Ú
	InSpaceScene();
	~InSpaceScene();
};


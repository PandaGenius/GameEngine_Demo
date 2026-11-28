#include "stdafx.h"


InSpaceScene::InSpaceScene()
{
	CPlateForm::getInstance()->setGameMode(IN_SPACE);
	Camera::getInstance()->allVecInit();
	CPlateForm::getInstance()->m_Audio.ChannelStop(CPlateForm::getInstance()->m_MusicIndex);
	CPlateForm::getInstance()->m_MusicIndex = CPlateForm::getInstance()->m_Audio.LoadFile("res/ÒôÐ§/ÔÚÓîÖæ±³¾°ÒôÀÖ.mp3", BASS_MUSIC_LOOP);
	CPlateForm::getInstance()->m_Audio.ChannelPlay(CPlateForm::getInstance()->m_MusicIndex, true);

	drive = CTextureManager::getInstance()->addTexture("res/UI/¼ÝÊ»²Õ.png");
	char *texTure[6] = { "res/skyBox/Universe_left.png",
		"res/skyBox/Universe_right.png",
		"res/skyBox/Universe_top.png",
		"res/skyBox/Universe_bottom.png" ,
		"res/skyBox/Universe_front.png",
		"res/skyBox/Universe_back.png"
	};

	UniverseSky = new U3D::CSkyBox(texTure);
	UniverseSky->create(2800);
	addObject("Ìì¿ÕºÐ",UniverseSky);
	 
}

void InSpaceScene::_draw2D()
{
	CEffects::getInstance()->displayBoard(640,480,1280,960, drive->getTextureID());

	if (my_talk)
	{
		if (CEffects::getInstance()->mytalk(520, 890, 280, 180))
		{
			my_talk = false;
		}
	}
	if (fscanf_talk)
	{
		if (CEffects::getInstance()->fscanftalk(920, 890, 280, 180))
		{
			fscanf_talk = false;
		}
	}

	if (!my_talk && !fscanf_talk)
	{
		CEffects::getInstance()->disPlayTwinkling(640, 480, 1280, 960, CEffects::getInstance()->getTexTree()["¾¯±¨"].front()->getTextureID());
		if (!isPlaybaojing)
		{
			CPlateForm::getInstance()->m_Audio.ChannelStop(CPlateForm::getInstance()->m_MusicIndex);
			CPlateForm::getInstance()->m_MusicIndex = CPlateForm::getInstance()->m_Audio.LoadFile("res/ÒôÐ§/ÔÚÓîÖæ±¨¾¯.mp3", BASS_MUSIC_LOOP);
			CPlateForm::getInstance()->m_Audio.ChannelPlay(CPlateForm::getInstance()->m_MusicIndex, true);
			isPlaybaojing = true;
		}
	}
}

void InSpaceScene::update()
{
	if (StarPool::getInstance()->getStarCount()<StarPool::getInstance()->MAX_STAR_COUNT())
	{
		stars = StarPool::getInstance()->popStar();
		addObject(stars);
	}
	if (CPlateForm::getInstance()->getGameMode()==FALLING)
	{
		intoStar();
	}

	
}


void InSpaceScene::intoStar()
{
	U3D::ChangeScene(FallingScene);
}


InSpaceScene::~InSpaceScene()
{
}

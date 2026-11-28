#include "stdafx.h"

 
FallingScene::FallingScene()
{
	CPlateForm::getInstance()->setGameMode(FALLING);
	Camera::getInstance()->allVecInit();
	Camera::getInstance()->upRotate(55);
	glEnable(GL_FOG);
	
	CPlateForm::getInstance()->m_Audio.ChannelStop(CPlateForm::getInstance()->m_MusicIndex);
	CPlateForm::getInstance()->m_MusicIndex = CPlateForm::getInstance()->m_Audio.LoadFile("res/音效/坠落场景背景音乐.mp3", BASS_MUSIC_LOOP);
	CPlateForm::getInstance()->m_Audio.ChannelPlay(CPlateForm::getInstance()->m_MusicIndex, true);
	
	craft = CraftPool::getInstance()->popCraft();
	addObject("飞船", craft);

	dir = Vector3D(0,-10,0);
}

void FallingScene::update()
{
	if (!saveCameraPos)
	{
		Vector3D _pos = craft->getPosition() - (Camera::getInstance()->getLook() * lookDistance) + (Camera::getInstance()->getUp()*upDistance);
		Camera::getInstance()->setPosition(_pos);
		saveCameraPos = true;
	}
	if (!isSavefallPos)
	{
		fallPos = craft->getPosition();
		isSavefallPos = true;
	}
	if (!isSaveInSkyPos)
	{
		Vector3D _pos = craft->getPosition() + Vector3D(0, 2000, -2800);
		inSkyPos = _pos;
		dir = (craft->getPosition() - inSkyPos).Normalize()*fallSpeed;
		isSaveInSkyPos = true;
	}
	if (saveCameraPos&&isSavefallPos&&isSaveInSkyPos)
	{
		inSkyPos += dir;
		if (inSkyPos %= fallPos)
		{
			inSkyPos = fallPos;
			if (!isPlayBangAudio)
			{
				CPlateForm::getInstance()->m_Audio.ChannelPlay(CPlateForm::getInstance()->m_Audio.LoadFile("res/音效/坠落场景音效.mp3", BASS_MUSIC_FX), true);
				isPlayBangAudio = true;
			}
			if (!isSaveLanding)
			{
				Vector3D nosPos = Camera::getInstance()->getPosition();
				nosPos.y += 30;
				Camera::getInstance()->setPosition(nosPos);
				isShake = true;
				isSaveLanding = true;
			}
		}
		craft->setPosition(inSkyPos);
	}

	if (isShake)
	{
		float sinValue;
		fudu += 0.5f;
		sinValue = sin(fudu);

		Vector3D _pos = Camera::getInstance()->getPosition();
		Camera::getInstance()->rightRotate(sinValue*0.5);
		_pos.y += sinValue*20;
		Camera::getInstance()->setPosition(_pos);
		if (fudu >=2*GL_PI)
		{
			isShake = false;
			isLanding = true;
		}
	}
	

	if (isLanding)
	{
		if (lookDistance <=1300)
		{
			isLanding = false;
			isMove = true; 
		}
		Vector3D _pos = craft->getPosition() - (Camera::getInstance()->getLook() * lookDistance) + (Camera::getInstance()->getUp()*upDistance);
		Camera::getInstance()->setPosition(_pos);
		lookDistance-=4;
		upDistance--;
	}
	
	if (isMove)
	{
		CEffects::getInstance()->displayBoard(640,480,300,100, CEffects::getInstance()->getTexTree()["脱离提示"].front()->getTextureID());
		//CEffects::getInstance()->提示让按E键离开飞船的图片
		if (CEffects::getInstance()->pickupLoad(".正在离开飞船"))
		{
			gotoMainScene();
		}
	}
}



void FallingScene::gotoMainScene()
{
	U3D::ChangeScene(CMainScene);
}


FallingScene::~FallingScene()
{
}

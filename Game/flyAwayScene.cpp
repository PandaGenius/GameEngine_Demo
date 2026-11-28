#include "stdafx.h"


flyAwayScene::flyAwayScene()
{
	Camera::getInstance()->allVecInit();
	CPlateForm::getInstance()->setGameMode(FLY);

	/*CPlateForm::getInstance()->m_Audio.ChannelStop(CPlateForm::getInstance()->m_MusicIndex);
	CPlateForm::getInstance()->m_MusicIndex = CPlateForm::getInstance()->m_Audio.LoadFile("res/音效/飞走场景背景音乐.mp3", BASS_MUSIC_LOOP);
	CPlateForm::getInstance()->m_Audio.ChannelPlay(CPlateForm::getInstance()->m_MusicIndex, true);*/

	craft = CraftPool::getInstance()->popCraft();
	//craft->partic->setVisible(false);
	addObject("飞走的飞船", craft);
}


void flyAwayScene::update()
{
	static float angleY = 0.0f;
	static float angleX = 0.0f;


	if (!rotationOver)
	{
		Vector3D pos = craft->getPosition() - (Camera::getInstance()->getLook() * 1500) + (Camera::getInstance()->getUp() * 700);
		Camera::getInstance()->setPosition(pos);
		if (angleY < 180.f)
		{
			Camera::getInstance()->upRotate(0.5);
		}
		else if (angleY > 180)
		{
			angleY = 180;
			if (!isUp)//还没有上升
			{
				isUp = true;
				up = 1;
				rotationOver = true;
			}
		}
		angleY += 0.5;
	}
	

	if (isUp)
	{
		if (angleX < 20)
		{
			craft->setAngleX(-angleX+0.5);
			Vector3D Pos = craft->getPosition();
			Pos.y += angleX;
			craft->setPosition(Pos);
			Camera::getInstance()->rightRotate(-0.5);
		}

		else if (angleX > 20)
		{
			angleX = 20.0f;
			if (!isGo)
			{
				isGo = true;
				go = 1;
				isUp = false;
			}
		}
		angleX += 0.5f;
	}

	if (isGo)
	{
		CEffects::getInstance()->hintFont("----按X键出发----!",600,480);
		if (Input::getKeyDown('X'))
		{
			Go = true;
			isGo = false;
			U3D::CSceneManage::getInstance()->getCurrentScene()->sceneUseSpeedEffect = true;
			CPlateForm::getInstance()->m_Audio.ChannelPlay(CPlateForm::getInstance()->m_Audio.LoadFile("res/音效/飞船起飞.mp3", BASS_MUSIC_FX), true);
		}
	}

	if(Go)
	{
		Vector3D dir = Camera::getInstance()->getLook();
		Vector3D pos = craft->getPosition() + dir*accelerate;
		craft->setPosition(pos);
		accelerate ++;
	}
	float juLi = fabs((Camera::getInstance()->getPosition() - craft->getPosition()).length());
	if (juLi >=17000)
	{
		U3D::ChangeScene(CEnd);
	}
	
}

flyAwayScene::~flyAwayScene()
{
}

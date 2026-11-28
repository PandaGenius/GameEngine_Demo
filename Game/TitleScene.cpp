#include "stdafx.h"


	static float x = 20;
	static float y = 400;

	//这样设置的仅仅是背景这个对象的锚点，并不能改变里面图片的锚点
	//里面图片的锚点还是0.5，0.5，既然里面图片的锚点没有改变，肯定要对整个对象偏移。

	CTitleScene::CTitleScene()
	{ 
		CPlateForm::getInstance()->setGameMode(TIELEMODE);
		U3D::CSceneManage::getInstance()->setSceneName("标题场景");
		start = new U3D::Button("res/按钮/开始游戏.png", "res/按钮/开始游戏OK.png", "res/按钮/开始游戏OK.png");
		quit = new U3D::Button("res/按钮/结束.png", "res/按钮/结束OK.png", "res/按钮/结束OK.png");
		
		start->setPosition(200,700, 1);
		quit->setPosition(200, 800, 1);

		start->addEventListener(U3D::Event::MOUSE_UP, U3D::event_selector(&CTitleScene::Start));
		quit->addEventListener(U3D::Event::MOUSE_UP, U3D::event_selector(&CTitleScene::Exit));
		
		addUI(start);
		addUI(quit);

		CPlateForm::getInstance()->m_Audio.ChannelStop(CPlateForm::getInstance()->m_MusicIndex);
		CPlateForm::getInstance()->m_MusicIndex = CPlateForm::getInstance()->m_Audio.LoadFile("res/音效/标题场景背景音乐.mp3", BASS_MUSIC_LOOP);
		CPlateForm::getInstance()->m_Audio.ChannelPlay(CPlateForm::getInstance()->m_MusicIndex,true);

		for (int i =0;i <11;++i)
		{
			char temp[256];
			sprintf(temp, "res/标题场景/%d.png",i+1);
			anim[i] = new CCTexture(temp);
		}
	}

	void CTitleScene::update()
	{
		//if (Input::getKeyDown('C'))
		//{
			//CPlateForm::getInstance()->m_Audio.ChannelPlay(CPlateForm::getInstance()->m_Audio.LoadFile("res/音效/主场景攻击.mp3", BASS_MUSIC_FX),true);
		//}
	}


	static int _j = 0;
	static int timer = 0;

	void CTitleScene::_draw2D()
	{
		
		if (_j >10)
			_j = 0;

		glEnable(GL_TEXTURE_2D);
		glBindTexture(GL_TEXTURE_2D, anim[_j]->getTextureID());
		glBegin(GL_QUADS);

		glTexCoord2d(0, 1);	glVertex3f(0, 0, 1);
		glTexCoord2d(0, 0);	glVertex3f(0, 960, 1);
		glTexCoord2d(1, 0);	glVertex3f(1280, 960, 1);
		glTexCoord2d(1, 1);	glVertex3f(1280, 0, 1);

		glEnd();
		glDisable(GL_TEXTURE_2D);

		if(++timer%5==0)
			++_j;

		CUI_Manage::_draw();//绘制UI
	}

	void CTitleScene::Start(U3D::CUI*ui)
	{
		U3D::ChangeScene(InSpaceScene);
	}

	void CTitleScene::Exit(U3D::CUI*ui)
	{
		if (MessageBox(CPlateForm::getInstance()->getHwnd(), L"要退出游戏吗?", L"温馨提示", MB_OKCANCEL | MB_ICONQUESTION) == IDOK)
		{
			PostMessage(CPlateForm::getInstance()->getHwnd(), WM_CLOSE, NULL, NULL);
		}
	}

	
	CTitleScene::~CTitleScene()
	{
		//delete start;
		//delete quit;
	}

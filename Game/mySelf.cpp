#include "stdafx.h"

mySelf*mySelf::instance = NULL;

mySelf::mySelf()
{
	info = new U3D::CUI_Label("A", "宋体", 24);
	timeHand = CTextureManager::getInstance()->addTexture("res/UI/手表.png");
	isOpenBag = &U3D::CResouceManage::getInstance()->isOpenBag;

	axeHandState = CPlayer::getInstance()->axeHand->isVisible();
	knifeHandState = CPlayer::getInstance()->knifeHand->isVisible();
	WoodenBowHandState = CPlayer::getInstance()->WoodenBowHand->isVisible();
	WoodenBowHandFireState = CPlayer::getInstance()->WoodenBowHandFire->isVisible();
	TorchHandState = CPlayer::getInstance()->TorchHand->isVisible();

	mySystemUi::getInstance()->SystemUiInit();

	deadLater[0] = new U3D::Button("res/UI/重新开始0.png","res/UI/重新开始1.png","res/UI/重新开始1.png");
	deadLater[0]->addEventListener(U3D::Event::MOUSE_UP,U3D::event_selector(&mySelf::Restart));
	deadLater[0]->setPosition(490,680,0);

	deadLater[1] = new U3D::Button("res/UI/退出游戏0.png","res/UI/退出游戏1.png","res/UI/退出游戏1.png");
	deadLater[1]->addEventListener(U3D::Event::MOUSE_UP, U3D::event_selector(&mySelf::Quit));
	deadLater[1]->setPosition(640,680, 0);

	deadLater[2] = new U3D::Button("res/UI/回主菜单0.png","res/UI/回主菜单1.png","res/UI/回主菜单1.png");
	deadLater[2]->addEventListener(U3D::Event::MOUSE_UP, U3D::event_selector(&mySelf::backTitleScene));
	deadLater[2]->setPosition(790, 680, 0);

}


mySelf*mySelf::getInstance()
{
	if (instance == NULL)
		instance = new mySelf;

	return instance;
}



void mySelf::myDraw()
{
	if (CPlayer::getInstance()->IsDead())
	{
		GLuint texId = CEffects::getInstance()->getTexTree()["死亡"].front()->getTextureID();
		CEffects::getInstance()->displayBoard(640, 480, 1280, 960, texId);
		for (int i = 0;i < 3;++i)
			deadLater[i]->draw();
	}
	mySystemUi::getInstance()->draw();
	U3D::CResouceManage::getInstance()->draw();

	lookWatch();
}

void mySelf::myUpdate()
{
	if (Input::getKeyDown('B'))
		*isOpenBag = *isOpenBag == true ? false : true;

	U3D::CResouceManage::getInstance()->update();
}


void mySelf::myMsgProc(HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam)
{
	U3D::CResouceManage::getInstance()->ResMsgProc(hWnd, uMsg, wParam, lParam);
	mySystemUi::getInstance()->MsgProc(hWnd, uMsg, wParam, lParam);

	if (CPlayer::getInstance()->IsDead())
	{
		for (int i = 0;i < 3;++i)
			deadLater[i]->MsgProc(hWnd, uMsg, wParam, lParam);
	}
}

void mySelf::lookWatch()
{
	SYSTEMTIME time = CPlayer::getInstance()->getSystemTime();
	static bool saveOnce = false;//默认没有保存
	if (!saveOnce)
	{
		 axeHandState = CPlayer::getInstance()->axeHand->isVisible();
		 knifeHandState = CPlayer::getInstance()->knifeHand->isVisible();
		 WoodenBowHandState = CPlayer::getInstance()->WoodenBowHand->isVisible();
		 WoodenBowHandFireState = CPlayer::getInstance()->WoodenBowHandFire->isVisible();
		 TorchHandState = CPlayer::getInstance()->TorchHand->isVisible();
	}

	if (Input::getKey('F'))
	{ 
		saveOnce = true;
		hideAllHand();

		CPlateForm::getInstance()->select2DSpace();
		glEnable(GL_TEXTURE_2D);
		glEnable(GL_BLEND);
		glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
		glBindTexture(GL_TEXTURE_2D, timeHand->getTextureID());
		glBegin(GL_QUADS);
		glTexCoord2f(0, 0);	glVertex3f(0, 800, 1);
		glTexCoord2f(1, 0);	glVertex3f(750, 800, 1);
		glTexCoord2f(1, 1); glVertex3f(750, 500, 1);
		glTexCoord2f(0, 1); glVertex3f(0, 500, 1);
		glEnd();
		glDisable(GL_TEXTURE_2D);
		glDisable(GL_BLEND);

		info->setString("-时间:%d:%d:%d", time.wHour, time.wMinute, time.wSecond);
		info->setPosition(375, 610 + 0, 1);
		info->draw();

		info->setString("饱食度:%d", CPlayer::getInstance()->getHungr());
		info->setPosition(375, 610 + 17, 1);
		info->draw();

		info->setString("血量:%d", CPlayer::getInstance()->getHp());
		info->setPosition(375, 610 + 34, 1);
		info->draw();

		info->setString("生存时间:%d分钟", CPlayer::getInstance()->getSurivalTime());
		info->setPosition(375, 610 + 51, 1);
		info->draw();

		CPlateForm::getInstance()->select3DSpace();
	}
	else
	{
		CPlayer::getInstance()->knifeHand->setVisible(knifeHandState);
		CPlayer::getInstance()->axeHand->setVisible(axeHandState);
		CPlayer::getInstance()->WoodenBowHand->setVisible(WoodenBowHandState);
		CPlayer::getInstance()->WoodenBowHandFire->setVisible(WoodenBowHandFireState);
		CPlayer::getInstance()->TorchHand->setVisible(TorchHandState);
	}
}

void mySelf::hideAllHand()
{
	CPlayer::getInstance()->knifeHand->setVisible(false);
	CPlayer::getInstance()->axeHand->setVisible(false);
	CPlayer::getInstance()->WoodenBowHand->setVisible(false);
	CPlayer::getInstance()->WoodenBowHandFire->setVisible(false);
	CPlayer::getInstance()->TorchHand->setVisible(false);
}


void mySelf::Restart(U3D::CUI*ui)
{
	CPlayer::getInstance()->InitPlayer();
	U3D::CResouceManage::getInstance()->allResClear();
}


void mySelf::Quit(U3D::CUI *ui)
{
	if (MessageBox(CPlateForm::getInstance()->getHwnd(), L"要退出游戏吗?", L"温馨提示", MB_OKCANCEL | MB_ICONQUESTION) == IDOK)
	{
		PostMessage(CPlateForm::getInstance()->getHwnd(), WM_CLOSE, NULL, NULL);
	}
}

void mySelf::backTitleScene(U3D::CUI*ui)
{
	U3D::ChangeScene(CTitleScene);
}



mySelf::~mySelf()
{
}

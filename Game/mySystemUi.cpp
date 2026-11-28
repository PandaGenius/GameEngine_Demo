#include "stdafx.h"


mySystemUi*mySystemUi::instance=NULL;


mySystemUi::mySystemUi()
{
}


mySystemUi*mySystemUi::getInstance()
{
	if (instance == NULL)
		instance = new mySystemUi;
	
	return instance;
}


void mySystemUi::SystemUiInit()
{
	//900, 720
	PosIndex[SETTING_BUTTON] = Vector3D(1180, 900, 1);
	PosIndex[EQUATION_BUTTON] = Vector3D(1180, 800, 1);
	PosIndex[SETTING_COLSE_BUTTON] = Vector3D(810,150, 1);
	PosIndex[EQUATION_COLSE_BUTTON] = Vector3D(1060, 150, 1);
	PosIndex[BACKMEUN_BUTTON] = Vector3D(640, 380, 1);
	PosIndex[SAVE_BUTTON] = Vector3D(640, 480, 1);
	PosIndex[QUIT_BUTTON] = Vector3D(640, 580, 1);


	U3D::Button*aaa2 = new U3D::Button("res/UI/设置.png");
	aaa2->setPosition(PosIndex[SETTING_BUTTON]);
	aaa2->addEventListener(U3D::Event::MOUSE_UP, U3D::event_selector(&mySystemUi::settingOpen));
	aaa2->setUI_Width_Height(130, 90);
	uiTree["设置打开按钮"].push_back(aaa2);

	U3D::Button*aaa = new U3D::Button("res/UI/帮助.png");
	aaa->setPosition(PosIndex[EQUATION_BUTTON]);
	aaa->addEventListener(U3D::Event::MOUSE_UP, U3D::event_selector(&mySystemUi::EquationOpen));
	aaa->setUI_Width_Height(130, 90);
 	uiTree["合成打开按钮"].push_back(aaa);
	
	U3D::Button* ccc = new U3D::Button("res/UI/X0.png", "res/UI/X1.png","res/UI/X1.png");
	ccc->setPosition(PosIndex[SETTING_COLSE_BUTTON]);
	ccc->addEventListener(U3D::Event::MOUSE_UP, U3D::event_selector(&mySystemUi::settingClose));
	ccc->setUI_Width_Height(30,30);
	uiTree["设置关闭按钮"].push_back(ccc);

	U3D::Button*bbb = new U3D::Button("res/UI/X0.png","res/UI/X1.png","res/UI/X1.png");
	bbb->setPosition(PosIndex[EQUATION_COLSE_BUTTON]);
	bbb->addEventListener(U3D::Event::MOUSE_UP, U3D::event_selector(&mySystemUi::EquationClose));
	bbb->setUI_Width_Height(30, 30);
	uiTree["合成关闭按钮"].push_back(bbb);

	U3D::Button*menu = new U3D::Button("res/UI/回主菜单0.png", "res/UI/回主菜单1.png", "res/UI/回主菜单1.png");
	menu->setPosition(PosIndex[BACKMEUN_BUTTON]);
	menu->addEventListener(U3D::Event::MOUSE_UP, U3D::event_selector(&mySystemUi::backMenu));
	uiTree["回主菜单"].push_back(menu);
	
	U3D::Button*save = new U3D::Button("res/UI/保存游戏0.png", "res/UI/保存游戏1.png", "res/UI/保存游戏1.png");
	save->setPosition(PosIndex[SAVE_BUTTON]);
	save->addEventListener(U3D::Event::MOUSE_UP, U3D::event_selector(&mySystemUi::save));
	uiTree["保存游戏"].push_back(save);
	
	U3D::Button*quit = new U3D::Button("res/UI/退出游戏0.png", "res/UI/退出游戏1.png", "res/UI/退出游戏1.png");
	quit->setPosition(PosIndex[QUIT_BUTTON]);
	quit->addEventListener(U3D::Event::MOUSE_UP, U3D::event_selector(&mySystemUi::quit));
	uiTree["退出游戏"].push_back(quit);

	for (int i = 0;i < 2;++i)
	{
		if (i == 0)
		{
			U3D::Button*riyr = new U3D::Button("res/UI/在白天.png");
			riyr->setPosition(80, 80, 1);
			riyr->addEventListener(U3D::Event::MOUSE_UP, U3D::event_selector(&mySystemUi::riye));
			uiTree["日夜"].push_back(riyr);
		}
		else if (i == 1)
		{
			U3D::Button*riyr = new U3D::Button("res/UI/在晚上.png");
			riyr->setPosition(80, 80, 1);
			riyr->addEventListener(U3D::Event::MOUSE_UP, U3D::event_selector(&mySystemUi::riye));
			uiTree["日夜"].push_back(riyr);
		}
	}

}


void mySystemUi::draw()
{	
	uiTree["合成打开按钮"].front()->draw();
	uiTree["设置打开按钮"].front()->draw();
	

	if (isOpenSetting)
	{
		CEffects::getInstance()->displayBoard(640, 480, 400, 720, CEffects::getInstance()->getTexTree()["设置背景"].front()->getTextureID());
		uiTree["设置关闭按钮"].front()->draw();
		uiTree["回主菜单"].front()->draw();
		uiTree["保存游戏"].front()->draw();
		uiTree["退出游戏"].front()->draw();
	}
	if (isOpenEquation)
	{
		CEffects::getInstance()->displayBoard(640,480,900,720, CEffects::getInstance()->getTexTree()["合成公式"].front()->getTextureID());
		uiTree["合成关闭按钮"].front()->draw();
	}

	if (CPlateForm::getInstance()->getEnvironment() == DAYTIME)
	{
		uiTree["日夜"].front()->draw();
	}
	else if (CPlateForm::getInstance()->getEnvironment() == NIGHT)
	{
		uiTree["日夜"].back()->draw();
	}

}

void mySystemUi::MsgProc(HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam)
{
	uiTree["合成打开按钮"].front()->MsgProc(hWnd,uMsg,wParam,lParam);
	uiTree["设置打开按钮"].front()->MsgProc(hWnd, uMsg, wParam, lParam);

	
	if (isOpenSetting)
	{ 
		uiTree["设置关闭按钮"].front()->MsgProc(hWnd,uMsg,wParam,lParam);
		uiTree["回主菜单"].front()->MsgProc(hWnd, uMsg, wParam, lParam);
		uiTree["保存游戏"].front()->MsgProc(hWnd, uMsg, wParam, lParam);
		uiTree["退出游戏"].front()->MsgProc(hWnd, uMsg, wParam, lParam);
	}
	if (isOpenEquation)
	{
		uiTree["合成关闭按钮"].front()->MsgProc(hWnd, uMsg, wParam, lParam);
	}

	if (CPlateForm::getInstance()->getEnvironment() == DAYTIME)
	{
		uiTree["日夜"].front()->MsgProc(hWnd, uMsg, wParam, lParam);
	}
	else if (CPlateForm::getInstance()->getEnvironment() == NIGHT)
	{
		uiTree["日夜"].back()->MsgProc(hWnd, uMsg, wParam, lParam);
	}
}


void mySystemUi::settingOpen(U3D::CUI*ui)
{
	mySystemUi::getInstance()->setSettingState(true);
}

void mySystemUi::EquationOpen(U3D::CUI*ui)
{
	mySystemUi::getInstance()->setEquationState(true);
}


void mySystemUi::settingClose(U3D::CUI*ui)
{
	mySystemUi::getInstance()->setSettingState(false);
}


void mySystemUi::EquationClose(U3D::CUI*ui)
{
	mySystemUi::getInstance()->setEquationState(false);
}

void mySystemUi::backMenu(U3D::CUI* ui)
{
	U3D::ChangeScene(CTitleScene);
}

void mySystemUi::save(U3D::CUI*ui)
{
	U3D::CSceneManage::getInstance()->getCurrentScene()->UserSaveData();
}

void mySystemUi::quit(U3D::CUI*ui)
{
	if (MessageBox(CPlateForm::getInstance()->getHwnd(), L"要退出游戏吗?", L"温馨提示", MB_OKCANCEL | MB_ICONQUESTION) == IDOK)
	{
		PostMessage(CPlateForm::getInstance()->getHwnd(), WM_CLOSE, NULL, NULL);
	}
}

void mySystemUi::riye(U3D::CUI*ui)
{
	ENVIRONMENT tran = CPlateForm::getInstance()->getEnvironment()==DAYTIME?NIGHT :DAYTIME;
	CPlateForm::getInstance()->setEnvironment(tran);
}


mySystemUi::~mySystemUi()
{
	map<string,list<U3D::Button*>>::iterator deIter;
	for (deIter = uiTree.begin();deIter != uiTree.end();deIter++)
	{
		list<U3D::Button*>_deList= deIter->second;
		_deList.clear();
	}
	uiTree.clear();
}

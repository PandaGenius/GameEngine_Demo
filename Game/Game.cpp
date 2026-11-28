// Game.cpp : 定义应用程序的入口点。
//
#include "stdafx.h"

int APIENTRY wWinMain(_In_ HINSTANCE hInstance,
	_In_opt_ HINSTANCE hPrevInstance,
	_In_ LPWSTR    lpCmdLine,
	_In_ int       nCmdShow)
{
	srand(time(0));
	CPlateForm::setWindowSize(0, 0, _WINDOW_WID_, _WINDOW_HEI_);
	CPlateForm::getInstance();

	CraftPool::getInstance()->init();
	StarPool::getInstance()->init();
	
	U3D::ChangeScene(CTitleScene);
	CPlateForm::getInstance()->run();


	CraftPool::getInstance()->~CraftPool();
	//StarPool::getInstance()->~StarPool();
}


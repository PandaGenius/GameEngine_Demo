#include "stdafx.h"

static float X = 400;
static float transX = 10;


CTitleScene::CTitleScene()
{
	labi = new CPlayer();
	
	labi->setPosition(400, 300);
	//objectList.push_back(labi);
	addObject(labi, 1);
}

void CTitleScene::update()
{
	static int num = 0;
	if (++num%100==0)
	{
		CSceneManage::getInstance()->changeScene(new CMainScene);
	}
}

CTitleScene::~CTitleScene()
{}
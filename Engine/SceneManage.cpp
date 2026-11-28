#include "Engine.h"

namespace U2D
{
	CSceneManage *CSceneManage::instance = NULL;
	CSceneManage::CSceneManage()
	{
		scene = NULL;
		new_scene = NULL;

	}

	CSceneManage* CSceneManage::getInstance()
	{
		if (instance == NULL)
		{
			instance = new CSceneManage;
		}
		return instance;
	}

	void CSceneManage::run()
	{
		if (scene != NULL)
		{
			scene->_draw();
			//场景不切换时更新逻辑
			if (new_scene == scene)
			{
				if (CPlateForm::getInstance()->getGameMode()!=EDITMODE)//
				{
					scene->_update();
				}
				Input::flush();
			}
		}

		//场景切换
		if (new_scene != scene)
		{
			if (scene != NULL)
			{
				if (fade() == false)
				{
					delete scene;
					scene = new_scene;
				}
			}
		}
	}

	void CSceneManage::pause()
	{
		if (scene != NULL)
		{
			scene->_draw();
		}
		if (new_scene != scene)
		{
			new_scene->_draw();
		}
	}

	void CSceneManage::MsgProc(HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam)
	{
		//场景切换时不触发消息
		if (new_scene != scene)
			return;

		if (scene != NULL)
		{
			Input::msgProc(hWnd, uMsg, wParam, lParam);
			scene->MsgProc(hWnd, uMsg, wParam, lParam);

		}

	}

	CScene *CSceneManage::getCurrentScene()
	{
		return scene;
	}

	void CSceneManage::changeScene(CScene *scene, char*txtName)
	{
		new_scene = scene;
		new_scene->dataLoad(txtName);
	}

	bool CSceneManage::fade()
	{
		static int alpha1 = 255;
		static int alpha2 = 0;

		if (alpha2 > 255)
		{
			alpha1 = 0;
			alpha2 = 255;
		}

		if (new_scene != NULL)
		{
			new_scene->setAlpha(alpha2);
			new_scene->_draw();
		}
		if (scene != NULL)
			scene->setAlpha(alpha1);

		if (alpha2 == 255)
		{
			alpha1 = 255;
			alpha2 = 0;
			return false;
		}

		alpha1 -= 2;
		alpha2 += 2;

		return true;
	}


	CSceneManage::~CSceneManage(void)
	{
	}

}
#include "Engine.h"

namespace RadialBlur { void beginPass(); }
namespace RadialBlur { void endPass(); }
namespace RadialBlur { void showPassTexture(); }

namespace U3D
{
	CSceneManage *CSceneManage::instance = NULL;
	CSceneManage::CSceneManage()
	{
		scene	 =NULL;
		new_scene=NULL;
	}

	CSceneManage* CSceneManage::getInstance()
	{
		if (instance == NULL)
		{
			instance = new CSceneManage;
		}
		return instance;
	}

	void CSceneManage::run(float deltaTime)
	{
		if (scene != NULL)
		{
			if (scene->sceneUseSpeedEffect)			//使用加速效果
			{
				RadialBlur::beginPass();
				scene->_draw(deltaTime);
				RadialBlur::endPass();
			}
			else if (!scene->sceneUseSpeedEffect)		 //不使用加速效果
			{
				scene->_draw(deltaTime);
			}
			if (new_scene==scene)
			{
				if (CPlateForm::getInstance()->getGameMode() != EDITMODE)//编辑模式不更新
				{
					scene->_update();
				}
			}
		}

		//场景切换
		if (new_scene != scene)
		{
			//结束切换效果
			//if (fade() == false)
			{
				if (scene != NULL)
					delete scene;

				scene = new_scene;
			}
		}

}

	void CSceneManage::drawDebug()
	{
		if(scene==new_scene)
			scene->_drawDebug();
	}

	void CSceneManage::draw2D()
	{ 
		if (scene == new_scene)
			scene->_draw2D();
	}

	void CSceneManage::pause(float deltaTime)
	{
		if (scene != NULL)
		{
			scene->_draw(deltaTime);
		}
		if (new_scene != scene)
		{
			new_scene->_draw(deltaTime);
		}
	}
	 
	void CSceneManage::MsgProc(HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam)
	{
		//场景切换时不触发消息
		if (new_scene != scene)
			return;

		if (scene != NULL)
		{
			
			scene->MsgProc(hWnd, uMsg, wParam, lParam);
			Input::msgProc(hWnd, uMsg, wParam, lParam);

			//mySelf::getInstance()->MsgProc(hWnd, uMsg, wParam, lParam);
			if (CPlateForm::getInstance()->getGameMode()==EDITMODE)
				U3D::CEngineButton::getInstance()->MsgProc(hWnd, uMsg, wParam, lParam);
			
		}

	}

	void CSceneManage::my2DMsgProc(HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam)
	{
		if (new_scene != scene)
			return;

		if (scene != NULL)
		{
			scene->_my2DMsgProc(hWnd, uMsg, wParam, lParam);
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
		static int alpha1 = 255;	//alpha1:old_scene_alpha;
		static int alpha2 = 0;		//alpha2:new_scene_alpha;

		if (alpha2 > 255)
		{
			alpha1 = 0;
			alpha2 = 255;
		}

		if (new_scene != NULL)
		{
			new_scene->setAlpha(alpha2);
			new_scene->_draw(0.02);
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
		if (scene != NULL)
		{
			delete scene;
			scene = NULL;
		}
	}

}

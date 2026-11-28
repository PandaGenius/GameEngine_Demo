#pragma once


namespace U2D
{
#define ChangeScene(scene) CSceneManage::getInstance()->changeScene(new scene,#scene)
	class CSceneManage
	{
	private:
		CScene *scene; //当前场景
		CScene *new_scene; //新场景
		CSceneManage();
		static CSceneManage *instance;
	public:
		static CSceneManage* getInstance();
		CScene *getCurrentScene();
		bool fade();	//场景切换特效
		void run();		//运行
		void pause();	//暂停
		void MsgProc(HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam); //消息
		void changeScene(CScene *scene, char*txtName); //改变场景
		~CSceneManage();
	};

}

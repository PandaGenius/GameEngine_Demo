#pragma once


namespace U3D
{
#define ChangeScene(scene) CSceneManage::getInstance()->changeScene(new scene,#scene)
	class CSceneManage
	{
	private:
		char SceneName[256];
		CScene *scene; //当前场景
		CScene *new_scene; //新场景
		CSceneManage();
		static CSceneManage *instance;

	public:
		static CSceneManage* getInstance();
		CScene *getCurrentScene();
		bool fade();	//场景切换特效
		void run(float deltaTime);		//运行
		void drawDebug();
		void draw2D();
		
		void pause(float deltaTime);	//暂停
		void MsgProc(HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam); //消息
		void my2DMsgProc(HWND hWnd = NULL, UINT uMsg = NULL, WPARAM wParam = NULL, LPARAM lParam = NULL);
		void changeScene(CScene *scene, char*txtName); //改变场景
		void setSceneName(char *name) { strcpy(SceneName, name); }
		char *getSceneName() { return SceneName; }
		~CSceneManage();
	};

}


#pragma once


//加到场景管理类上去//#define ChangeScene(scene) CSceneManage::getInstance()->changeScene(new scene,#scene)


namespace U3D
{
class CScene :public CNode, public CobjectManage,public CUI_Manage
	{
	protected:
		char UserFilePath[256];
		char EngineFielPath[256];
		char Command[256];
		char command1[256];
		char command2[256];
		char command3[256];
		char command4[256];
		
	public:
		bool sceneUseSpeedEffect = false;
		void _update();				//更新自己和子类
		void _draw(float deltaTime);				//调用objectManage类的draw
		void _drawDebug();//画2D的调试内容1、
		virtual void _draw2D();//专画玩家信息和标题场景
		virtual void _my2DMsgProc(HWND hWnd = NULL, UINT uMsg = NULL, WPARAM wParam = NULL, LPARAM lParam = NULL);
		void dataLoad(char *txtName);
		void UserSaveData();
		void EngineSave();


		void setCommand(char *command);
		void setCommand1(char *command1);
		void setCommand2(char *command2);
		void setCommand3(char *command3);
		void setCommand4(char *command4);
		char *getCommand();
		char *getCommand1();
		char *getCommand2();
		char *getCommand3();
		char *getCommand4();
		void destroyCommand();
		void destroyCommand1();
		void destroyCommand2();
		void destroyCommand3();
		void destroyCommand4();


		virtual void update() {}	 //更新
		CScene();
		virtual~CScene();
	};
}
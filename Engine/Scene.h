#pragma once


namespace U2D {
	class CScene :public CNode, public CobjectManage, public CUI_Manage
	{
	protected:
		char filePath[256];
		CUI_Label *tishi;
		CUI_Label *PosInfo;
		CUI_Label *CurrentMode;
		CUI_Label *FPS;
	public:
		void _update();				//更新自己和子类
		void _draw();				//调用objectManage类的draw
		virtual void update() {}	 //更新
		void dataLoad(char *txtName);
		CScene();
		~CScene();
	};
}
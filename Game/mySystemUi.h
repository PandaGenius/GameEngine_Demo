#pragma once

//每个UI必须设置关闭按钮，通过回调函数让这个图像不显示

enum 
{
	SETTING_BUTTON,							//设置打开
	EQUATION_BUTTON,						//合成公式打开
	SETTING_COLSE_BUTTON,					//设置关闭
	EQUATION_COLSE_BUTTON,					//合成公式关闭
	
	BACKMEUN_BUTTON,
	SAVE_BUTTON,
	QUIT_BUTTON
};

class mySystemUi
{
	map <string, list<U3D::Button*>>uiTree;

	bool isOpenSetting = false;						//是否打开设置？
	bool isOpenEquation = false;					//是否打开合成公式？

	Vector3D PosIndex[7];
	static mySystemUi*instance;

public:
	void draw();
	void MsgProc(HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam);

	void SystemUiInit();


	void settingOpen(U3D::CUI*);
	void settingClose(U3D::CUI*);
	void EquationOpen(U3D::CUI*);
	void EquationClose(U3D::CUI*);
	void backMenu(U3D::CUI*);
	void save(U3D::CUI*);
	void quit(U3D::CUI*);
	void riye(U3D::CUI*);

	bool getIsOpenSetting() { return isOpenSetting;}
	bool getIsOpenEquation(){ return isOpenEquation; }
	void setSettingState(bool s) { isOpenSetting = s;}
	void setEquationState(bool e) { isOpenEquation=e;}

	static mySystemUi*getInstance();
	mySystemUi();
	~mySystemUi();
};


#pragma once

#define _WINDOW_WID_ 1280.0f
#define _WINDOW_HEI_ 960.0f


enum ENVIRONMENT	//环境:白天和晚上
{
	DAYTIME,
	NIGHT
};

enum GameMode		//游戏模式:
{
	TIELEMODE,
	IN_SPACE,		//在宇宙里
	FALLING,		//落下
	PLAYING,		//在玩
	EDITMODE,		//编辑模式
	FLY,			//飞走(后面会是END)
	DEAD,			//死亡
	END				//结束(胜利以后的)
};


class CPlateForm
{
private:
	U3D::CUI_Label *label;
	GameMode gameMode;
	ENVIRONMENT currentEnvironment=DAYTIME;	  //当前环境默认是白天
private:
	int AxisMode = 1;				//轴模式 拖动：1 缩放：3 旋转：3
	int objNumber = 0; 

private:
	const int FPS =120;		//FPS每一秒60帧
	HINSTANCE hInst;		// 当前实例
	HGLRC     hRC; 			// 窗口着色描述表句柄
	HDC       hDC;			// OpenGL渲染描述表句柄
	HWND      hWnd;			// 保存我们的窗口句柄
	MSG		  msg;			//消息
	static wchar_t IcoName;	//Icona名字
	static bool isPause;    //游戏暂停
	static int windows_width;
	static int windows_height;
	static int window_x;
	static int window_y;
	bool isAutoSort = false;
	static bool isDebug;
	static bool _mouseIsDown;
	bool g_fVBOSupported = false;//是否支持顶点缓存 
	static CPlateForm*Instance;

public:
	CAudio4Bass m_Audio;
	int m_MusicIndex;
	static Vector2 mousePos;
	static Vector2 oldMousePos;
	static Vector2	offset;
	freeCamera *godCamera;
	
	///////////Other/////////////////////////////////////////////////////////////
	void  run();
	float updateTime();												//时间差:秒
	void initObjNum() { objNumber = 0; }
	void Resume() { isPause = false; }	//恢复
	void Pause() { isPause = true; }	//暂停
	void InitGeometry();
	GLvoid ReSizeGLScene(GLsizei width, GLsizei height);
	GLboolean InitGL(GLvoid);
	GLvoid KillGLWindow(GLvoid);
	GLvoid Render();
	ATOM MyRegisterClass();
	int getObjNumber() { return objNumber; }
	BOOL InitInstance();
	void OpenEditor();
	Vector3D CPlateForm::MouseTransfrom(int mouse_x, int mouse_y);
	bool IsExtensionSupported(char* szTargetExtension);
	static LRESULT CALLBACK WndProc(HWND hWnd, UINT message, WPARAM wParam, LPARAM lParam);

	///////////////Set/////////////////////////////////////////////////////////
	static void setIco(wchar_t ico) { IcoName = ico; }
	static void setWindowSize(int x, int y, int wid, int hei);
	void setGameMode(GameMode mode);
	void setObjNumber(int n) { this->objNumber = n; }
	void setAutoSort(bool autoSort);
	void setAxisMode(int Axis);
	void setEnvironment(ENVIRONMENT V){this->currentEnvironment=V;}

	///////////////Get///////////////////////////////////////////////////////////
	static CPlateForm *getInstance();
	float getFPS();
	HDC getHdc() { return hDC; }
	HWND getHwnd() { return hWnd; }
	UINT Get_win_width() { return windows_width; }
	UINT Get_win_height() { return windows_height; }
	bool getIsDebugMode();
	bool getAutoSort();
	CAudio4Bass getAudioBass() { return m_Audio; }
	bool getMouseIsDown();
	bool getfVBOSupported() { return g_fVBOSupported; }
	int getAxisMode();
	GameMode getGameMode();
	ENVIRONMENT getEnvironment(){return currentEnvironment;}


	void select2DSpace();
	void select3DSpace();
	sColor selectDaytime();
	sColor selectNight();
	CPlateForm();
	~CPlateForm();
};

#pragma once

enum InputEvent//输入消息的事件
{
	None,
	MouseDown,
	Mouseing,
	MouseUp,
	WheelScroll,
	KeyDown,
	Keying,
	KeyUp,
	MouseMove
};

class InputBase
{
protected:
	InputEvent _event;
	int _code;
public:
	virtual void nextState() = 0;
	virtual LRESULT msgProc(HWND hWnd, UINT msg, WPARAM wParam, LPARAM lParam) = 0;
};


class KeyInput :public InputBase
{
public:
	KeyInput(int code);

	void nextState();

	LRESULT msgProc(HWND hWnd, UINT msg, WPARAM wParam, LPARAM lParam);

	bool getKey()
	{
		return _event == Keying;
	}

	bool getKeyDown()
	{
		return _event == KeyDown;
	}

	bool getKeyUp()
	{
		return _event == KeyUp;
	}
};

struct MouseData
{
	short scroll;			//滚动码
	POINT delta;			//鼠标根据上一个点的偏移值
	POINT mousePos;			//现在的点
};

enum MouseCode
{
	LButton,
	MButton,
	RButton,
	Wheel,
	Moving
};

class MouseInput :public InputBase
{
private:
	short scroll;
	POINT ptLast;
	POINT pt;

public:
	MouseInput(MouseCode code);
	void nextState();
	LRESULT msgProc(HWND hWnd, UINT msg, WPARAM wParam, LPARAM lParam);

	bool getMouse(MouseData * mouseData = NULL);
	bool getMouseMove(MouseData * mouseData = NULL);
	bool getMouseDown(MouseData * mouseData = NULL);
	bool getMouseUp(MouseData * mouseData = NULL);
	bool getMouseWheel(MouseData * mouseData = NULL);

};


class Input//管理类
{
private:
	static map<string, InputBase*> inputList;
public:
	static LRESULT msgProc(HWND hWnd, UINT msg, WPARAM wParam, LPARAM lParam);
	static void flush();

	static bool getKey(int keyCode);
	static bool getKeyDown(int keyCode);
	static bool getKeyUp(int keyCode);

	static bool getMouse(MouseCode mouseCode, MouseData * mouseData = NULL);
	static bool getMouseDown(MouseCode mouseCode, MouseData * mouseData = NULL);
	static bool getMouseUp(MouseCode mouseCode, MouseData * mouseData = NULL);
	static bool getMouseWheel(MouseData * mouseData = NULL);
	static bool getMouseMove(MouseData * mouseData = NULL);
};

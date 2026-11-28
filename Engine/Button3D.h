#pragma once

namespace U3D
{
	class Button :public CUI
	{
		bool m_bPressed;//鼠标按着
		bool m_bMouseIn;//鼠标在范围里
		GLPolygon goly;//按钮的形状
		CCTexture *normalTexture;//一般(没有按)状态下的图片
		CCTexture *mouseInTexture;//进入按钮的范围
		CCTexture *pressTexture;//按着按钮
		CCTexture *currentTexture;//当前状态

	public:
		Button();
		Button(Vector2 point[4]);
		Button(char *normalImage);
		Button(char *normalImage, char *pressImage);
		Button(char *normalImage, char *mouseInImage, char *pressImage);
		
		void draw();
		bool MsgProc(HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam);
		bool getIsInside(){return m_bMouseIn;}
			
		~Button();
	};

}
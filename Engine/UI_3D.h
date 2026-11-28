#pragma 
#include "UI_Manage3D.h"


namespace U3D
{
	struct Event
	{
		enum TYPE
		{
			MOUSE_IN,
			MOUSE_UP,
		}type;
		event_selector listener_event; //事件监听
	};

	class CUI :public CNode
	{
		friend class CUI_Manage;

	protected:
		float width;
		float height;
		int ratioMode = 0;//比例模式0：默认用图片的宽高 1：自己的宽高
		float ratio = 1;//图像的大小比例：默认是1倍(原始大小)
		CPicture texture;
		char name[50];
		Vector2 cornerPoint[4];  //拐角的点
		void sendEvent(Event::TYPE e);//分发消息
		vector<Event> event_list; //事件监听列表

		int inRow = 0;  //这个UI在第几行
		int inCol = 0;	//这个UI在第几列
	
	public:
		CUI();
		void addEventListener(Event::TYPE e, event_selector fun_event);
		virtual void draw() {};
		virtual bool MsgProc(HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam) { return false; }
		
		
		//Get////////////////////////////////////////////////////////////////////////
		char *getName() { return this->name; }
		float getUiwidth();
		float getUiHeight();
		void setTexRatioMode(int mode) { this->ratioMode = mode; }
		float getRatio() { return ratio; }
		int  InWhereRow() { return inRow;}
		int InWhereCol() { return inCol;}

		//Set/////////////////////////////////////////////////////////////////
		void setName(const char *name) { strcpy(this->name, name); }
		int  getTexRatioMode() { return ratioMode; }
		void setRatio(float r) { this->ratio = r; }
		void setUI_Width_Height(float wid, float hei);
		void in_Row(int row) { inRow = row;}
		void in_Col(int col) { inCol = col;}


		virtual ~CUI();
	};
}
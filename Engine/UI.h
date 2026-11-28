#pragma once

#include "UI_Manage.h"


namespace U2D
{
	struct Event
	{
		enum TYPE
		{
			MOUSE_UP,
		}type;
		event_selector listener_event; //事件监听
	};



	class CUI :public CNode
	{
		friend class CTitleScene;
		friend class CUI_Manage;

	protected:
		CPicture texture;
		char name[50];

		Vector2 cornerPoint[4];
		list<Event> event_list; //事件监听列表
		void sendEvent(Event::TYPE e);//分发消息

	public:
		CUI();
		void setName(char *name) { strcpy(this->name, name); }
		char *getName() { return this->name; }
		virtual void draw() {};
		virtual void drawDebug() {};
		void addEventListener(Event::TYPE e, event_selector fun_event);
		virtual bool MsgProc(HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam) { return false; }
		virtual ~CUI();
	};
}
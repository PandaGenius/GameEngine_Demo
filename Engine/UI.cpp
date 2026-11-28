#include "Engine.h"


namespace U2D
{
	CUI::CUI()
	{
		memset(name, 0, 50);
		memset(cornerPoint, 0, sizeof(Vector2) * 4);
	}

	void CUI::addEventListener(Event::TYPE e, event_selector fun_event)
	{
		Event eve;
		eve.type = e;
		eve.listener_event = fun_event;
		event_list.push_back(eve);
	}

	void CUI::sendEvent(Event::TYPE e)
	{
		list<Event>::iterator iter;
		for (iter = event_list.begin(); iter != event_list.end(); iter++)
		{
			if (iter->type == e)//如果发来的消息和我们想要的消息一致就执行回调函数，比如传入的消息是mouse_down,我们传入的(也就是我们想要的状态)也为down，这个时候就会执行这个回调函数里面的内容
			{
				if (parent == NULL)
					(this->*(iter->listener_event))(this);
				else
					(parent->*(iter->listener_event))(this);
			}
		}
	}

	CUI::~CUI()
	{
	}
}
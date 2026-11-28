#include "Engine.h"

namespace U2D
{
	CNode::CNode()
	{
		scale = Vector2(1.0, 1.0);
		anchor = Vector2(0.5, 0.5);
		pos = Vector2(0, 0);
		visible = true;
		flip = false;
		angle = 0;

		if (CPlateForm::getInstance()->getAutoSort() == true)
			auto_sort = true;
		else
			auto_sort = false;
	}



	COLLIDER::COLLIDER(CAnimateEx *animEx, collider_selector fun_enter, collider_selector fun_exit)
	{
		this->animEx = animEx;
		listener_enter = fun_enter;
		listener_exit = fun_exit;

		lastAabbNum = 0;
		nowAabbNum = 0;
		hitQueueNum = 0;
	}


	void COLLIDER::GenerateHitQueue()
	{
		if (lastAabbNum > nowAabbNum)
		{
			hitQueueNum = lastAabbNum;
			for (int i = 0; i < hitQueueNum; i++)
			{
				hitQueue[i].hitIndex = lastAabb[i].hitIndex;
				hitQueue[i].lastIn = true;
				if (i < nowAabbNum)
					hitQueue[i].nowIn = true;
				else
					hitQueue[i].nowIn = false;
			}
		}
		else
		{
			hitQueueNum = nowAabbNum;
			for (int i = 0; i < hitQueueNum; i++)
			{
				hitQueue[i].hitIndex = nowAabb[i].hitIndex;
				hitQueue[i].nowIn = true;
				if (i < lastAabbNum)
					hitQueue[i].lastIn = true;
				else
					hitQueue[i].lastIn = false;
			}
		}
	}

}
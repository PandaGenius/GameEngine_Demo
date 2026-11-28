
#include "Engine.h"

namespace U2D {

	Cobject::Cobject()
	{
		isRelease = false;
		colliderEnable = false;
		memset(name, 0, 50);
		memset(cornerPoint, 0, sizeof(Vector2) * 4);

		//text_draw = new UILabel("", "宋体", 20);
		//text_draw->setBkMode(OPAQUE);
	}

	void Cobject::setCollider(int left, int top, int width, int height, collider_selector fun_enter, collider_selector fun_exit)
	{
		colliderEnable = true;
		collider_list.push_back(COLLIDER(NULL, fun_enter, fun_exit));
		cornerPoint[0] = Vector2(left, top);
		cornerPoint[1] = Vector2(left + width, top);
		cornerPoint[2] = Vector2(left + width, top + height);
		cornerPoint[3] = Vector2(left, top + height);
	}

	void Cobject::setCollider(CAnimateEx* animEx, collider_selector fun_enter, collider_selector fun_exit)
	{
		colliderEnable = true;
		collider_list.push_back(COLLIDER(animEx, fun_enter, fun_exit));
	}

	void Cobject::colliderWith(Cobject *other)
	{
		list<COLLIDER>::iterator iter_colA;//两个list
		list<COLLIDER>::iterator iter_colB;
		for (iter_colA = collider_list.begin(); iter_colA != collider_list.end(); iter_colA++)
		{
			for (iter_colB = other->collider_list.begin(); iter_colB != other->collider_list.end(); iter_colB++)
			{
				for (int i = 0; i < iter_colA->hitQueueNum; i++)
				{
					for (int j = 0; j < iter_colB->hitQueueNum; j++)
					{
						int id_a = iter_colA->hitQueue[i].hitIndex;
						int id_b = iter_colB->hitQueue[j].hitIndex;
						bool last_intersect = false;
						if (iter_colA->hitQueue[i].lastIn == true && iter_colB->hitQueue[j].lastIn == true)
						{
							if (COLLIDER::Intersects(iter_colA->lastAabb[i].hitRect, iter_colB->lastAabb[j].hitRect) == true)
							{
								last_intersect = true;
							}
						}
						bool intersect = false;
						if (this->isRelease == false && other->isRelease == false)
						{
							if (iter_colA->hitQueue[i].nowIn == true && iter_colB->hitQueue[j].nowIn == true)
							{
								if (COLLIDER::Intersects(iter_colA->nowAabb[i].hitRect, iter_colB->nowAabb[j].hitRect) == true)
								{
									intersect = true;
								}
							}
						}

						if (last_intersect == false && intersect == true)
						{
							if (iter_colA->listener_enter != NULL)
								(this->*(iter_colA->listener_enter))(id_a, other, id_b);

							if (iter_colB->listener_enter != NULL)
								(other->*(iter_colB->listener_enter))(id_b, this, id_a);
						}
						else if (last_intersect == true && intersect == false)
						{
							if (iter_colA->listener_exit != NULL)
								(this->*(iter_colA->listener_exit))(id_a, other, id_b);

							if (iter_colB->listener_exit != NULL)
								(other->*(iter_colB->listener_exit))(id_b, this, id_a);
						}
					}
				}
			}
		}
	}

	RECT Cobject::getAABB()
	{
		Vector2 ver[4];
		RECT dst = { 9999,9999,-9999,-9999 };
		for (int i = 0; i < 4; i++)
		{
			Vec2TransformCoord(ver[i], cornerPoint[i], world_matrix);
			if (dst.left > ver[i].x)
				dst.left = ver[i].x;
			if (dst.top > ver[i].y)
				dst.top = ver[i].y;
			if (dst.right < ver[i].x)
				dst.right = ver[i].x;
			if (dst.bottom < ver[i].y)
				dst.bottom = ver[i].y;
		}
		return dst;
	}


	void Cobject::addElement(CElement*elem)
	{
		if (elem != NULL)
		{
			elem->setParent(this);
			visible_elements.push_back(elem);
		}
	}

	void Cobject::addElement_Front(CElement*ele)
	{
		if (ele != NULL)
		{
			ele->setParent(this);
			visible_elements.push_front(ele);
		}
	}


	void Cobject::draw()
	{
		if (CPlateForm::getInstance()->getIsDebugMode())//开启了Debug就画碰撞框
		{
			list<COLLIDER>::iterator col_iter2;
			for (col_iter2 = collider_list.begin(); col_iter2 != collider_list.end(); col_iter2++)
			{
				for (int i = 0; i < col_iter2->nowAabbNum; i++)
				{
					RECT aabb = col_iter2->nowAabb[i].hitRect;
					Gizmo::drawRect(aabb, sColor(1, 0, 0, 1));
				}
			}
		}

		if (CPlateForm::getInstance()->getIsDebugMode())//开启了包围盒就开启包围盒
		{
			Gizmo::drawRect(getBoundBox(), sColor(0, 1, 0, 1));
		}


		if (visible == false)
			return;//如果不可见就不画了

		list<COLLIDER>::iterator col_iter;
		for (col_iter = collider_list.begin(); col_iter != collider_list.end(); col_iter++)
		{
			memcpy(col_iter->lastAabb, col_iter->nowAabb, sizeof(col_iter->nowAabb));
			col_iter->lastAabbNum = col_iter->nowAabbNum;
			col_iter->hitQueueNum = 0;
		}


		//计算从局部到全局的转换矩阵
		Matrix3 scaleMatrix;
		Matrix3 rotateMatrix;
		Matrix3 transMatrix;

		scaleMatrix.Scale(scale.x, scale.y);//放缩

		if (flip == true)//水平翻转
			scaleMatrix._11 *= -1;

		rotateMatrix.Rotate(angle);//旋转

		transMatrix.Translate(pos.x, pos.y);//平移
		local_matrix = scaleMatrix*rotateMatrix*transMatrix;
		if (parent == NULL)
		{
			world_color = local_color;
			world_matrix = local_matrix;
		}

		else
		{
			sColor col = parent->getWorldColor();
			world_color.r = local_color.r*col.r;
			world_color.g = local_color.g*col.g;
			world_color.b = local_color.b*col.b;
			world_color.a = local_color.a*col.a;
			world_matrix = local_matrix*parent->getWorldMatrix();
		}
		this;


		for (auto iter = visible_elements.begin(); iter != visible_elements.end(); iter++)
		{
			(*iter)->draw();
		}
		//生成碰撞数据
		for (col_iter = collider_list.begin(); col_iter != collider_list.end(); col_iter++)
		{
			if (col_iter->animEx != NULL)
			{
				col_iter->nowAabbNum = col_iter->animEx->getCollidesCount();
				for (int i = 0; i < col_iter->nowAabbNum; i++)
				{
					col_iter->nowAabb[i].hitIndex = i;
					col_iter->nowAabb[i].hitRect = col_iter->animEx->getCollidesAabb(i);
				}
			}
			else
			{
				col_iter->nowAabb[0].hitIndex = -1;
				col_iter->nowAabb[0].hitRect = getAABB();
				col_iter->nowAabbNum = 1;
			}

			//生成碰撞队列
			col_iter->GenerateHitQueue();
		}
	}

	//void CCObject::debug_draw()
	//{
	//	RECT box = getBoundBox();
	//	//绘制包围框
	//	rect_draw.draw(box, false, 0xff00ffff);
	//
	//	//绘制AABB
	//	list<Collider>::iterator col_iter;
	//	for (col_iter = collider_list.begin(); col_iter != collider_list.end(); col_iter++)
	//	{
	//		for (int i = 0; i < col_iter->nowAabbNum; i++)
	//		{
	//			RECT aabb = col_iter->nowAabb[i].hitRect;
	//			rect_draw.draw(aabb, false, 0xffffff00);
	//
	//			CPlatForm::getInstance()->getSprite()->Begin(D3DXSPRITE_ALPHABLEND);
	//			text_draw->setPosition((aabb.left + aabb.right)*0.5f - 5, (aabb.top + aabb.bottom)*0.5f - 8);
	//			text_draw->setTextColor(0, 0, 255);
	//			text_draw->setBkColor(255, 255, 0);
	//			text_draw->setString("%d", col_iter->nowAabb[i].hitIndex);
	//			text_draw->draw();
	//			CPlatForm::getInstance()->getSprite()->End();
	//		}
	//	}
	//
	//	//绘制参考点
	//	list<CElement*>::iterator iter;
	//	for (iter = visible_elements.begin(); iter != visible_elements.end(); iter++)
	//	{
	//		if (typeid(**iter) == typeid(CAnimateEx))
	//		{
	//			CAnimateEx* animEx = (CAnimateEx*)(*iter);
	//			for (int i = 0; i < animEx->getReferencePointCount(); i++)
	//			{
	//				D3DXVECTOR2 refPoint = animEx->getReferencePoint(i);
	//				circle_draw.draw(refPoint.x, refPoint.y, 16, false, 0xff00ff00);
	//
	//				CPlatForm::getInstance()->getSprite()->Begin(D3DXSPRITE_ALPHABLEND);
	//				text_draw->setPosition(refPoint.x - 5, refPoint.y - 8);
	//				text_draw->setTextColor(255, 0, 0);
	//				text_draw->setBkColor(0, 255, 0);
	//				text_draw->setString("%d", i + 1);
	//				text_draw->draw();
	//				CPlatForm::getInstance()->getSprite()->End();
	//			}
	//		}
	//	}
	//
	//	//绘制坐标轴
	//	D3DXVECTOR2 axis_pos = pos;
	//	D3DXVec2TransformCoord(&axis_pos, &axis_pos, &parent->getWorldMatrix());
	//	line_draw.draw(axis_pos, axis_pos + D3DXVECTOR2(1, 0) * 50, 0xffff0000);
	//	line_draw.draw(axis_pos, axis_pos + D3DXVECTOR2(0, 1) * 50, 0xff00ff00);
	//}
	////////////////////////////////////////////////////////////////////////////



	RECT Cobject::getBoundBox()
	{
		RECT dst = { 9999,9999,-9999,-9999 };
		list<CElement*>::iterator iter;
		for (iter = visible_elements.begin(); iter != visible_elements.end(); iter++)
		{
			RECT rc = (*iter)->getBoundBox();
			if (dst.left > rc.left)
				dst.left = rc.left;
			if (dst.top > rc.top)
				dst.top = rc.top;
			if (dst.right < rc.right)
				dst.right = rc.right;
			if (dst.bottom < rc.bottom)
				dst.bottom = rc.bottom;
		}
		return dst;
	}
	//////////////////////////////////////////////////////////////////////////

	Cobject::~Cobject()
	{
		list<CElement*>::iterator iter;
		for (iter = visible_elements.begin(); iter != visible_elements.end(); iter++)
		{
			delete *iter;
		}
		visible_elements.clear();
	}

}
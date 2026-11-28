#include "Engine.h"

namespace U2D
{
	CobjectManage::CobjectManage()
	{
	}

	bool CobjectManage::ZOrder_Op::operator()(Cobject*a, Cobject*b)
	{
		if (a->auto_sort == true && b->auto_sort == true)
		{
			if (a->getY() < b->getY())
				return true;						//只有返回真的时候两个物体之间的顺序才会交换，true是交换要满足的条件
		}
		else if (a->auto_sort == false && b->auto_sort == false)
		{
			if (a->zOrder < b->zOrder)
				return true;
		}
		else if (a->auto_sort == true && b->auto_sort == false)
		{
			if (a->getY() < b->zOrder)
				return true;
		}
		else if (a->auto_sort == false && b->auto_sort == true)
		{
			if (a->zOrder < b->getY())
				return true;
		}
		return false;
	}

	void CobjectManage::_update()
	{
		//if (first == false)//如果是第一个就把所有的对象都压进来
		//{
		//	for (auto iter= objectList.begin();iter != objectList.end();iter++)
		//	{
		//		Cobject*obj = *iter;
		//		RECT bound = obj->getBoundBox();

		//		HitBetter hitx1;			//|
		//		hitx1.obj = obj;			//|
		//		hitx1.e = bound.left;		//|
		//		hitx1.flag = 1;				//|
		//									//|
		//		HitBetter hitx2;			//|
		//		hitx2.obj = obj;			//|
		//		hitx2.e = bound.right;		//|
		//		hitx2.flag = 0;				//|分别保存一个对象的上下左右压进vector，直到所有对象全保存为止
		//									//|
		//		HitBetter hity1;			//|
		//		hity1.obj = obj;			//|
		//		hity1.e = bound.top;		//|
		//		hity1.flag = 1;				//|
		//									//|
		//		HitBetter hity2;			//|
		//		hity2.obj = obj;			//|
		//		hity2.e = bound.bottom;		//|
		//		hity2.flag = 1;				//|

		//		hitBetter_x.push_back(hitx1);
		//		hitBetter_x.push_back(hitx2);
		//		hitBetter_y.push_back(hity1);
		//		hitBetter_y.push_back(hity2);

		//		////插入排序
		//		//hitBetter_x[i].obj = obj;
		//		//hitBetter_x[i].e = bound.left;
		//		//hitBetter_x[i].flag = 1;

		//		////插入排序
		//		//hitBetter_x[j].obj = obj;
		//		//hitBetter_x[j].e = bound.right;
		//		//hitBetter_x[j].flag = 0;

		//		////插入排序
		//		//hitBetter_y[i].obj = obj;
		//		//hitBetter_y[i].e = bound.top;
		//		//hitBetter_y[i].flag = 1;

		//		////插入排序
		//		//hitBetter_y[i].obj = obj;
		//		//hitBetter_y[i].e = bound.bottom;
		//		//hitBetter_y[i].flag = 1;
		//	}
		//}
		//
		//sort(hitBetter_x.begin(), hitBetter_x.end(), SortFunc);//把刚刚压入的所有对象进行X，Y排序,小的在前面
		//sort(hitBetter_y.begin(), hitBetter_y.end(), SortFunc);


		//	for (int i = 0;i < hitBetter_x.size();i++)//不可能碰撞的就不进链表
		//	{
		//		if (hitBetter_x[i].flag == 0)
		//		{
		//			alive_list.push_back((hitBetter_x[i]));
		//		}
		//		else
		//		{
		//			for (int j = 0; j < alive_list.size(); j++)
		//			{
		//				if (hitBetter_x[i].obj == alive_list[j].obj)
		//				{
		//					alive_list.erase(alive_list.begin() + j);
		//				}
		//				else
		//				{
		//					//碰撞
		//					if (hitBetter_x[i].obj->getColliderEnable()==false||hitBetter_x[i].obj->isVisible()== false)
		//					continue;

		//					hitBetter_x[i].obj->hit++;
		//				}
		//			}
		//		}

		//	}

		//for (int i = 0; i < hitBetter_y.size(); i++)
		//{
		//	if (hitBetter_x[i].flag == 0)
		//	{
		//		alive_list.push_back(hitBetter_x[i]);
		//	}
		//	else
		//	{
		//		for (int j = 0; j < alive_list.size(); j++)
		//		{
		//			if (hitBetter_x[i].obj == alive_list[j].obj)
		//			{
		//				alive_list.erase(alive_list.begin()+j);
		//			}
		//			else
		//			{
		//				//碰撞
		//				if (hitBetter_y[i].obj->getColliderEnable()== false || hitBetter_y[i].obj->isVisible()==false)
		//					continue;

		//				hitBetter_x[i].obj->hit++;
		//				if (hitBetter_x[i].obj->hit==2)
		//				{
		//					alive_list.push_back(hitBetter_x[i]);
		//					alive_list[i].obj->colliderWith(hitBetter_y[i].obj);
		//				}
		//			}
		//		}
		//	}
		//}




	//************经典算法*****************
		//两两比较碰撞
		list<Cobject*>::iterator iter_a;
		list<Cobject*>::iterator iter_b;
		for (iter_a = objectList.begin(); iter_a != objectList.end(); iter_a++)
		{
			if ((*iter_a)->colliderEnable == false || (*iter_a)->visible == false)
				continue;

			iter_b = iter_a;
			iter_b++;
			if (iter_b == objectList.end())
				break;

			for (; iter_b != objectList.end(); iter_b++)
			{
				if ((*iter_b)->colliderEnable == false || (*iter_a)->visible == false)
					continue;

				(*iter_a)->colliderWith(*iter_b);
				(*iter_b)->colliderWith(*iter_a);
			}
		}

		list<Cobject*>::iterator iter;
		for (iter = objectList.begin(); iter != objectList.end();)
		{
			if ((*iter)->isRelease == true)
			{
				delete (*iter);
				objectList.erase(iter++);
			}
			else
			{
				(*iter)->update();
				iter++;
			}
		}
	}

	void CobjectManage::_draw()
	{
		objectList.sort(ZOrder_Op());

		for (auto iter = objectList.begin(); iter != objectList.end(); iter++)
		{
			(*iter)->draw();
		}
	}

	void CobjectManage::addObject(Cobject*obj)
	{
		if (strcmp(obj->getName(), "") != 0)
		{
			objectTree[obj->getName()].push_back(obj);
		}
		obj->setParent((CNode*)(CScene*)this);
		objectList.push_back(obj);
	}

	void CobjectManage::addObject(char *name, Cobject*obj)
	{
		obj->setName(name);
		addObject(obj);
	}

	void CobjectManage::addObject(Cobject*obj, int z)
	{
		if (strcmp(obj->getName(), "") != 0)
		{
			objectTree[obj->getName()].push_back(obj);
		}
		obj->setParent((CNode*)(CScene*)this);
		obj->setZorder(z);
		objectList.push_back(obj);
	}

	void CobjectManage::addObject(char *name, Cobject*obj, int z/*=0*/)
	{
		obj->setName(name);
		addObject(obj, z);
	}

	void CobjectManage::removeObject(Cobject*obj)
	{
		if (strcmp(obj->getName(), "") != 0)//有名字
		{
			list<Cobject*>*objs = &objectTree[obj->getName()];
			objs->remove(obj);
			if (objs->empty())
			{
				objectTree.erase(obj->getName());
			}
		}
		obj->isRelease = true;
	}


	void CobjectManage::removeObject(char *name)
	{
		if (objectTree.find(name) != objectTree.end())
		{
			list<Cobject*>*objs = &objectTree[name];
			list<Cobject*>::iterator iter;
			for (iter = objs->begin(); iter != objs->end(); iter++)
			{
				(*iter)->isRelease = true;
			}
			objs->clear();
			objectTree.erase(name);
		}
	}

	Cobject* CobjectManage::findObject(char *name)
	{
		if (objectTree.find(name) == objectTree.end())
			return NULL;

		return *objectTree[name].begin();
	}

	list<Cobject*> *CobjectManage::findObjects(char *name)
	{
		if (objectTree.find(name) == objectTree.end())
			return NULL;

		return &objectTree[name];
	}


	CobjectManage::~CobjectManage(void)
	{
		map<string, list<Cobject*>>::iterator iter2;
		for (iter2 = objectTree.begin(); iter2 != objectTree.end(); iter2++)
		{
			list<Cobject*> *objs = &iter2->second;
			objs->clear();
		}
		objectTree.clear();

		for (auto iter = objectList.begin(); iter != objectList.end(); iter++)
		{
			delete (*iter);
		}
		objectList.clear();
	}



}
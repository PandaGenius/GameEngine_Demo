#pragma once

namespace U2D
{

	enum STATE
	{
		stand,
		walk,
		attack,
		jump,
		hurt,
		dead
	};

	struct HIT_DIR
	{
		bool left_Up;
		bool left_Down;
		bool right_Up;
		bool right_Down;

	};


	class Cobject :public CNode
	{
	private:
		friend class CScene;
		friend class CobjectManage;
		friend class CobjectManage::ZOrder_Op;
		float getX() { return pos.x; }			//返回X偏移值
		float getY() { return pos.y; }			//返回Y偏移值

		//碰撞
		bool colliderEnable;			//碰撞开关，设置碰撞框的时候将被打开，如果两个对象一个没有打开，将不参与碰撞会continue
		int  hit = 0;					//记录碰撞点
		Vector2 cornerPoint[4];       //保存AABB的4个点
		list<COLLIDER> collider_list; //碰撞列表

	protected:
		char name[50];
		bool isRelease; //是否释放//对象名
		list<CElement*> visible_elements; //所有可见元素
		

	public:

		Cobject();
		void draw();
		virtual void update() {}
		void colliderWith(Cobject *other);
		void setName(char *name) { strcpy(this->name, name); }
		char *getName() { return this->name; }
		void addElement(CElement*elem);					//添加元素
		void addElement_Front(CElement*elem);
		RECT getBoundBox();//包围框
		RECT getAABB();//aabb碰撞框
		bool getColliderEnable() { return colliderEnable; }
		void setCollider(int left, int top, int width, int height, collider_selector fun_enter = NULL, collider_selector fun_exit = NULL);//普通动画类,自己设置的
		void setCollider(CAnimateEx* animEx, collider_selector fun_enter = NULL, collider_selector fun_exit = NULL);//动画加强类

		virtual ~Cobject();
	};

}
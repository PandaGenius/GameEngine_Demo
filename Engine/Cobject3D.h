#pragma once

enum PICK_STATE
{
	NO_PICK,	//没有拾取
	PICKING,	//拾取中(可以拾取了)
	PICK_OVER	//捡起来了
};


namespace U3D
{
	class Cobject :public CNode
	{
	private:
		GLRay3D ray;
	private:
		friend class CScene;
		friend class CobjectManage;
		bool colliderEnable=false;			//碰撞开关，设置碰撞框的时候将被打开，如果两个对象一个没有打开，将不参与碰撞会continue
		int  hit = 0;					//记录碰撞点 
		int  pickUpState= NO_PICK;		//拾取的状态:默认是没有拾取 

		//GLAABB3D aabb;					//现在碰撞的AABB
		GLAABB3D lastAabb;				//上一个碰撞的AABB
		Vector3D cornerPoint[8];		//保存AABB的8个向量
		collider_selector listener_enter;//进入
		collider_selector listener_exit;//离开
		collider_selector listener_in;//在里面
		GLAABB3D aabbStop;	//如果碰到这个AABB就停止移动

	protected:
		list<CElement*> visible_elements; //所有可见元素
		char name[50];
		bool isRelease; //是否释放//对象名
		int flag=0;//默认是0(用户标记)1:(引擎标记)；
		int havePick = 0;					//0:(默认不能拾取) 1:可以拾取
		int objectType=0;						//-1:不是模型 0 静态物体 1动态物体  2主脚  3:析构不删除的对象  
		float heightTotalizer=0.0f;				//高度累加
		bool isActivate = true;			//默认为激活状态
		int HitNumber = 0;				//被攻击的次数
		int lastHitNumber = 0;			//上一次被攻击的数量
		static int NumNumber;			//总数量累加器
		int currentNumber;				//当前的编号

	public:
	/////public:Variable//////////////////////////////////////
		GLSphere sphereHit;				//圆形
		GLAABB3D aabbHit;				//和摄像机碰撞的AABB
		GLLine3D xAxis;
		GLLine3D yAxis;
		GLLine3D zAxis;
		bool inXaxis = false;
		bool inYaxis = false;
		bool inZaxis = false;

		virtual void draw(float deltaTime);
		virtual void drawDebug();
		virtual void update() {}
		void colliderWith(Cobject *other);
		void colliderInside(Cobject *other);				//在一定距离里面的碰撞检测
		//////Set///////////////////////////////////////////////
		void setName(char *name) { strcpy(this->name, name); }
		void setSphere(float rad,Vector3D centerPos);		//和摄像机的碰撞剪裁
		void addElement(CElement*elem);					//添加元素
		void addElement(char*name,CElement*elem);
		void eraseElment(char *name);
		void addElement_Front(CElement*elem);
		void setFlag(int f) { flag = f; }
		void setaabbStop(GLAABB3D *aabb) {this->aabbStop=*aabb;}
		void setaabbStop(float len,float wid,float hei,Vector3D pos);
		void setHavePick(int yes_no){havePick=yes_no;}
		void setlastHitNumber(int last) {this->lastHitNumber=last;}
		
		void setAABBCollider(float lenght, float wid, float hei,Vector3D position,
			collider_selector fun_enter = NULL, collider_selector fun_exit = NULL, collider_selector listener_in=NULL);
		void setAABBCollider(Vector3D min,Vector3D Max,
			collider_selector fun_enter = NULL, collider_selector fun_exit = NULL, collider_selector listener_in = NULL);
		
		void setHitNumber(int n) { HitNumber = n; }
		void setpickUpState(int s) {pickUpState=s;}
		void setObjectType(int obj) {objectType = obj; }
		void setActivateState(bool act){isActivate=act;}

		//////Get////////////////////////////////////////////
		char *getName() { return this->name; }
		GLAABB3D getBoundBox();//包围框
		GLAABB3D getAABB();//aabb碰撞框
		GLSphere getSphere() { return sphereHit; }
		int getFlag() { return flag; }
		bool getColliderEnable() { return colliderEnable; }
		void Release() { isRelease = true; }
		int getHitNumber() { return HitNumber;}
		int getpickUpState() {return pickUpState;}
		int getHavePick() { return havePick;}
		GLAABB3D getAabbStop() {return aabbStop;}
		GLAABB3D getAabbHit() { return aabbHit; }
		bool IsActivate() {return isActivate;}
		int getlastHitNumber(){return lastHitNumber;}

		//+-+-+-+-+-+3.0版本函数+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+
		aiScene *GetScene();               //+++
		virtual void ProcessMouse() {}
		virtual float getJumpHeight() { return 0.0f;}
		virtual Vector3D getOffsetPos() { return Vector3D(0, 0, 0); }  //++
		int getObjectType() { return objectType;}//++
		void CollisionDifference();
		virtual void reset() {};				//重置
		void resetCollider();					//更新碰撞体的位置

		Cobject();
		virtual ~Cobject();
	};


}

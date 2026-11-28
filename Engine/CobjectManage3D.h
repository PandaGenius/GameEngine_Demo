#pragma once

namespace U3D
{
	struct HitBetter
	{
		Cobject*obj;
		float s;
		float e;//起点
		bool flag;
	};


	class QuadTree
	{
	public:
		list<Cobject*>m_objects;
		GLAABB3D m_boundAABB;
		sColor m_color;
		QuadTree *child[4];
		void create(list<Cobject*>&objs, int maxBranch);//把所有的对象传进来,根据 最大数量(是指一棵树最多有一个对象) 分配四叉树

		QuadTree();
		~QuadTree();
	};


	class CobjectManage
	{
		friend class Cobject;
		friend class CEngineButton;
		
	protected:
		QuadTree *m_TreeRoot;					//树的根节点
		list<Cobject*>m_visibles;				//看的见的对象
		list<Cobject*>m_totalObjects;			//所有的地型物体
		list<Cobject*> objectList;				//所有的OBJ物体
		map<string, list<Cobject*>> objectTree; //用于快速查找的map结构	

	public:
		//3.0版本函数
		static list<GLTrianglePlane> wallVec; //墙三角形列表
		static list<GLTrianglePlane> groundVec; //地面三角形列表
		list<GLTrianglePlane> caeraVec; //三角形地面列表
		static Vector3D nowPos;
		static Vector3D lastpos;
		static bool seleteIt; //是否选择到某个物体
		float getNowHei(float px, float pz);
		void buildCollider(Cobject *player);
		void cameraCollider();
		//+-+-+-++-+-+-+-+-+-+-++-+-+-++-+-+-++-+-+-++-+-+-++-+-+-+

		void _update(); //更新
		void _draw(float deltaTime); //渲染
		void _drawDebug();

		void cullQuadNode(QuadTree* Node, GLPlane *plane);
		void addObject(Cobject*obj);
		void addObject(char *name, Cobject*obj);
		void addObject(char *front, char*name, Cobject*obj);
		void addObjectToFront(char *name, Cobject*obj);

		void removeObject(Cobject*obj);
		void removeObject(char *name);

		void m_INSERT(list<Cobject*>&insertList,Cobject*obj, char *frontNmae, char*insertName);
		void updateCullMatRix();

		CobjectManage();
		virtual ~CobjectManage();
		Cobject* findObject(char *name);
		list<Cobject*>*findObjects(char *name);
		
	};
}

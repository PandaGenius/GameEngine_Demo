#pragma once


namespace U2D
{

	struct HitBetter
	{
		Cobject*obj;
		float s;
		float e;//起点
		bool flag;
	};



	class CobjectManage
	{
		friend class Cobject;
		class ZOrder_Op
		{
		public:
			bool operator()(Cobject*a, Cobject*b);
		};
	protected:

		vector <HitBetter> hitBetter_x;
		vector <HitBetter> hitBetter_y;
		vector <HitBetter> alive_list;
		bool first = false;
		list<Cobject*>objectListEditor;
		list<Cobject*> objectList;				//用于渲染和更新
		map<string, list<Cobject*>> objectTree; //用于快速查找的map结构	
	public:
		void _update(); //更新
		void _draw(); //渲染


		void addObject(Cobject*obj);
		void addObject(char *name, Cobject*obj);
		void addObject(Cobject*obj, int z);
		void addObject(char *name, Cobject*obj, int z);

		bool SortFunc(HitBetter a, HitBetter b) { return (a.e < b.e); }
		void removeObject(Cobject*obj);
		void removeObject(char *name);

		CobjectManage();
		virtual ~CobjectManage();
		Cobject* findObject(char *name);
		list<Cobject*> *findObjects(char *name);
	};

}

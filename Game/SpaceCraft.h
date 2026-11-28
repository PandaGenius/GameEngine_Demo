#pragma once

	class CSpaceCraft :public U3D::Cobject
	{
	friend class CraftPool;
	protected:
		static int HE;
		CModel *craft;				//飞船的模型
	public:
		CParticleSystem*partic;		//粒子
		CSpaceCraft();
		~CSpaceCraft();
	};


	class CraftPool
	{
	private:
		list<CSpaceCraft*>craftList;
		static CraftPool*instance;
		bool isInit = false;

	public:
		static CraftPool*getInstance();
		void init();
		CSpaceCraft*popCraft();


		
		CraftPool();
		~CraftPool();
	};



#pragma once


namespace U3D
{
#define MAX_COLLECT_NUM 10

	class CBuild :public Cobject
	{
		Vector3D maxPoint;
		Vector3D minPoint;
		CModel *build;
		CParticleSystem *particle;		//建筑物上的粒子效果

		int collectNum;					//拾取的次数

	public:
		void update();

		CBuild(const char *buildName,char*parPath=NULL,char*effectName=NULL); 
		CParticleSystem *getBuildParticle();
		
		CBuild();
		~CBuild();
	};
}



#include "Engine.h"


namespace U3D
{
	CBuild::CBuild()
	{
		havePick = 1;
	}

	CBuild::CBuild(const char *buildName,char*parPath, char*effectName)
	{
		havePick = 1;
		build = new CModel;
		build->load(buildName);
		build->calculateBounds(&minPoint, &maxPoint);
		minPoint *= 2;
		maxPoint *= 2;

		float len = (maxPoint - minPoint).length();
		setAABBCollider(minPoint, maxPoint);
		setSphere(len*0.5,Vector3D(0,0,0));
		addElement(build);
		
		particle = NULL;

		if (parPath!=NULL&&effectName!=NULL)
		{
			particle = new CParticleSystem;
			particle->LoadFromFile(parPath,effectName);
			particle->setPosition(0,0,0);
			particle->setVisible(true);
			addElement(particle);
		}
	}

	void CBuild::update()
	{
		if (strcmp(name, "岩石") == 0)
		{
			if (getpickUpState() == PICK_OVER)
			{
				Release();
				CResouceManage::getInstance()->addResouce("岩石", 1);
			}
		}
		else if (strcmp(name, "矿山") == 0)
		{
			if (getHitNumber()>8)
			{
				setHitNumber(0);
				havePick = 1;
			}
			if (getpickUpState() == PICK_OVER)
			{
				CResouceManage::getInstance()->addResouce("碳粉",1);
				CResouceManage::getInstance()->addResouce("矿石");
				setpickUpState(NO_PICK);
				collectNum++;
			}
		}
		if (collectNum >= MAX_COLLECT_NUM)
		{
			Release();
		}
	}

	CParticleSystem*CBuild::getBuildParticle()
	{			return particle;			}


	
	CBuild::~CBuild()
	{
	}
}
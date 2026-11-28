#include "stdafx.h"

int CSpaceCraft::HE =0;

	CSpaceCraft::CSpaceCraft()
	{
		++HE;
		
		objectType =3;
		craft = new CModel();
		craft->load("res/model/·É»ú/feiji.obj");
		setPosition(10000, 200, 10000);
		setAABBCollider(1000, 1000, 1000, getPosition());
		addElement(craft);

		if (HE == 1)
		{
			partic = new CParticleSystem;
			partic->LoadFromFile(".\\Particle.cfg", "Smoke");
			partic->setPosition(-50,180,-350);
			partic->setVisible(true);
			addElement(partic);
		}
	}

	CSpaceCraft::~CSpaceCraft()
	{
	}


	CraftPool*CraftPool::instance=NULL;
	CraftPool::CraftPool()
	{
	
	}

	CraftPool*CraftPool::getInstance()
	{
		if (instance == NULL)
			instance = new CraftPool;

		return instance;
	}

	void CraftPool::init()
	{
		if (!isInit)
		{
			for (int i = 0;i < 3;++i)
			{
				CSpaceCraft*craft = new CSpaceCraft;
				//craft->craft->setModelCount(0);
				craftList.push_back(craft);
			}
			isInit = true;
		}
	}
	
	CSpaceCraft*CraftPool::popCraft()
	{
		CSpaceCraft*temp =craftList.front();
		temp->craft->addModelCount();
		craftList.pop_front();
		craftList.push_back(temp);
		return temp;
	}


	CraftPool::~CraftPool()
	{
		list<CSpaceCraft*>::iterator d;
		for (d = craftList.begin();d != craftList.end();)
		{
			delete(*d);
			craftList.erase(d++);
		}
	}
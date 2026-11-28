#include "Engine.h"


	Callback*Callback::insrance = NULL;

	Callback::Callback()
	{
	}

	Callback*Callback::getInstance()
	{
		if (insrance == NULL)
			insrance = new Callback;
		
		return insrance;
	}

	void Callback::addHungerCallBack(U3D::CUI*ui)
	{
		U3D::CSceneManage::getInstance()->getCurrentScene()->setCommand("Íæ¼Ò¼Ó¼¢¶ö5");
	}

	Callback::~Callback()
	{
	}

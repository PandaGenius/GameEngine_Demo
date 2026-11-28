#include "stdafx.h"



CDataClass*CDataClass::instance=NULL;



CDataClass::CDataClass()
{

}


CDataClass* CDataClass::getInstance()
{
	if (instance == NULL)
		instance = new CDataClass;
	
	return instance;
}

int CDataClass::getRepairDegree()
{
	return RepairDegree;
}

void CDataClass::setRepairDegree(int rr)
{
	this->RepairDegree = rr;
}

CDataClass::~CDataClass()
{
}

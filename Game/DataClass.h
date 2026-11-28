#pragma once


class CDataClass
{
private:
	int RepairDegree =0;				//·É´¬µÄÐÞ¸´³Ì¶È
	static CDataClass* instance;
	
public:
	int getRepairDegree();
	void setRepairDegree(int rr);


	static CDataClass*getInstance();
	CDataClass();
	~CDataClass();
};


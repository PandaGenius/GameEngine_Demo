#pragma once


class CPlayer:public Cobject
{
	CPicture *pic1;
	
public:
	void update();
	CPlayer(char* fileName);
	CPlayer();
	~CPlayer();
};
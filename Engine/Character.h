#pragma once


class CCharacter
{
private:
	static CCharacter*instance;
public:
	static CCharacter*getInstance();
	void drawString(const char* str);
	void addText(char *text, float x=0, float y=0,float r=1,float g=0,float b=0);

	CCharacter();
	~CCharacter();
};
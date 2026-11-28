#include"Engine.h"


CCharacter*CCharacter::instance = NULL;

CCharacter::CCharacter()
{
}

CCharacter*CCharacter::getInstance()
{
	if (instance = NULL)
	{
		instance = new CCharacter;
	}
	return instance;
}

void CCharacter::drawString(const char* str)
{
	static int isFirstCall = 1;
	static GLuint lists;

	if (isFirstCall)
	{
		isFirstCall = 0;
		lists = glGenLists(128);
		wglUseFontBitmaps(wglGetCurrentDC(), 0, 128, lists);
	}

	for (; *str != '\0'; ++str)
		glCallList(lists + *str);
}

void CCharacter::addText(char *text, float x, float y, float r, float g, float b)
{
	// stringstream outStr;
	// outStr << text;
	 glColor3f(r, g, b);
	 glRasterPos2f(x,y);
	 drawString(/*outStr.str().c_str()*/text);

}


CCharacter::~CCharacter()
{

}

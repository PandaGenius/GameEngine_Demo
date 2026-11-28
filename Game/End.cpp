#include "stdafx.h"



CEnd::CEnd()
{
	CPlateForm::getInstance()->setGameMode(END);
	CPlateForm::getInstance()->m_Audio.ChannelStop(CPlateForm::getInstance()->m_MusicIndex);
	CPlateForm::getInstance()->m_MusicIndex = CPlateForm::getInstance()->m_Audio.LoadFile("res/ÒôÐ§/End³¡¾°±³¾°ÒôÀÖ.mp3", BASS_MUSIC_LOOP);
	CPlateForm::getInstance()->m_Audio.ChannelPlay(CPlateForm::getInstance()->m_MusicIndex, true);
	thank = CTextureManager::getInstance()->addTexture("res/UI/ÃùÐ».png");
}


void CEnd::_draw2D()
{
	glPushMatrix(); 

	glEnable(GL_TEXTURE_2D);
	glEnable(GL_BLEND);
	glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
	glBindTexture(GL_TEXTURE_2D, thank->getTextureID());
	glBegin(GL_QUADS);
	// 3	2
	// 0	1
	glTexCoord2f(0, 0.0);	glVertex2f(300, bottom);
	glTexCoord2f(1, 0.0);	glVertex2f(980, bottom);
	glTexCoord2f(1, 1.0); glVertex2f(980,top);
	glTexCoord2f(0, 1.0); glVertex2f(300,top);
	glEnd();
	glDisable(GL_TEXTURE_2D);
	glDisable(GL_BLEND);

	glColor4f(1, 1, 1, 1);
	glPopMatrix();

	if (bottom>200)
	{
		bottom-=0.5;
		top-=0.5;
	}
	else
	{
		U3D::ChangeScene(CTitleScene);
	}

}

void CEnd::update()
{

}

CEnd::~CEnd()
{
}

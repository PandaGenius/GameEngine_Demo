#include "Engine.h"

CEffects*CEffects::instance = NULL;


CEffects::CEffects()
{

}

CEffects*CEffects::getInstance()
{
	if (instance == NULL)
		instance = new CEffects;

	return instance;
}

void CEffects::init()
{
	allTexTree["读条"].push_back(CTextureManager::getInstance()->addTexture("res/特效/读条黑底.png"));
	allTexTree["读条"].push_back(CTextureManager::getInstance()->addTexture("res/特效/读条橙条.png"));
	for (int i = 0;i < 6;++i)
	{
		char temp[128];
		sprintf(temp, "res/特效/HCtexiao%d.png", i + 1);
		allTexTree["合成特效"].push_back(CTextureManager::getInstance()->addTexture(temp));
	}
	allTexTree["拾取背景图"].push_back(CTextureManager::getInstance()->addTexture("res/特效/back.png"));
	allTexTree["提示没斧头"].push_back(CTextureManager::getInstance()->addTexture("res/特效/没斧头.png"));
	allTexTree["受伤和回血"].push_back(CTextureManager::getInstance()->addTexture("res/特效/受伤提示.png"));
	allTexTree["受伤和回血"].push_back(CTextureManager::getInstance()->addTexture("res/特效/恢复.png"));
	allTexTree["被攻击"].push_back(CTextureManager::getInstance()->addTexture("res/特效/被攻击.png"));
	
	allTexTree["禁止进入"].push_back(CTextureManager::getInstance()->addTexture("res/特效/不能进入.png"));
	allTexTree["合成公式"].push_back(CTextureManager::getInstance()->addTexture("res/UI/合成公式.png"));
	allTexTree["设置背景"].push_back(CTextureManager::getInstance()->addTexture("res/UI/设置栏背景.png"));
	allTexTree["闪烁效果"].push_back(CTextureManager::getInstance()->addTexture("res/特效/掉血闪烁.png"));

	allTexTree["脱离提示"].push_back(CTextureManager::getInstance()->addTexture("res/特效/脱离提示.png"));
	allTexTree["我"].push_back(CTextureManager::getInstance()->addTexture("res/UI/我的话0.png"));
	allTexTree["我"].push_back(CTextureManager::getInstance()->addTexture("res/UI/我的话1.png"));
	allTexTree["fscanf司机"].push_back(CTextureManager::getInstance()->addTexture("res/UI/fscanf的话.png"));
	allTexTree["死亡"].push_back(CTextureManager::getInstance()->addTexture("res/特效/死亡.png"));
	allTexTree["警报"].push_back(CTextureManager::getInstance()->addTexture("res/特效/警报.png"));

	for (int i = 0;i < 4;++i)
	{
		char temp[128];
		sprintf(temp,"res/UI/伙伴的话%d.png",i);
		allTexTree["与NPC对话框"].push_back(CTextureManager::getInstance()->addTexture(temp));
	}
	for(int i=0;i<18;i++)
	{
		char temp[256];
		if (i < 10)
		{
			sprintf(temp, "res/特效/70000%d.png", i);
			allTexTree["砍树特效"].push_back(CTextureManager::getInstance()->addTexture(temp));
		}
		else if(i>=10)
		{
			sprintf(temp, "res/特效/7000%d.png", i);
			allTexTree["砍树特效"].push_back(CTextureManager::getInstance()->addTexture(temp));
		}
	}

	for (int i = 0; i < 5; ++i)
	{
		char temp[128];
		sprintf(temp,"res/特效/BX%d.png",i);
		allTexTree["飙血"].push_back(CTextureManager::getInstance()->addTexture(temp));
	}
	
	hint = new U3D::CUI_Label("-", "宋体", 24.0f);
}



bool CEffects::pickupLoad(char *str)
{
	static float jindu = 500.f;
	glPushMatrix();

	if (Input::getKey('E'))
	{
		glViewport(0, 0, _WINDOW_WID_, _WINDOW_HEI_);
		glMatrixMode(GL_PROJECTION);					// 选择投影矩阵
		glLoadIdentity();
		gluOrtho2D(0, _WINDOW_WID_, _WINDOW_HEI_, 0);
		glMatrixMode(GL_MODELVIEW);
		glLoadIdentity();

		glEnable(GL_TEXTURE_2D);
		glEnable(GL_BLEND);
		glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
		//glBindTexture(GL_TEXTURE_2D, progressBar[0]->getTextureID());
		glBindTexture(GL_TEXTURE_2D, allTexTree["读条"].front()->getTextureID());
		glBegin(GL_QUADS);
		glTexCoord2f(0, 0);	glVertex2f(500, 830);
		glTexCoord2f(1, 0);	glVertex2f(780, 830);
		glTexCoord2f(1, 1); glVertex2f(780, 780);
		glTexCoord2f(0, 1); glVertex2f(500, 780);
		glEnd();
		glDisable(GL_TEXTURE_2D);
		glDisable(GL_BLEND);

		glEnable(GL_TEXTURE_2D);
		glEnable(GL_BLEND);
		glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
		//glBindTexture(GL_TEXTURE_2D, progressBar[1]->getTextureID());
		glBindTexture(GL_TEXTURE_2D, allTexTree["读条"].back()->getTextureID());
		glBegin(GL_QUADS);
		glTexCoord2f(0, 0);	glVertex2f(500, 830);
		glTexCoord2f(1, 0);	glVertex2f(jindu, 830);
		glTexCoord2f(1, 1); glVertex2f(jindu, 780);
		glTexCoord2f(0, 1); glVertex2f(500, 780);
		glEnd();
		glDisable(GL_TEXTURE_2D);
		glDisable(GL_BLEND);
		
		hint->setString(str);
		hint->setPosition(600, 785,1);
		hint->draw();

		glViewport(0, 0, _WINDOW_WID_, _WINDOW_HEI_);
		glMatrixMode(GL_PROJECTION);	// 选择投影矩阵
		glLoadIdentity();
		gluPerspective(80.0f, 1280.0f / 960.0f, 0.1f, 5000.0f);//透视远近
		glMatrixMode(GL_MODELVIEW);
		glLoadIdentity();
		glPopMatrix();
		
		if (jindu < 780)
			jindu +=3;
		else if (jindu >= 780)
		{
			jindu =500.f;
			return true;
		}
			
	}
	else//没有按
	{
		jindu =500.f;
	}
	
	return false;
}


void CEffects::hintFont(char* str, float x, float y)
{
	glPushMatrix();
	
	hint->setString(str);
	hint->setPosition(x,y,1);
	hint->draw();

	glPopMatrix();

}



static int ti =0;
void CEffects::playCompoundAnimate(float x, float y, float wid, float hei)
{
		static auto iter = allTexTree["合成特效"].begin();
		if (iter==allTexTree["合成特效"].end())
			iter= allTexTree["合成特效"].begin();

	glPushMatrix();
	glLoadIdentity();

	CPlateForm::getInstance()->select2DSpace();

	glEnable(GL_TEXTURE_2D);
	glEnable(GL_BLEND);
	glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
	glBindTexture(GL_TEXTURE_2D, (*iter)->getTextureID());
	glBegin(GL_QUADS);
	glTexCoord2f(0, 0);	glVertex2f(x-(wid*0.5),y+(hei*0.5));
	glTexCoord2f(1, 0);	glVertex2f(x+(wid*0.5),y+(hei*0.5));
	glTexCoord2f(1, 1); glVertex2f(x+(wid*0.5),y-(hei*0.5));
	glTexCoord2f(0, 1); glVertex2f(x-(wid*0.5),y-(hei*0.5));
	 
	glEnd();
	glDisable(GL_TEXTURE_2D);
	glDisable(GL_BLEND);


	CPlateForm::getInstance()->select3DSpace();
	glPopMatrix(); 

		iter++;
}


void CEffects::Describe(float x, float y,char *str,float wid, float hei)
{
	glPushMatrix();
	CPlateForm::getInstance()->select2DSpace();

	glEnable(GL_TEXTURE_2D);
	glEnable(GL_BLEND);
	glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
	glBindTexture(GL_TEXTURE_2D, allTexTree["拾取背景图"].front()->getTextureID());
	glBegin(GL_QUADS);
	glTexCoord2f(0, 0);	glVertex2f(x -wid*0.5, y + hei*0.5);
	glTexCoord2f(1, 0);	glVertex2f(x+ wid*0.5, y + hei*0.5);
	glTexCoord2f(1, 1); glVertex2f(x + wid*0.5, y - hei*0.5);
	glTexCoord2f(0, 1); glVertex2f(x - wid*0.5, y - hei*0.5);
	glEnd();
	glDisable(GL_TEXTURE_2D);
	glDisable(GL_BLEND);

	char temp[128];
	sprintf(temp, "_%s", str);
	hint->setString(temp);
	hint->setPosition(x-50,y-30,1);
	hint->draw();

	char p[128];
	if (state == 0)
		sprintf(p, "按E装进背包");
	else if (state == 1)
		sprintf(p, otherString);

	hint->setString(p);
	hint->setPosition(x - 50, y - 30 + 20, 1);
	hint->draw();


	glColor4f(1, 1, 1,1);
	CPlateForm::getInstance()->select3DSpace();
	glPopMatrix();

	state = 0;
}


void CEffects::hintNoAxe(float x, float y)
{
	glPushMatrix();
	glViewport(0, 0, _WINDOW_WID_, _WINDOW_HEI_);
	glMatrixMode(GL_PROJECTION);					// 选择投影矩阵
	glLoadIdentity();
	gluOrtho2D(0, _WINDOW_WID_, _WINDOW_HEI_, 0);
	glMatrixMode(GL_MODELVIEW);
	glLoadIdentity();

	 
	glEnable(GL_TEXTURE_2D);
	glEnable(GL_BLEND);
	glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
	glBindTexture(GL_TEXTURE_2D, allTexTree["提示没斧头"].front()->getTextureID());
	glBegin(GL_QUADS);
	glTexCoord2f(0, 0);	glVertex2f(x - 100, y + 20);
	glTexCoord2f(1, 0);	glVertex2f(x + 100, y + 20);
	glTexCoord2f(1, 1); glVertex2f(x + 100, y - 20);
	glTexCoord2f(0, 1); glVertex2f(x - 100, y - 20);
	glEnd();
	glDisable(GL_TEXTURE_2D);
	glDisable(GL_BLEND);

	
	glViewport(0, 0, _WINDOW_WID_, _WINDOW_HEI_);
	glMatrixMode(GL_PROJECTION);	// 选择投影矩阵
	glLoadIdentity();
	gluPerspective(80.0f, 1280.0f / 960.0f, 0.1f, 5000.0f);//透视远近
	glMatrixMode(GL_MODELVIEW);
	glLoadIdentity();

	glColor4f(1, 1, 1, 1);
	glPopMatrix();
}


void CEffects::withNpcDialog(float x, float y, float wid, float hei)
{
	static auto iter2 = allTexTree["与NPC对话框"].begin();
	static int ttt = 0;//(time)

	if (iter2 == allTexTree["与NPC对话框"].end())
	{
		iter2 = allTexTree["与NPC对话框"].begin();
	}

	glPushMatrix();
	CPlateForm::getInstance()->select2DSpace();

	glEnable(GL_TEXTURE_2D);
	glEnable(GL_BLEND);
	glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
	glBindTexture(GL_TEXTURE_2D, (*iter2)->getTextureID());
	glBegin(GL_QUADS);
	glTexCoord2f(0, 0);	glVertex2f(x ,y);
	glTexCoord2f(1, 0);	glVertex2f(x+wid,y);
	glTexCoord2f(1, 1); glVertex2f(x+wid,y-hei);
	glTexCoord2f(0, 1); glVertex2f(x, y -hei);
	glEnd();
	glDisable(GL_TEXTURE_2D);
	glDisable(GL_BLEND);

	glColor4f(1, 1, 1, 1);
	CPlateForm::getInstance()->select3DSpace();
	glPopMatrix();
	
	if (++ttt %180 == 0)
	{
		++iter2;
	}
}

void CEffects::hurtState(int state,float x,float y,float wid,float hei)
{
	static int timer = 1;
	static int stop = 1;
	static bool IsStop = false;
	

	if (!IsStop)
	{
		if (++timer % 120 == 0)
		{
			IsStop = true;
			timer = 1;
		}
		state = 0;
	}
	else if (IsStop)
	{
		if (++stop % 40 != 0)
		{
			state = 1;
		}
		else if (stop % 40 == 0)
		{
			IsStop = false;
			stop = 1;
		}
	}

	if (state == 1)
	{
		glPushMatrix();
		CPlateForm::getInstance()->select2DSpace();

		glEnable(GL_TEXTURE_2D);
		glEnable(GL_BLEND);
		glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
		glBindTexture(GL_TEXTURE_2D, allTexTree["受伤和回血"].front()->getTextureID());
		
		glBegin(GL_QUADS);
		glTexCoord2f(0, 0);	glVertex2f(x - (wid*0.5), y + (hei*0.5));
		glTexCoord2f(1, 0);	glVertex2f(x + (wid*0.5), y + (hei*0.5));
		glTexCoord2f(1, 1); glVertex2f(x + (wid*0.5), y - (hei*0.5));
		glTexCoord2f(0, 1); glVertex2f(x - (wid*0.5), y - (hei*0.5));
		glEnd();
		
		glDisable(GL_TEXTURE_2D);
		glDisable(GL_BLEND);
		glColor4f(1, 1, 1, 1);
		
		CPlateForm::getInstance()->select3DSpace();
		glPopMatrix();
	}
}

void CEffects::beAttackFlicker()
{
	glPushMatrix();
	CPlateForm::getInstance()->select2DSpace();
		
		glEnable(GL_TEXTURE_2D);
		glEnable(GL_BLEND);
		glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
		glBindTexture(GL_TEXTURE_2D, allTexTree["被攻击"].front()->getTextureID());
		glBegin(GL_QUADS);
		glTexCoord2f(0, 0);	glVertex2f(0, 960);
		glTexCoord2f(1, 0);	glVertex2f(1280, 960);
		glTexCoord2f(1, 1); glVertex2f(1280, 0);
		glTexCoord2f(0, 1); glVertex2f(0, 0);
		glEnd();
		glDisable(GL_TEXTURE_2D);
		glDisable(GL_BLEND);

		glColor4f(1, 1, 1, 1);
		
		CPlateForm::getInstance()->select3DSpace();
		glPopMatrix();
}

void CEffects::regainState()
{
	glPushMatrix();
	CPlateForm::getInstance()->select2DSpace();

	glEnable(GL_TEXTURE_2D);
	glEnable(GL_BLEND);
	glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
	glBindTexture(GL_TEXTURE_2D, allTexTree["受伤和回血"].back()->getTextureID());
	glBegin(GL_QUADS);
	glTexCoord2f(0, 0);	glVertex2f(0, 960);
	glTexCoord2f(1, 0);	glVertex2f(1280, 960);
	glTexCoord2f(1, 1); glVertex2f(1280, 0);
	glTexCoord2f(0, 1); glVertex2f(0, 0);
	glEnd();
	glDisable(GL_TEXTURE_2D);
	glDisable(GL_BLEND);

	glColor4f(1, 1, 1, 1);
	CPlateForm::getInstance()->select3DSpace();
	glPopMatrix();
}


bool CEffects::playSlashAnimate(float x, float y, float wid, float hei)
{
	glPushMatrix();
	CPlateForm::getInstance()->select2DSpace();
	static auto iter1 = allTexTree["砍树特效"].begin();
	if (iter1 == allTexTree["砍树特效"].end())
	{
		iter1 = allTexTree["砍树特效"].begin();
		return true;
	}
		glEnable(GL_TEXTURE_2D);
		glEnable(GL_BLEND);
		glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
		glBindTexture(GL_TEXTURE_2D, (*iter1)->getTextureID());
		glBegin(GL_QUADS);
		glTexCoord2f(0, 0);	glVertex2f(x - wid*0.5, y + hei*0.5);
		glTexCoord2f(1, 0);	glVertex2f(x + wid*0.5, y + hei*0.5);
		glTexCoord2f(1, 1); glVertex2f(x + wid*0.5, y - hei*0.5);
		glTexCoord2f(0, 1); glVertex2f(x - wid*0.5, y -hei*0.5);
		glEnd();
		glDisable(GL_TEXTURE_2D);
		glDisable(GL_BLEND);

		glColor4f(1, 1, 1,1);
	CPlateForm::getInstance()->select3DSpace();
	glPopMatrix();
	iter1++;


	return false;
}


void CEffects::offLimits(float x, float y)
{
	glPushMatrix();
	CPlateForm::getInstance()->select2DSpace();
	
	glEnable(GL_TEXTURE_2D);
	glEnable(GL_BLEND);
	glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
	glBindTexture(GL_TEXTURE_2D, allTexTree["禁止进入"].front()->getTextureID());
	glBegin(GL_QUADS);
	glTexCoord2f(0, 0);	glVertex2f(x - 100, y + 20);
	glTexCoord2f(1, 0);	glVertex2f(x + 100, y + 20);
	glTexCoord2f(1, 1); glVertex2f(x + 100, y - 20);
	glTexCoord2f(0, 1); glVertex2f(x - 100, y - 20);
	glEnd();
	glDisable(GL_TEXTURE_2D);
	glDisable(GL_BLEND);

	glColor4f(1, 1, 1, 1);
	
	CPlateForm::getInstance()->select3DSpace();
	glPopMatrix();
}


void CEffects::accelerate()
{
	glPushMatrix();
	CPlateForm::getInstance()->select2DSpace();
	

	glEnable(GL_TEXTURE_2D);
	glEnable(GL_BLEND);
	glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
	glBindTexture(GL_TEXTURE_2D, allTexTree["加速效果"].front()->getTextureID());
	glBegin(GL_QUADS);
	glTexCoord2f(0, 0);	glVertex2f(0, 960);
	glTexCoord2f(1, 0);	glVertex2f(1280, 960);
	glTexCoord2f(1, 1); glVertex2f(1280, 0);
	glTexCoord2f(0, 1); glVertex2f(0, 0);
	glEnd();
	glDisable(GL_TEXTURE_2D);
	glDisable(GL_BLEND);

	glColor4f(1, 1, 1, 1);
	
	CPlateForm::getInstance()->select3DSpace();
	glPopMatrix();
}


void CEffects::displayBoard(float x, float y, float wid, float hei, GLuint TexId)
{
	glPushMatrix();
	CPlateForm::getInstance()->select2DSpace();
	 
	glEnable(GL_TEXTURE_2D);
	glEnable(GL_BLEND);
	
	glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
	glBindTexture(GL_TEXTURE_2D, TexId);
	glBegin(GL_QUADS);
	glTexCoord2f(0, 0);	glVertex2f(x - wid*0.5, y + hei*0.5);
	glTexCoord2f(1, 0);	glVertex2f(x + wid*0.5, y + hei*0.5);
	glTexCoord2f(1, 1); glVertex2f(x + wid*0.5, y - hei*0.5);
	glTexCoord2f(0, 1); glVertex2f(x - wid*0.5, y - hei*0.5);
	glEnd();
	glDisable(GL_TEXTURE_2D);
	glDisable(GL_BLEND);

	glColor4f(1, 1, 1, 1);
	
	CPlateForm::getInstance()->select3DSpace();
	glPopMatrix();
}


bool CEffects::disPlayTwinkling(float x, float y, float wid, float hei, GLuint TexId)
{
	static int timer2 = 1;			//计时器的功能
	static int stop2 = 1;			//是否停止
	static bool IsStop2 = false;	//为了控制闪烁的效果:==false:不能闪烁，==true:可以闪烁
	static bool first_return = true;//为了处理:闪烁一下,只返回一次True
	

	if (!IsStop2)
	{
		if (++timer2%60 == 0)
		{
			IsStop2 = true;
			timer2 = 1;
		}
		state2 = 0;
	}
	else if (IsStop2)
	{
		if (++stop2 % 40 != 0)
		{
			state2 = 1;
		}
		else if (stop2 % 40 == 0)
		{
			IsStop2 = false;
			first_return = true;
			stop2 = 1;
		}
	}

	if (state2 ==1)
	{
		glPushMatrix();
		CPlateForm::getInstance()->select2DSpace(); 
		glEnable(GL_TEXTURE_2D);
		glEnable(GL_BLEND);
		glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
		glBindTexture(GL_TEXTURE_2D, TexId);
		glBegin(GL_QUADS);
		glTexCoord2f(0, 0);	glVertex2f(x - wid*0.5, y + hei*0.5);
		glTexCoord2f(1, 0);	glVertex2f(x + wid*0.5, y + hei*0.5);
		glTexCoord2f(1, 1); glVertex2f(x + wid*0.5, y - hei*0.5);
		glTexCoord2f(0, 1); glVertex2f(x - wid*0.5, y - hei*0.5);
		glEnd();
		glDisable(GL_TEXTURE_2D);
		glDisable(GL_BLEND);

		glColor4f(1, 1, 1, 1);
		CPlateForm::getInstance()->select3DSpace();
		glPopMatrix();

		if (first_return)
		{
			first_return = false;
			return true;
		}
	}

	return false;
}

bool CEffects::playBloodAnimate(float x, float y, float wid, float hei)
{
	static int blood_timer = 0;
	glPushMatrix();
	CPlateForm::getInstance()->select2DSpace();
	static auto blood_iter = allTexTree["飙血"].begin();
	if (blood_iter == allTexTree["飙血"].end())
	{
		blood_iter = allTexTree["飙血"].begin();
		return true;
	}

	glEnable(GL_TEXTURE_2D);
	glEnable(GL_BLEND);
	glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
	glBindTexture(GL_TEXTURE_2D, (*blood_iter)->getTextureID());
	glBegin(GL_QUADS);
	glTexCoord2f(0, 0);	glVertex2f(x - wid*0.5, y + hei*0.5);
	glTexCoord2f(1, 0);	glVertex2f(x + wid*0.5, y + hei*0.5);
	glTexCoord2f(1, 1); glVertex2f(x + wid*0.5, y - hei*0.5);
	glTexCoord2f(0, 1); glVertex2f(x - wid*0.5, y - hei*0.5);
	glEnd();
	glDisable(GL_TEXTURE_2D);
	glDisable(GL_BLEND);

	glColor4f(1, 1, 1, 1);
	CPlateForm::getInstance()->select3DSpace();
	glPopMatrix();

	if(++blood_timer%10==0)
		blood_iter++;

	return false;
}

bool CEffects::mytalk(float x, float y, float wid, float hei)
{
	int PlaySpeed =420;
	glPushMatrix();
	CPlateForm::getInstance()->select2DSpace();
	static auto iter3 = allTexTree["我"].begin();
	static int time3 =0;
	if (iter3 == allTexTree["我"].end())
	{
		iter3 = allTexTree["我"].begin();
		return true;
	}
	glEnable(GL_TEXTURE_2D);
	glEnable(GL_BLEND);
	glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
	glBindTexture(GL_TEXTURE_2D, (*iter3)->getTextureID());
	glBegin(GL_QUADS);
	glTexCoord2f(0, 0);	glVertex2f(x - wid*0.5, y + hei*0.5);
	glTexCoord2f(1, 0);	glVertex2f(x + wid*0.5, y + hei*0.5);
	glTexCoord2f(1, 1); glVertex2f(x + wid*0.5, y - hei*0.5);
	glTexCoord2f(0, 1); glVertex2f(x - wid*0.5, y - hei*0.5);
	glEnd();
	glDisable(GL_TEXTURE_2D);
	glDisable(GL_BLEND);

	glColor4f(1, 1, 1, 1);
	CPlateForm::getInstance()->select3DSpace();
	glPopMatrix();

	if(++time3%PlaySpeed==0)
		iter3++;

	return false;
}

bool CEffects::fscanftalk(float x, float y, float wid, float hei)
{
	int PlaySpeed =420;
	glPushMatrix();
	CPlateForm::getInstance()->select2DSpace(); 
	static auto iter4= allTexTree["fscanf司机"].begin();
	static int time4 = 0;
	if (iter4 == allTexTree["fscanf司机"].end())
	{
		iter4 = allTexTree["fscanf司机"].begin();
		return true;
	}
	glEnable(GL_TEXTURE_2D);
	glEnable(GL_BLEND);
	glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
	glBindTexture(GL_TEXTURE_2D, (*iter4)->getTextureID());
	glBegin(GL_QUADS);
	glTexCoord2f(0, 0);	glVertex2f(x - wid*0.5, y + hei*0.5);
	glTexCoord2f(1, 0);	glVertex2f(x + wid*0.5, y + hei*0.5);
	glTexCoord2f(1, 1); glVertex2f(x + wid*0.5, y - hei*0.5);
	glTexCoord2f(0, 1); glVertex2f(x - wid*0.5, y - hei*0.5);
	glEnd();
	glDisable(GL_TEXTURE_2D);
	glDisable(GL_BLEND);

	glColor4f(1, 1, 1, 1);
	
	CPlateForm::getInstance()->select3DSpace();
	glPopMatrix();

	if (++time4%PlaySpeed == 0)
		iter4++;

	return false;
}



CEffects::~CEffects()
{
	map<string, list<CCTexture*>>::iterator deleteIter;
	for(deleteIter= allTexTree.begin();deleteIter!= allTexTree.end();deleteIter++)
	{
		list<CCTexture*> *Texs =&deleteIter->second;
		Texs->clear();
	}
	allTexTree.clear();
}

#pragma once


class CEffects :public U3D::CUI
{
	map<string, list<CCTexture*>>allTexTree;							//所有纹理树
	U3D::CUI_Label *hint;												//提示信息
	char otherString[256];	
	int state = 0;		
	int state2 = 0;
	bool flicker = true;												//闪动
	static CEffects* instance;											//a?这是啥？

public:
	//带*的是有图片的,xxx是暂时不用的
	static CEffects*getInstance();
	void init();

	bool pickupLoad(char *str = "-正在拾取哦0.0");						//拾取的读条*
	void hintFont(char *str, float x, float y);								//提示的字
	void Describe(float x, float y,char *str = "不知道是什么",float wid = 200, float hei = 60);			//描述*
	void hintNoAxe(float x=640, float y=480);								//提示没有斧头*
	void withNpcDialog(float x, float y, float wid, float hei);					//对话框的锚点在左下角
	void hurtState(int state=0,float x = 640, float y = 480, float wid =550, float hei =350);										//没血状态的特效*
	void beAttackFlicker();												//被攻击*
	void regainState();													//恢复状态的特效*
	void playCompoundAnimate(float x, float y, float wid, float hei);	//播放合成的动画(特效)*
	bool playSlashAnimate(float x,float y,float wid,float hei);			//播放砍击效果
	bool playBloodAnimate(float x, float y, float wid, float hei);		//飙血特效动画*
	void offLimits(float x, float y);									//禁止入内*
	void accelerate();													//加速效果*xxx
	bool mytalk(float x, float y, float wid, float hei);//动画版
	bool fscanftalk(float x, float y, float wid, float hei);
	
	bool disPlayTwinkling(float x, float y, float wid, float hei, GLuint TexId);
	void displayBoard(float x,float y,float wid,float hei, GLuint TexId);	//展示板*
	void setOtherString(char *str) { strcpy(otherString,str);}
	void setDescribe2State(int d) {this->state = d;}

	map<string,list<CCTexture*>>getTexTree() {return allTexTree;}


	CEffects();
	~CEffects();
};

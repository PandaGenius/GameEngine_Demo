#pragma once
 

enum STATE
{
	attack,			//攻击
	prepare,//stand, //准备
	wait,//walk,	//等待
	jump,
	hurt,
	dead,

	PLAY_SPEED = 120
};

	class CPlayer :public U3D::Cobject
	{
	private:
		friend class mySelf;
		friend class CMainScene;
		CParticleSystem*partic;
	private:
		CAnimateModel *axeHand;					//拿斧头的手
		CAnimateModel *knifeHand;				//拿小刀的手
		CAnimateModel *WoodenBowHand;			//拿弓箭的手
		CAnimateModel *WoodenBowHandFire;		//拿弓箭射击的手
		CAnimateModel *TorchHand;				//拿火把的手
		void initAllHand();						//初始化所有的手
	
	private:
		static CPlayer* instance;
		U3D::CBall	*ball;				
		Vector3D MinPoint;
		Vector3D MaxPoint;
		CModel *model;
		//Vector3D *m_look;//朝向的单位向量
		//Vector3D *m_up; //向上的单位向量 
		//Vector3D *m_right;//向右的单位向量;
		Arrow *arrow = NULL;

		SYSTEMTIME sys;
		STATE currentState = hurt;
		Vector3D offsetPos; //下一步步进
		int  Hunger = 100;
		int  Hp = 100;
		int  survivalTime = 0.0f;//存活时间:分钟
		bool IsfirstFire = false;
		bool isIgnite = false;			//是否点燃
		float sp = 1.5f;	//火把上的火旋转速度
		float ax = 0.0f;	//火把上的火X轴角度
		bool isDead = false;

	protected:
		 float JUMP=0;
		 float jump_high=0;
		 int inWhere = 0;	//0:在陆地上，1:在水里
		  
	public:
		static CPlayer*getInstance(); 
		void update();
		void ProcessMouse();
		//set//////////////////////////////////////////////
		static void setCurrentPlayer(CPlayer *player);
		void  setHp(int hp);
		void setHunger(int hunger);
		void setSurvivalTime(int time);
		void setState(STATE state,char *hanName=NULL);
		void setIsFire(bool f){IsfirstFire = f;}
		Vector3D getOffsetPos() { return offsetPos; }

		//get/////////////////////////////////////////////
		SYSTEMTIME getSystemTime();
		int getSurivalTime();
		CPlayer(float wid, float hei, float deep);
		int getHp();
		int getHungr();
		STATE getState() { return currentState; }
		bool getIsFire() { return IsfirstFire;}
		Vector3D getMaxPoint() { return MaxPoint;}
		Vector3D getMinPoint() { return MinPoint;}
		float getJumpHeight() { return jump_high;}
		CAnimateModel*getAxeHand() { return axeHand; }
		CAnimateModel*getknifeHand() { return knifeHand;}
		CAnimateModel*getWoodenBowHand() {return WoodenBowHand;}
		CAnimateModel*getWoodenBowHandFire(){return WoodenBowHandFire;}
		bool IsDead() { return isDead;}

		void InitPlayer();
		void showKnifeHand();
		void showAxeHand();
		void showWoodenBowHand(); 
		void showWoodenBowHandFire();
		void showTorchHand();

		void playWaterAudio();
		void playWalkAudio();

		CPlayer();
		~CPlayer();
	};


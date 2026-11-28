#include "stdafx.h"

CPlayer*CPlayer::instance = NULL;

CPlayer::CPlayer()
{

}

CPlayer::CPlayer(float wid, float hei, float deep)
{
	Camera::getInstance()->upRotate(180);

	havePick = 0;
	objectType = 1;
	initAllHand();
	ArrowPool::getInstance()->init();
	
	ball = new U3D::CBall(Vector3D(-15, 180, 90),2,"res/其他/陨石.png");
	ball->setVisible(0);
	addElement(ball);
	
	partic = new CParticleSystem;
	partic->LoadFromFile(".\\Particle.cfg", "Fire");
	partic->setPosition(-15, 180, 90);
	partic->setVisible(false);
	addElement(partic);
}

//篝火  
void CPlayer::initAllHand()
{
	knifeHand = new CAnimateModel;
	knifeHand->load("res/model/主角/knifeHand.FBX");
	knifeHand->setAnimate(2);
	knifeHand->setAnimSpeed(1);
	knifeHand->setElementName("小刀手");
	knifeHand->setVisible(1);
	
	axeHand = new CAnimateModel;
	axeHand->load("res/model/主角/axeHand.X");
	axeHand->setAnimate(1);
	axeHand->setAnimSpeed(100);
	axeHand->setScale(80, 80, 80);
	axeHand->setElementName("斧头手");
	axeHand->setPosition(Vector3D(0, 50, 15));
	axeHand->setVisible(false);

	WoodenBowHand = new CAnimateModel;
	WoodenBowHand->load("res/model/主角/WoodenBowHand.X");
	WoodenBowHand->setAnimate(0);
	WoodenBowHand->setAnimSpeed(100);
	WoodenBowHand->setScale(300, 300, 300);
	WoodenBowHand->setElementName("弓箭_准备手");
	WoodenBowHand->setPosition(Vector3D(0, -5, 10));
	WoodenBowHand->setVisible(false);

	WoodenBowHandFire = new CAnimateModel;
	WoodenBowHandFire->load("res/model/主角/WoodenBowHandFire.X");
	WoodenBowHandFire->setAnimate(0);
	WoodenBowHandFire->setAnimSpeed(100);
	WoodenBowHandFire->setScale(300, 300, 300);
	WoodenBowHandFire->setElementName("弓箭_发射手");
	WoodenBowHandFire->setPosition(Vector3D(0, -5, 10));
	WoodenBowHandFire->setVisible(false);

	TorchHand = new CAnimateModel;
	TorchHand->load("res/model/主角/TorchHand.X");
	TorchHand->setAnimate(1);
	TorchHand->setAnimSpeed(100);
	TorchHand->setScale(300, 300, 300);
	TorchHand->setElementName("火把手");
	TorchHand->setPosition(Vector3D(0, -5, 5));
	TorchHand->setVisible(false);

	knifeHand->calculateBounds(&MinPoint, &MaxPoint);
	setaabbStop(60, 60, 60, Vector3D(0, 0, 0));
	addElement(knifeHand);
	addElement(axeHand);
	addElement(WoodenBowHand);
	addElement(WoodenBowHandFire);
	addElement(TorchHand);
}

CPlayer*CPlayer::getInstance()
{
	if (instance == NULL)
		instance = new CPlayer;

	return instance;
}

void CPlayer::setCurrentPlayer(CPlayer*player)
{
	instance = player;
}

static bool jianle = false;;
static bool isPress = false;


void CPlayer::update()
{ 
	isDead = Hp <=0?true:false;
	
	//if(!__->isPlayingOver())//这句话的意思是说:如果这个动画播放完了____就干____
	//获取时间,计算生存时间和饥饿度
	
	GetLocalTime(&sys);
	if (sys.wSecond == 59)
		jianle = false;
	else if (sys.wSecond == 0 && !jianle)
	{
		jianle = true;		Hunger -= 10;	survivalTime++; 
	}

	if (!isDead)
	{
		/////////////切换出手的逻辑////////////////////////
		if (Input::getKeyDown('1'))
		{
			showKnifeHand();
		}
		else if (Input::getKeyDown('2'))
		{
			if (U3D::CResouceManage::getInstance()->findResouce("石斧"))
			{
				showAxeHand();
			}
		}
		else if (Input::getKeyDown('3'))
		{
			if (U3D::CResouceManage::getInstance()->findResouce("弓箭"))
			{
				showWoodenBowHand();
				setState(prepare);
			}
		}
		else if (Input::getKeyDown('4'))
		{
			if (U3D::CResouceManage::getInstance()->findResouce("火把"))
				showTorchHand();
		}


		/////////////切换手动画的逻辑////////////////////////
		if (Input::getMouseDown(RButton)) { isPress = true; }
		else isPress = false;


		if (isPress&&currentState != attack)
		{
			if (WoodenBowHand->isVisible())
			{
				showWoodenBowHandFire();
			}
			setState(attack);
		}
		if (axeHand->isVisible())
		{
			if (currentState != prepare && !axeHand->isPlayingOver())
			{
				setState(prepare);
			}
		}
		else if (knifeHand->isVisible())
		{
			if (currentState != prepare && !knifeHand->isPlayingOver())
			{
				setState(prepare);
			}
		}
		else if (WoodenBowHand->isVisible())
		{
			if (currentState != wait && !WoodenBowHand->isPlayingOver())
			{
				setState(wait);
			}
		}
		else if (WoodenBowHandFire->isVisible() &&
			!WoodenBowHand->isVisible() &&
			!WoodenBowHandFire->isPlayingOver())
		{
			{
				showWoodenBowHand();	setState(prepare);
			}
		}
		else if (TorchHand->isVisible())
		{
			if (currentState != prepare && !TorchHand->isPlayingOver())
			{
				setState(prepare);
			}
		}
		if (getPosition().y <= 10)
		{
			inWhere = 1;
			if (CEffects::getInstance()->pickupLoad("-正在装水-"))
			{
				U3D::CResouceManage::getInstance()->addResouce("水");
			}
		}
		else
		{
			inWhere = 0;
		}
		if (Hp<20)
		{
			CEffects::getInstance()->hurtState();
		}

		if (CPlateForm::getInstance()->getEnvironment() == NIGHT)
		{
			if (!U3D::CResouceManage::getInstance()->findResouce("火把"))
			{
				if (CEffects::getInstance()->disPlayTwinkling(1180, 100, 100, 100, CEffects::getInstance()->getTexTree()["闪烁效果"].front()->getTextureID()))
					Hp--;
			}
		}

		////////////火把上的火焰旋转////////////////
		if (isIgnite)
		{
			if (ax >10)
				sp = -1.5;
			else if (ax <= 0)
			{
				sp = 1.5f;
				ax = 0.0f;
				isIgnite = false;
				//ball->setAngleX(0);
			}
			//ball->setAngleX(ax);
			ax += sp;
			Matrix3D rotX;
			rotX.XRotate(ax);
			
			Vector3D _ppp=Vec3TransformCoord(rotX,Vector3D(-15, 180, 90));
			ball->setPosition(_ppp);
			partic->setPosition(_ppp);
		}
	}
	
	if (TorchHand->isVisible())
		partic->setVisible(true);
	else if (!TorchHand->isVisible())
		partic->setVisible(false);
}

void CPlayer::ProcessMouse()
{
	if (CPlateForm::getInstance()->getGameMode() != EDITMODE)
	{
		offsetPos = Vector3D(0, -5,0);
		float Speed = Camera::getInstance()->getMoveSpeed();
		//m_look = &Camera::getInstance()->getLook();
		//m_up = &Camera::getInstance()->getUp();
		//m_right = &Camera::getInstance()->getRight();

		Vector3D poss = Camera::getInstance()->getPosition();

		if (!isDead)
		{
			Vector3D walk_Front;
			Vector3D walk_Back;
			Vector3D walk_left;
			Vector3D walk_right;
			///int where_ = 0;//1:front 2:back 3:left 4:right 

			if (Input::getKeyDown(VK_SPACE) && jump_high == 0)
			{
				JUMP = 5;
			}

			if (jump_high >= 25)
			{
				JUMP = 0;
				jump_high = 0;
			}
			else if (JUMP != 0)
			{
				jump_high += JUMP;
			}
			if (Input::getKey('W'))
			{
				if (inWhere == 0)
					playWalkAudio();
				else if (inWhere == 1)
					playWaterAudio();

				if (Input::getKey(VK_SHIFT))
				{
					//walk_Front = getPosition() - (*m_look)*10; //前进
					walk_Front = getPosition() - Camera::getInstance()->getLook()*10; //前进
					offsetPos.x = Camera::getInstance()->getLook().x *10;
					offsetPos.z = Camera::getInstance()->getLook().z *10;
					U3D::CSceneManage::getInstance()->getCurrentScene()->sceneUseSpeedEffect = true;
				}
				else
				{
					walk_Front = getPosition() - Camera::getInstance()->getLook() * Speed; //前进
					offsetPos.x = Camera::getInstance()->getLook().x * Speed;
					offsetPos.z = Camera::getInstance()->getLook().z * Speed;
					U3D::CSceneManage::getInstance()->getCurrentScene()->sceneUseSpeedEffect = false;
				}
			}
			else if (Input::getKey('S'))
			{
				if (inWhere == 0)
					playWalkAudio();
				else if (inWhere == 1)
					playWaterAudio();

				walk_Back = getPosition() + Camera::getInstance()->getLook()* Speed;//后退
				offsetPos.x = -Camera::getInstance()->getLook().x * Speed;
				offsetPos.z = -Camera::getInstance()->getLook().z * Speed;
			}
			else if (Input::getKey('A'))
			{
				if (inWhere == 0)
					playWalkAudio();
				else if (inWhere == 1)
					playWaterAudio();

				walk_left = getPosition() - Camera::getInstance()->getLook() * Speed;
				offsetPos.x = -Camera::getInstance()->getRight().x * Speed;
				offsetPos.z = -Camera::getInstance()->getRight().z * Speed;
			}
			else if (Input::getKey('D'))
			{
				if (inWhere == 0)
					playWalkAudio();
				else if (inWhere == 1)
					playWaterAudio();

				walk_right = getPosition() + Camera::getInstance()->getLook()* Speed;
				offsetPos.x = +Camera::getInstance()->getRight().x * Speed;
				offsetPos.z = +Camera::getInstance()->getRight().z * Speed;
			}

			Vector3D camera;
			Vector2 mouseDalta;
			static float angleY = 0.0f;
			static float angleX = 0.0f;

			static POINT ptLastPos;
			static bool preState = false;
			bool nowState = false;

			MouseData mouseData;
			if (Input::getMouse(MouseCode::LButton, &mouseData) && mouseData.mousePos.y < 810)
				nowState = true;

			if (nowState && !preState)
			{
				SetCapture(CPlateForm::getInstance()->getHwnd());
				GetCursorPos(&ptLastPos);//获取当前坐标,并记录在点中
			}
			else if (nowState&& preState)
			{
				//按住
				POINT ptCurrentPos = { 0, 0 };//当前鼠标的新坐标
				POINT ptDeltaPos = { 0, 0 }; //每次偏移的差值
				GetCursorPos(&ptCurrentPos);
				ptDeltaPos.x = ptCurrentPos.x - ptLastPos.x;//偏移值=现在的减去上一个点
				ptDeltaPos.y = ptCurrentPos.y - ptLastPos.y;

				mouseDalta.x = -(ptDeltaPos.x / 1280.0f * 100);
				mouseDalta.y = (ptDeltaPos.y / 810.0f * 100);

				angleX = getAngle().x + mouseDalta.y;
				angleY = getAngle().y + mouseDalta.x;
				if (angleX >= 30)
					angleX = 30;
				else if (angleX <= -60)
					angleX = -60;

				setAngleX(angleX);
				setAngleY(angleY);

				Camera::getInstance()->rightRotate(ptDeltaPos.y / 810.f * 100);
				Camera::getInstance()->upRotate(ptDeltaPos.x / 1280.0f * 100);
				SetCursorPos(ptLastPos.x, ptLastPos.y);
			}
			else if (!nowState&&preState)
			{
				//弹起
				ReleaseCapture();
				//ShowCursor(true);
			}
			preState = nowState;

			camera = getPosition() + Camera::getInstance()->getLook() * 30 + Camera::getInstance()->getUp() * 170;
			Camera::getInstance()->setPosition(camera);
			//GLLine3D line;
			//Vector3D centerPos = aabbHit.m_vcCenter;
			//Camera::getInstance()->setplayToCameraLine(line);
		}
		else
		{
			offsetPos = Vector3D(0, 0, 0);
		}
		knifeHand->setPosition(0, 5, -3);
	}
	
}

SYSTEMTIME CPlayer::getSystemTime()
{
	return sys;
}

int CPlayer::getSurivalTime()
{
	return survivalTime;
}

void CPlayer::setSurvivalTime(int time)
{
	this->survivalTime = time;
}

void CPlayer::setHp(int hp)
{
	Hp = hp;
}

void CPlayer::setHunger(int hunger)
{
	Hunger = hunger;
}
int CPlayer::getHp()
{
	return Hp;
}

int CPlayer::getHungr()
{
	return Hunger;
}

void CPlayer::setState(STATE state, char *hanName)
{
	if (currentState == state)
		return;

	currentState = state;
	bool isRepet = false;
	int animateIndex = (int)state;

	if (currentState == attack)
	{
		CPlateForm::getInstance()->m_Audio.ChannelPlay(CPlateForm::getInstance()->m_Audio.LoadFile("res/音效/主场景攻击.mp3", BASS_MUSIC_FX), true);
		IsfirstFire = true;
	}
	else if (currentState != attack)
		IsfirstFire = false;

	switch (state)
	{
	case attack:
		isRepet = false;
		break;
	case prepare:
		isRepet = false;
		break;
	case wait:
		isRepet = false;
	}
	if (knifeHand->isVisible())
	{
		knifeHand->setAnimate(animateIndex);
		knifeHand->setAnimSpeed(1);
		knifeHand->setRepeat(isRepet);
	}
	else if (axeHand->isVisible())
	{
		axeHand->setAnimate(animateIndex);
		axeHand->setAnimSpeed(PLAY_SPEED);
		axeHand->setRepeat(isRepet);
	}
	else if (WoodenBowHand->isVisible())
	{
		WoodenBowHand->setAnimate(animateIndex);
		WoodenBowHand->setAnimSpeed(PLAY_SPEED);
		WoodenBowHand->setRepeat(isRepet);
	}
	else if (WoodenBowHandFire->isVisible())
	{
		WoodenBowHandFire->setAnimate(animateIndex);
		WoodenBowHandFire->setAnimSpeed(PLAY_SPEED);
		WoodenBowHandFire->setRepeat(isRepet);

		Vector3D arrowPos = Camera::getInstance()->getPosition();
		arrowPos.y -= 20.0f;
		Arrow *arrow = ArrowPool::getInstance()->popArrow();
		arrow->set(arrowPos, Camera::getInstance()->getLook(), 30, getAngle());
		arrow->arrow->setPosition(Vector3D(-2.0f, 0, 0));
		U3D::CSceneManage::getInstance()->getCurrentScene()->addObject("一支箭",arrow);
	}

	else if (TorchHand->isVisible())
	{
		if (animateIndex == attack)
			isIgnite = true;
		 
		TorchHand->setAnimate(animateIndex);
		TorchHand->setAnimSpeed(PLAY_SPEED);
		TorchHand->setRepeat(isRepet);
	}


	if (TorchHand->isVisible())
		partic->setVisible(true);
	else if(!TorchHand->isVisible())
		partic->setVisible(false);

}

void CPlayer::InitPlayer()
{
	Hp = 100;
	Hunger = 100;
	survivalTime = 0.0f;
}

void CPlayer::showKnifeHand()
{
	knifeHand->setVisible(true);
	axeHand->setVisible(false);
	WoodenBowHand->setVisible(false);
	WoodenBowHandFire->setVisible(false);
	TorchHand->setVisible(false);

	mySelf::getInstance()->setKnifeHandState(knifeHand->isVisible());
	mySelf::getInstance()->setAxeHandState(axeHand->isVisible());
	mySelf::getInstance()->setWoodenBowHandState(WoodenBowHand->isVisible());
	mySelf::getInstance()->setWoodenBowHandFireState(WoodenBowHandFire->isVisible());
	mySelf::getInstance()->setTorchHandState(TorchHand->isVisible());
}


void CPlayer::showAxeHand()
{
	axeHand->setVisible(true);
	knifeHand->setVisible(false);
	WoodenBowHand->setVisible(false);
	WoodenBowHandFire->setVisible(false);
	TorchHand->setVisible(false);

	mySelf::getInstance()->setKnifeHandState(knifeHand->isVisible());
	mySelf::getInstance()->setAxeHandState(axeHand->isVisible());
	mySelf::getInstance()->setWoodenBowHandState(WoodenBowHand->isVisible());
	mySelf::getInstance()->setWoodenBowHandFireState(WoodenBowHandFire->isVisible());
	mySelf::getInstance()->setTorchHandState(TorchHand->isVisible());
}


void CPlayer::showWoodenBowHand()
{
	WoodenBowHand->setVisible(true);
	axeHand->setVisible(false);
	knifeHand->setVisible(false);
	WoodenBowHandFire->setVisible(false);
	TorchHand->setVisible(false);

	mySelf::getInstance()->setKnifeHandState(knifeHand->isVisible());
	mySelf::getInstance()->setAxeHandState(axeHand->isVisible());
	mySelf::getInstance()->setWoodenBowHandState(WoodenBowHand->isVisible());
	mySelf::getInstance()->setWoodenBowHandFireState(WoodenBowHandFire->isVisible());
	mySelf::getInstance()->setTorchHandState(TorchHand->isVisible());
}

  
void CPlayer::showTorchHand()
{
	TorchHand->setVisible(true);
	WoodenBowHand->setVisible(false);
	axeHand->setVisible(false);
	knifeHand->setVisible(false);
	WoodenBowHandFire->setVisible(false);

	mySelf::getInstance()->setKnifeHandState(knifeHand->isVisible());
	mySelf::getInstance()->setAxeHandState(axeHand->isVisible());
	mySelf::getInstance()->setWoodenBowHandState(WoodenBowHand->isVisible());
	mySelf::getInstance()->setWoodenBowHandFireState(WoodenBowHandFire->isVisible());
	mySelf::getInstance()->setTorchHandState(TorchHand->isVisible());
}

void CPlayer::showWoodenBowHandFire()
{
	WoodenBowHandFire->setVisible(true);
	WoodenBowHand->setVisible(false);
	TorchHand->setVisible(false);
	axeHand->setVisible(false);
	knifeHand->setVisible(false);

	mySelf::getInstance()->setKnifeHandState(knifeHand->isVisible());
	mySelf::getInstance()->setAxeHandState(axeHand->isVisible());
	mySelf::getInstance()->setWoodenBowHandState(WoodenBowHand->isVisible());
	mySelf::getInstance()->setWoodenBowHandFireState(WoodenBowHandFire->isVisible());
	mySelf::getInstance()->setTorchHandState(TorchHand->isVisible());
}

void CPlayer::playWaterAudio()
{
	//CPlateForm::getInstance()->m_Audio.ChannelPlay(CPlateForm::getInstance()->m_Audio.LoadFile("res/音效/主场景水里走.mp3", BASS_MUSIC_FX), true);

}

void CPlayer::playWalkAudio()
{
	//CPlateForm::getInstance()->m_Audio.ChannelPlay(CPlateForm::getInstance()->m_Audio.LoadFile("res/音效/主场景走路声.mp3", BASS_MUSIC_FX), true);
}


CPlayer::~CPlayer()
{
	ArrowPool::getInstance()->~ArrowPool();
}


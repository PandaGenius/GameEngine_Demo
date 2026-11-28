#include "stdafx.h"

CMainScene::CMainScene()
{
	Camera::getInstance()->allVecInit();
	CPlateForm::getInstance()->setGameMode(PLAYING);
 	CPlateForm::getInstance()->setEnvironment(DAYTIME);
	CurrentEnvColor = sColor(1.0f, 1.0f, 1.0f, 1.0f);

	playDayTimeAudio();

	glEnable(GL_LIGHTING);	glEnable(GL_LIGHT0);
	glEnable(GL_FOG);

	for (int i = 0; i <5; ++i)
		walf[i]=NULL;
 
	player = new CPlayer(100, 100, 100);
	enemy = new CEnemy("res/model/主角/NPC.OBJ");
	craft = CraftPool::getInstance()->popCraft();
	
	for (int i = 0; i < 2; ++i)
	{
		fish[i] = new CAnimal("res/model/动物/yu.x");
		fish[i]->setScale(20, 20, 20);
		fish[i]->setPosition(i * 200, i * 200, i * 200);
	}
	
	mogu = new U3D::CModelTree("res/model/建筑/蘑菇.obj");
	mogu->setPosition(100, 900, 100);

	Mine = new U3D::CBuild("res/model/建筑/矿山.obj");
	Mine->setHavePick(0);

		player->setPosition(500,1700,500);
		Vector3D tempMax, tempMin;
		tempMin = player->getMinPoint();
		tempMax = player->getMaxPoint(); 
		player->setAABBCollider(tempMin, tempMax,
						U3D::collider_selector(&CMainScene::Peng),
						U3D::collider_selector(&CMainScene::Exit),
						U3D::collider_selector(&CMainScene::In));
		 
		CPlayer::getInstance()->setCurrentPlayer(player);
		addObject("玩家", player);
		addObject("飞船", craft);
		addObject("NPC", enemy);
		addObject("鱼", fish[0]);
		addObject("鱼", fish[1]);
		addObject("蘑菇", mogu);
		addObject("矿山", Mine);
}

void CMainScene::update()
{ 
		mySelf::getInstance()->myUpdate();
		char *command = CUser::getInstance()->exclude_number(Command);
		if (strcmp(command, "玩家加饥饿") == 0)
		{
			int h = atoi(CUser::getInstance()->reserve_number(Command));
			player->setHunger(player->getHungr() + h);
			destroyCommand();
			CEffects::getInstance()->regainState();
		}
		else if (strcmp(command, "玩家加血") == 0)
		{
			int h = atoi(CUser::getInstance()->reserve_number(Command));
			player->setHp(player->getHp()+h);
			destroyCommand();
			CEffects::getInstance()->regainState();
		}
		char temp[256];
		sprintf(temp, "玩家饥饿度%d", player->getHungr());
		setCommand3(temp);
		sprintf(temp, "玩家血量%d", player->getHp());
		setCommand4(temp);


		if (lastSurvivalTime!= player->getSurivalTime())//一分钟刷新一次
		{
			if (CPlateForm::getInstance()->getEnvironment() == DAYTIME)
				change_speed = -0.3f;
			else
				change_speed = 0.3f;

			CurrentEnvColor += change_speed;
		}
		if (CurrentEnvColor<=0.1f&&CPlateForm::getInstance()->getEnvironment() == DAYTIME)
			CurrentEnvColor = CPlateForm::getInstance()->selectNight();
		else if (CurrentEnvColor >= 1.0f&&CPlateForm::getInstance()->getEnvironment() == NIGHT)
			CurrentEnvColor = CPlateForm::getInstance()->selectDaytime();


		if (!isAddWalf)	//如果没有添加就添加五个狼人，但是不可见
		{
			for (int i = 0; i <5; ++i)
			{
				walf[i] = new CMonster();
				walf[i]->setPosition(rand()%4000+5000,300,rand()%3000+5000);
				walf[i]->setFlag(999);
				if (i == 4)
				{
					walf[i]->setScale(9, 9, 9);
					walf[i]->setVisible(false);
					addObject("异形狼人", walf[i]);
				}
				else
				{
					walf[i]->setScale(4, 4, 4);
					walf[i]->setVisible(false);
					addObject("异形狼人", walf[i]);
				}
			}
			isAddWalf=true;
		} 

		/*if (!qiehuan)
		{
			if(player->getSurivalTime() % 2 == 0 && player->getSurivalTime() != 0)
			{
				ENVIRONMENT tran = CPlateForm::getInstance()->getEnvironment() == DAYTIME ? NIGHT : DAYTIME;
				CPlateForm::getInstance()->setEnvironment(tran);
				qiehuan = true;
			}
		}
		else if (player->getSurivalTime() % 2 != 0 && player->getSurivalTime() != 0)
			qiehuan = false;*/
		 

		if (CPlateForm::getInstance()->getEnvironment() == DAYTIME&&canPlayDayTimeAudio)
		{
			playDayTimeAudio();
			canPlayDayTimeAudio = false;
			canPlayNightAudio = true;
		}
		else if (CPlateForm::getInstance()->getEnvironment() == NIGHT&&canPlayNightAudio)
		{
			playNightAudio();
			canPlayDayTimeAudio = true;
			canPlayNightAudio = false;
		}
		
		lastSurvivalTime = player->getSurivalTime();
		setColor(CurrentEnvColor.r, CurrentEnvColor.g, CurrentEnvColor.b);
	}

	void CMainScene::_draw2D()
	{
		mySelf::getInstance()->myDraw();
		CUI_Manage::_draw();//绘制UI
	}

	void CMainScene::_my2DMsgProc(HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam)
	{
		mySelf::getInstance()->myMsgProc(hWnd, uMsg, wParam, lParam);
	}

	void CMainScene::Peng(U3D::Cobject*other)
	{
		//other->setColor(255, 0, 0);
	}

	void CMainScene::Exit(U3D::Cobject*other)
	{
		//other->setColor(255, 255, 255);
	}

	void CMainScene::In(U3D::Cobject *other)
	{
		static bool tishi = false;
		static int timer = 0;
		static bool showTexiao = false;

/////////////////////////和对象碰撞的逻辑/////////////////////////////////////////////////////////
		if(other->getHavePick()==1)//能拾取
		{
			Vector3D worldPoint = other->getPosition();
			Vector3D _2DPOINT=Camera::getInstance()->_3DP_TO_2DP(worldPoint);
			if (strcmp(other->getName(), "矿山") == 0) 
				CEffects::getInstance()->Describe(_2DPOINT.x, _2DPOINT.y,"矿石和碳粉");
			else
				CEffects::getInstance()->Describe(_2DPOINT.x, _2DPOINT.y, other->getName());
	
			if (CEffects::getInstance()->pickupLoad())
			{
				other->setpickUpState(PICK_OVER);
				other->setHavePick(0);
			}
		}

		else if (strcmp(other->getName(),"苹果树") == 0 ||
			strcmp(other->getName(), "棕榈") == 0 ||
			strcmp(other->getName(), "松树") == 0)
		{
			if (CPlayer::getInstance()->getState() == attack)
			{
				if (CPlayer::getInstance()->getIsFire())
				{
					if (CPlayer::getInstance()->getAxeHand()->isVisible())
					{
						showTexiao = true;
						int HitNum = other->getHitNumber() + 1;
						other->setHitNumber(HitNum);
					}
					else
					{
						tishi = true;
					}
					CPlayer::getInstance()->setIsFire(false);
				}
			} 
		}
		else if (strcmp(other->getName(), "榆树") == 0)
		{
			if (CPlayer::getInstance()->getState() == attack)
			{ 
				if (CPlayer::getInstance()->getIsFire())
				{
					showTexiao = true;
					int HitNum = other->getHitNumber() + 1;
					other->setHitNumber(HitNum);
					CPlayer::getInstance()->setIsFire(false);
				}
			}
		}
		else if (strcmp(other->getName(), "矿山") == 0)
		{
			if (U3D::CResouceManage::getInstance()->findResouce("石斧")&&U3D::CResouceManage::getInstance()->findResouce("火把"))
			{
				if (CPlayer::getInstance()->getState() == attack)
				{
					if (CPlayer::getInstance()->getIsFire())
					{
						int HitNum = other->getHitNumber() + 1;
						other->setHitNumber(HitNum);
						CPlayer::getInstance()->setIsFire(false);
					}
				}
			}
		}

		else if (strcmp(other->getName(), "飞船") == 0)
		{
			if (CDataClass::getInstance()->getRepairDegree() < 100)
			{
				Vector3D worldPoint = other->getPosition();
				Vector3D _2DPOINT = Camera::getInstance()->_3DP_TO_2DP(worldPoint);
				char temp[128];
	
				sprintf(temp, "飞船修复程度%d/100", CDataClass::getInstance()->getRepairDegree());
				CEffects::getInstance()->setOtherString("按E填装能源");
				CEffects::getInstance()->setDescribe2State(1);
				CEffects::getInstance()->Describe(_2DPOINT.x, _2DPOINT.y, temp, 300, 80);

				if (CEffects::getInstance()->pickupLoad("正在填装能源"))
				{
					if (U3D::CResouceManage::getInstance()->findResouce("U能量石"))
					{
						U3D::CResouceManage::getInstance()->minusResouce("U能量石");
						CDataClass::getInstance()->setRepairDegree(CDataClass::getInstance()->getRepairDegree() + rand() % 20 + 30);
					}
					else if (U3D::CResouceManage::getInstance()->findResouce("矿石"))
					{
						U3D::CResouceManage::getInstance()->minusResouce("矿石");
						CDataClass::getInstance()->setRepairDegree(CDataClass::getInstance()->getRepairDegree()+rand() %1+1);
					}
					else if (U3D::CResouceManage::getInstance()->findResouce("碳粉"))
					{
						U3D::CResouceManage::getInstance()->minusResouce("碳粉");
						CDataClass::getInstance()->setRepairDegree(CDataClass::getInstance()->getRepairDegree()+rand()%1+1);
					}
				}
			}
			else
			{
				Vector3D worldPoint = other->getPosition();
				Vector3D _2DPOINT = Camera::getInstance()->_3DP_TO_2DP(worldPoint);
				char temp[128];

				sprintf(temp, ">飞船准备起飞<", CDataClass::getInstance()->getRepairDegree());
				CEffects::getInstance()->setOtherString(">按E键登上飞船<");
				CEffects::getInstance()->setDescribe2State(1);
				CEffects::getInstance()->Describe(_2DPOINT.x, _2DPOINT.y, temp, 300, 80);

				if (CEffects::getInstance()->pickupLoad("正在登上飞船..."))
				{
					gotoFlyScene();
				}
			}
		}

//////////////////////////////////////////////////////////////////////////////////////////////


//////////////特效逻辑////////////////////////////////////////////////////////////////////////
		if (tishi)
		{
			CEffects::getInstance()->hintNoAxe();
			if (++timer %40 == 0)
			{
				timer = 0;
				tishi = false;
			}
		}
		if (showTexiao)
		{
			/*Vector3D tempPos =other->getPosition();
			tempPos.y += 160;
			tempPos=Camera::getInstance()->_3DP_TO_2DP(tempPos);*/
			if (CEffects::getInstance()->playSlashAnimate(640,580,450,350))
			{
				showTexiao = false;
			}
		}
	}

	void CMainScene::playDayTimeAudio()
	{
		CPlateForm::getInstance()->m_Audio.ChannelStop(CPlateForm::getInstance()->m_MusicIndex);
		CPlateForm::getInstance()->m_MusicIndex = CPlateForm::getInstance()->m_Audio.LoadFile("res/音效/主场景白天.mp3", BASS_MUSIC_LOOP);
		CPlateForm::getInstance()->m_Audio.ChannelPlay(CPlateForm::getInstance()->m_MusicIndex, true);
	}

	void CMainScene::playNightAudio()
	{
		CPlateForm::getInstance()->m_Audio.ChannelStop(CPlateForm::getInstance()->m_MusicIndex);
		CPlateForm::getInstance()->m_MusicIndex = CPlateForm::getInstance()->m_Audio.LoadFile("res/音效/主场景夜晚.mp3", BASS_MUSIC_LOOP);
		CPlateForm::getInstance()->m_Audio.ChannelPlay(CPlateForm::getInstance()->m_MusicIndex, true);
	}

	void CMainScene::gotoFlyScene()
	{
		U3D::ChangeScene(flyAwayScene);
	}


	CMainScene::~CMainScene()
	{

	}

	
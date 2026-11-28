#include "stdafx.h"



CMonster::CMonster()
{
	objectType = 1;
	enemy = new CAnimateModel;
	enemy->load("res/model/wolf/wolf.x");
	enemy->setAnimate(0);
	enemy->setAnimSpeed(100);
	enemy->calculateBounds(&minPoint, &maxPoint);
	
	setAABBCollider(minPoint, maxPoint,
		U3D::collider_selector(&CMonster::hit),
		U3D::collider_selector(&CMonster::exit));
	
	setHavePick(0);//不能拾起
	setName("狼人");
	addElement(enemy);
}


//------改变敌人的状态
void CMonster::update()
{ 
	if (CPlateForm::getInstance()->getEnvironment() == DAYTIME)
		setVisible(false);
	else if (CPlateForm::getInstance()->getEnvironment() == NIGHT)
		setVisible(true);

	if (!visible)
		return;

	if (!isDead)
	{
		if (!savefirstPos)
		{
			firstPos = getPosition();
			firstPos.y = U3D::CTerrain::getPixelHeight(firstPos.x, firstPos.z);
			savefirstPos = true;
		}
		float toPlayerDistance = (getPosition() - CPlayer::getInstance()->getPosition()).length();

		if (toPlayerDistance > MAX_ACT_DIST)
		{
			float toFitstPosDist = (getPosition() - firstPos).length();

			if (!isReturnFirstPos)
			{
				if (toFitstPosDist > 2000)
				{
					isReturnFirstPos = true;
				}
			}
			else if (isReturnFirstPos)
			{
				if (toFitstPosDist < 150)
				{
					isReturnFirstPos = false;
				}
			}
			if (hp_enemy > 0)
			{
				if (isReturnFirstPos)
				{
					setstate(enemy_runs);				//追踪主角
					Vector3D pos = (firstPos - getPosition()).Normalize();//敌人到玩家的向量
					dir = pos * 3;																	//控制速度

					float y = U3D::CTerrain::getPixelHeight(getPosition().x + dis.x, getPosition().z + dis.z);
					setPosition(getPosition().x + dir.x, y, getPosition().z + dir.z);
					float angley = atan2f(pos.x, pos.z)*180.0 / GL_PI;								//----转动的角度
					setAngleY(angley);
				}
				else if (!isReturnFirstPos)
				{
					setstate(enemy_walk);
					Vector3D deltaPos = getPosition() - firstPos;
					int dir = deltaPos.operator||(deltaPos);  //在原点的哪边?
					m_distance = (getPosition() - firstPos).length();

					if (m_distance > 200 && dir == -1)
					{
						dirs = 2;
					}
					else if (m_distance > 200 && dir == 1)
					{
						dirs = -2;
					}
					//----敌人当前的方向向量
					dis = getPosition().Normalize();
					dis = dis*dirs;

					float angley = atan2f(dis.x, dis.z)*180.0 / GL_PI;
					setAngleY(angley);

					float y = U3D::CTerrain::getPixelHeight(getPosition().x + dis.x, getPosition().z + dis.z);
					setPosition(getPosition().x + dis.x, y, getPosition().z + dis.z);
				}
			}
		}
		else if (toPlayerDistance < MAX_ACT_DIST)
		{
			if (hp_enemy > 0 && toPlayerDistance > ATTACK_DIST)
			{
				setstate(enemy_runs);												//追踪主角
				Vector3D pos = CPlayer::getInstance()->getPosition() - getPosition();//敌人到玩家的向量
				dir = pos / RUN_VECTOR_SPEED;																	//控制速度
				float y = U3D::CTerrain::getPixelHeight(getPosition().x + dis.x, getPosition().z + dis.z);
				setPosition(getPosition().x + dir.x, y, getPosition().z + dir.z);
				float angley = atan2f(pos.x, pos.z)*180.0 / GL_PI;								//----转动的角度
				setAngleY(angley);
			}
			else if (hp_enemy > 0 && toPlayerDistance < ATTACK_DIST)
			{
				setstate(enemy_attack);

				if (!attack_moment)
				{
					player_hurt = true;
					CPlayer::getInstance()->setHp(CPlayer::getInstance()->getHp() - 3);
					CPlateForm::getInstance()->m_Audio.ChannelPlay(CPlateForm::getInstance()->m_Audio.LoadFile("res/音效/主场景玩家被攻击.mp3", BASS_MUSIC_FX), true);
					attack_moment = true;
				}
			}
			if (HitNumber != lastHitNumber)
			{
				isPlayBloodEffect = true;
				CPlateForm::getInstance()->m_Audio.ChannelPlay(CPlateForm::getInstance()->m_Audio.LoadFile("res/音效/主场景怪受伤.mp3", BASS_MUSIC_FX), true);
			}
			if (isPlayBloodEffect)
			{
				Vector3D _pos = getPosition();
				_pos = Camera::getInstance()->_3DP_TO_2DP(_pos);
				_pos.y -= 120;
				if (CEffects::getInstance()->playBloodAnimate(_pos.x, _pos.y, 100, 100))
				{
					isPlayBloodEffect = false;
				}
			}
			if (getScaleX() > 4 && getScaleY() > 4 && getScaleZ() > 4)
			{
				if (getHitNumber() >=BOSS_MAX_HIT_NUM)
					isDead = true;
			}
			else
			{
				if (getHitNumber() >=MAX_HIT_NUM)
					isDead = true;
			}
		}
		lastHitNumber = HitNumber;
	}
	else if (isDead)
	{
		setstate(enemy_dead);
		if (states == enemy_dead && !enemy->isPlayingOver())
		{
			Release();
			U3D::CResouceManage::getInstance()->addResouce("U能量石");
		}
	}

	if (player_hurt)
	{
		if (++FlickerTime % 10 == 0)
		{
			player_hurt = false; FlickerTime = 0;
		}
		else 
			CEffects::getInstance()->beAttackFlicker();
	}
}

void CMonster::setstate(Statesd newState)
{
	if (states==enemy_attack&&!enemy->isPlayingOver())//一次循环只触发一次的东西
	{
		attack_moment = false;
		enemy->setAnimSpeed(300);
		enemy->setAnimate(states);
		enemy->setRepeat(false);
	}

	if (states == newState)
		return;

	states = newState;
	bool isLoop;
	int animIndex = (int)states;
	switch (states)
	{
	case enemy_walk:
		isLoop = true;
		enemy->setAnimSpeed(80);
		enemy->setAnimate(animIndex);
		enemy->setRepeat(isLoop);
		break;

	case enemy_attack: 
		isLoop = false;
		enemy->setAnimSpeed(300);
		enemy->setAnimate(animIndex);
		enemy->setRepeat(isLoop); 
		break;

	case enemy_dead:
		isLoop = false;
		enemy->setAnimSpeed(200);
		enemy->setAnimate(animIndex);
		enemy->setRepeat(isLoop);
		break;

	case enemy_hitssx:
		isLoop = true;
		enemy->setAnimSpeed(150);
		enemy->setAnimate(animIndex);
		enemy->setRepeat(isLoop);
		break;

	case enemy_runs:
		isLoop = true;
		enemy->setAnimSpeed(150);
		enemy->setAnimate(animIndex);
		enemy->setRepeat(isLoop);
		break;

	case enemy_stands:
		isLoop = false;
		enemy->setAnimSpeed(300);
		enemy->setAnimate(animIndex);
		enemy->setRepeat(isLoop);
		break;
	}
}
 
void CMonster::hit(U3D::Cobject*other)
{
	if (strcmp(other->getName(), "一支箭") == 0)
	{
		other->setActivateState(false);//如果碰到了这支jian，就让他冷冻起来
	}
}


void CMonster::exit(U3D::Cobject*other)
{

}


CMonster::~CMonster()
{


}

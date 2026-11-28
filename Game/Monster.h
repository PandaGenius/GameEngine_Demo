#pragma once

enum WALF
{
	MAX_ACT_DIST = 1000,			//异形的最大追击距离
	RUN_VECTOR_SPEED = 150,			//速度越大越慢
	ATTACK_DIST = 250,				//敌人的攻击距离(将在这个范围内攻击你)

	BOSS_MAX_HIT_NUM = 20,			//boss最大被击数量
	MAX_HIT_NUM=15					//小兵最大被击数量
};

enum Statesd
{
	enemy_walk,
	enemy_attack,
	enemy_dead,
	enemy_hitssx,              //3
	enemy_runs,
	enemy_stands,
};


class CMonster :public U3D::Cobject
{
private:
	bool state = false;
	int m_distance = 0;
	bool isReturnFirstPos = false;						//是否返回出生点
	bool savefirstPos = false;							//是否保存出生点的坐标
	int hp_enemy = 200;    //生命值
	bool  deads = false;
	float dirs =2;
	bool attack_moment = false;						//出发攻击的一瞬间:默认为假
	CAnimateModel *enemy;
	Statesd states=enemy_stands;
	Vector3D firstPos;
	Vector3D dir;
	Vector3D dis;
	Vector3D minPoint;
	Vector3D maxPoint;
	bool isPlayBloodEffect = false;
	bool isDead = false;
	int FlickerTime=0;
	bool player_hurt = false;

public:
	void update();
	void setstate(Statesd newState);
	void sethp(int hp){hp_enemy = hp;}
	int gethp(){return hp_enemy;}
	

	void CMonster::hit(U3D::Cobject*other);
	void CMonster::exit(U3D::Cobject*other);
	~CMonster();
	CMonster();
};


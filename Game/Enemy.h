#pragma once



class CEnemy:public U3D::Cobject
{

protected:
	CAnimateModel *enemy;
	Vector3D maxPoint;
	Vector3D minPoint;

public:
	CEnemy(char *fileName);
	void update();

	CEnemy();
	~CEnemy();
};


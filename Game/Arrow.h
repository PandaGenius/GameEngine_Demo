#pragma once

class Arrow:public U3D::Cobject
{
	float Speed;
	bool  isSavefirstPos = false;
	float distance = 0.0f;

	Vector3D firstPos;
	Vector3D maxPoint;
	Vector3D minPoint;
	Vector3D dir;

public:
	CModel *arrow;
	void update();
	void reset();				//重置这一支箭

	void hit(U3D::Cobject*otherObj);
	void exit(U3D::Cobject*);

	void set(Vector3D InitialPos, Vector3D dir, float Speed,Vector3D angle);
	Arrow(Vector3D InitialPos, Vector3D dir, float Speed, Vector3D angle);
	Arrow();
	~Arrow();
};


class ArrowPool
{
private:
	list<Arrow*>arrowPoolList;
	static ArrowPool *instance;

public:
	static ArrowPool*getInstance();
	Arrow* popArrow();
	void init();
	ArrowPool();
	~ArrowPool();
};
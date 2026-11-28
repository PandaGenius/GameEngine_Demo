#include "stdafx.h"
 

Arrow::Arrow()
{
	objectType = 1;
	arrow = new CModel;
	arrow->load("res/model/主角/一只箭.obj");
	arrow->calculateBounds(&minPoint, &maxPoint);

	setAABBCollider(minPoint, maxPoint,
		U3D::collider_selector(&Arrow::hit),
		U3D::collider_selector(&Arrow::exit));

	set(Vector3D(0,0,0),Vector3D(0,0,1),0,Vector3D(0,0,0));
	addElement(arrow);
}

Arrow::Arrow(Vector3D initPos, Vector3D dir, float speed,Vector3D angle)
{
	objectType = 1;
	
	arrow = new CModel;
	arrow->load("res/model/主角/一只箭.obj");
	arrow->calculateBounds(&minPoint, &maxPoint);
	setAABBCollider(minPoint, maxPoint,
		U3D::collider_selector(&Arrow::hit),
		U3D::collider_selector(&Arrow::exit));

	set(initPos,dir,speed, angle);
	addElement(arrow);
}

void Arrow::set(Vector3D initPos, Vector3D dir, float speed, Vector3D angle)
{
	setPosition(initPos);
	this->dir = dir;
	this->Speed = speed;

	//通过向量来计算角度的···有点问题--;
	//float anglex = 0.0f;
	//float angley = atan2f(dir.x,dir.z)*180.0 / GL_PI;
	//if (dir.z > 0.000000000001f)
	//	anglex = atan2f(dir.y, -dir.z)*180.0 / GL_PI;
	//else if (dir.z < 0)
	//	anglex=atan2f(dir.y, dir.z)*180.0 / GL_PI;

	setAngleX(angle.x-180);
	setAngleY(angle.y);
	setScale(8, 8, 8);
	setName("一支箭");
}


void Arrow::update()
{
	if (!isSavefirstPos)
	{
		firstPos = getPosition();
		isSavefirstPos = true;
	}
	distance = fabs((getPosition() - firstPos).length());
	if (distance > 700)
	{
		isActivate = false;
	}

	setPosition(getPosition()+(dir*Speed));
}

void Arrow::hit(U3D::Cobject*other)
{
	if (strcmp(other->getName(), "异形狼人") == 0)
	{
		other->setHitNumber(other->getHitNumber() + 1);
	}
}


void Arrow::exit(U3D::Cobject*other)
{

}


void Arrow::reset()
{
	dir = Vector3D(0, 0, 1);
	setPosition(Vector3D(0, 0, 0));
	Speed = 0.0f;
	distance = 0.0f;
	isActivate=true;
	isSavefirstPos=false;
}

Arrow::~Arrow()
{
}


ArrowPool*ArrowPool::instance = NULL;

ArrowPool::ArrowPool()
{

}

ArrowPool*ArrowPool::getInstance()
{
	if (instance == NULL)
		instance = new ArrowPool;

	return instance;
}

void ArrowPool::init()
{
	for (int i = 0;i <50;++i)
	{
		Arrow*arrow = new Arrow();
		arrowPoolList.push_back(arrow);
	}
}


Arrow*ArrowPool::popArrow()
{
	Arrow *begin_arrow = *(arrowPoolList.begin());
	arrowPoolList.pop_front();
	arrowPoolList.push_back(begin_arrow);
	return begin_arrow;
}

ArrowPool::~ArrowPool()
{
	list<Arrow*>::iterator d;
	for(d= arrowPoolList.begin();d!= arrowPoolList.end();)
	{
		delete (*d);
		arrowPoolList.erase(d++);
	}
}


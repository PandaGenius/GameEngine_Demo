#include "Engine.h"


namespace U3D
{
	int Cobject::NumNumber = 0;
	
	Cobject::Cobject()
	{
		++NumNumber;
		currentNumber = NumNumber;

		isRelease = false;
		colliderEnable = false;
		memset(name, 0, 50);
		memset(cornerPoint, 0, sizeof(Vector3D) * 8);
	
		sphereHit.Set(Vector3D(0, 0, 0), 0);
		aabbHit.Set(0, 0, 0, Vector3D(0, 0, 0));
		lastAabb.Set(Vector3D(0,0,0), Vector3D(0,0,0));
		aabbHit.Set(10, 10, 10, Vector3D(0, 0, 0));
		aabbStop.Set(100, 100,200, Vector3D(0, 0, 0));

		listener_enter = NULL;
		listener_exit = NULL;
	}
	
	void Cobject::setSphere(float rad, Vector3D centerPos)
	{
		sphereHit.m_radius = rad;
		sphereHit.m_center = centerPos;
		colliderEnable = 1;
	}


void Cobject::colliderWith(Cobject *other)
{
		if (lastAabb.m_vcMin.x == 0 && lastAabb.m_vcMax.x == 0&& lastAabb.m_vcMin.x==0 && lastAabb.m_vcMax.z == 0||
			other->lastAabb.m_vcMin.x == 0 && other->lastAabb.m_vcMax.x == 0&& other->lastAabb.m_vcMin.x == 0 && other->lastAabb.m_vcMax.z == 0)
			return;
		
		//if(CPlateForm::getInstance()->getGameMode()==EDITMODE)
			//Gizmo::drawAABB3D(aabbHit,sColor(1,0,0,0.2));//画出碰撞框
		   
		bool last_intersect = false;//上一个交点
		if (Collider::Intersects(lastAabb, other->lastAabb))
		{
			last_intersect = true;
		}
		if (Collider::Intersects(aabbHit, other->aabbHit))
		{
			if (last_intersect == false && listener_enter != NULL)//只发生一次碰撞，当进入的时候触发的条件
				(this->*listener_enter)(other);
			//else																					//在里面
			//{
			//	if (last_intersect==true&&listener_in != NULL)
			//		(this->*listener_in)(other);
			//}
		}
		else
		{
			if (last_intersect == true &&listener_exit != NULL)
				(this->*listener_exit)(other);
		}
		
// 		if (Collider::Intersects(aabbHit, other->aabbHit))
// 		{
// 			if (listener_in != NULL)
// 				(this->*listener_in)(other);
// 		}

		/*	if (Collider::Intersects(my->aabbHit, other->aabbStop))
			{
				char temp[256];
				sprintf(temp, "旧:%f,%f,%f", my->getPosition().x, my->getPosition().y, my->getPosition().z);
				OutputDebugStringA(temp);

				Vector3D pos = my->getPosition();
				my->setPosition(pos);

				sprintf(temp, "新:%f,%f,%f\n", my->getPosition().x, my->getPosition().y, my->getPosition().z);
				OutputDebugStringA(temp);
			}*/

}

void Cobject::colliderInside(Cobject *other)
{
	if (listener_in != NULL)
			(this->*listener_in)(other);
}

	void Cobject::addElement(CElement*elem)
	{
		if (elem != NULL)
		{
			elem->setParent(this);
			visible_elements.push_back(elem);
		}
	}

	void Cobject::addElement(char*name, CElement*elem)
	{
		elem->setElementName(name);
		if (elem != NULL)
		{
			elem->setParent(this);
			visible_elements.push_back(elem);
		}
	}

	void Cobject::eraseElment(char* name)
	{
		for (auto iter = visible_elements.begin();iter != visible_elements.end();)
		{
			if (strcmp((*iter)->getElementName(), name) == 0)
				visible_elements.erase(iter++);
			else
				iter++;
		}

	}

	void Cobject::addElement_Front(CElement*ele)
	{
		if (ele != NULL)
		{
			ele->setParent(this);
			visible_elements.push_front(ele);
		}
	}


void Cobject::draw(float deltaTime)
{
		if (visible == false)
			return;//如果不可见就不画了

		lastAabb = aabbHit; //矩阵变化前的aabb

		//计算从局部到全局的转换矩阵
		Matrix3D scaleMatrix;
		Matrix3D rotateMatrix;
		Matrix3D transMatrix;
		
		scaleMatrix.Scale(scale.x, scale.y, scale.z);//放缩

		if (flip == true)//水平翻转
			scaleMatrix._11 *= -1;

		Matrix3D tempx, tempy;
		if (!getIsUseRotateMatrix())
		{
			tempy.YRotate(angle.y);
			tempx.XRotate(angle.x);
			rotateMatrix.ZRotate(angle.z);
			rotateMatrix = tempx*tempy*rotateMatrix;
		}
		else if (getIsUseRotateMatrix())
		{
			rotateMatrix =rotate_matrix;
		}

		transMatrix.Translate(pos.x, pos.y, pos.z);//平移
		local_matrix = scaleMatrix*rotateMatrix*transMatrix;

		if (parent == NULL)
		{
			world_color = local_color;
			world_matrix = local_matrix;
		}
		else
		{
			sColor col = parent->getWorldColor();
			world_color.r = local_color.r*col.r;
			world_color.g = local_color.g*col.g;
			world_color.b = local_color.b*col.b;
			world_color.a = local_color.a*col.a;
			world_matrix = local_matrix*parent->getWorldMatrix();
		}
		
		list<CElement*>::iterator iter;
		for (iter = visible_elements.begin(); iter != visible_elements.end(); iter++)
		{
			(*iter)->draw(deltaTime);
		}
	 
		Vector3D ver[8];;
		Vector3D temp = Vec3TransformCoord(world_matrix, Vector3D(0, 0, 0));
		for (int i = 0; i < 8; ++i)
		{
			ver[i] = Vec3TransformCoord(world_matrix, cornerPoint[i]);
		}
		if (strcmp(name, "矿山") == 0)
		{/*不更新*/
		}
		else
		{
			aabbHit.Set(ver);
			sphereHit.Set(aabbHit.m_vcCenter, sphereHit.m_radius);
			aabbStop.Set(aabbStop.length, aabbStop.width, aabbStop.height, temp);
		}

		if (CPlateForm::getInstance()->getGameMode()==EDITMODE)
		{
			/*Vector3D temp1;
			temp1 = Vec3TransformCoord(world_matrix, Vector3D(0,0,0));
			aabb.Set(aabb.length, aabb.width, aabb.height, temp1);*/
			//Gizmo::drawAABB3D(aabbHit.length, aabbHit.width, aabbHit.height, aabbHit.m_vcCenter, sColor(0, 1, 1, 0.2f));
			Gizmo::drawAabbLine(aabbHit,sColor(0, 1, 1,0.5f));
			Gizmo::drawSphere(sphereHit,sColor(0,0,1,0.5));
		
			Vector3D AxisCenter = pos;/* { t._14,t._24,t._34 }*/;
			xAxis.Set(AxisCenter, Vector3D(AxisCenter.x + aabbHit.length, AxisCenter.y, AxisCenter.z));
			yAxis.Set(AxisCenter, Vector3D(AxisCenter.x, AxisCenter.y + aabbHit.height, AxisCenter.z));
			zAxis.Set(AxisCenter, Vector3D(AxisCenter.x, AxisCenter.y, AxisCenter.z + aabbHit.width));

			//动态坐标不容易被拖到,所以编辑模式要拖动尽量用静态坐标
			/*Vector3D AxisCenter = Vector3D(world_matrix.mat[12], world_matrix.mat[13], world_matrix.mat[14]);
			xAxis.Set(AxisCenter, Vector3D(world_matrix.mat[0], world_matrix.mat[1], world_matrix.mat[2]), 100);
			yAxis.Set(AxisCenter, Vector3D(world_matrix.mat[4], world_matrix.mat[5], world_matrix.mat[6]), 100);
			zAxis.Set(AxisCenter, Vector3D(world_matrix.mat[8], world_matrix.mat[9], world_matrix.mat[10]), 100);*/
			Gizmo::drawArrowLine3D(xAxis, sColor(1, 0, 0, 1));
			Gizmo::drawArrowLine3D(yAxis,sColor(0, 1, 0, 1));
			Gizmo::drawArrowLine3D(zAxis, sColor(0, 0, 1, 1));
		}
		
}


void Cobject::drawDebug()
{
	list<CElement*>::iterator iter;
	for (iter = visible_elements.begin(); iter != visible_elements.end(); iter++)
	{
		(*iter)->drawDebug();
	}
}

void Cobject::setaabbStop(float len, float wid, float hei,Vector3D pos)
{
	aabbStop.Set(len, wid, hei, pos);
}


void Cobject::setAABBCollider(float len, float wid, float hei, Vector3D pos, collider_selector fun_enter,collider_selector fun_exit,collider_selector in)
{
	//后面
	//7 6
	//4 5
	//前面
	//3 2
	//0 1
	//LEN:X WID:Z HEI:Y

	this->listener_enter = fun_enter;
	this->listener_exit = fun_exit;
	this->listener_in = in;
	aabbHit.Set(len, wid, hei, getPosition());


	cornerPoint[0] = Vector3D(-len*0.5, -hei*0.5, -wid*0.5);
	cornerPoint[1] = Vector3D(-len*0.5, -hei*0.5, +wid*0.5);
	cornerPoint[2] = Vector3D(-len*0.5, +hei*0.5, -wid*0.5);
	cornerPoint[3] = Vector3D(+len*0.5, -hei*0.5, -wid*0.5);
	cornerPoint[4] = Vector3D(-len*0.5, +hei*0.5, +wid*0.5);
	cornerPoint[5] = Vector3D(+len*0.5, +hei*0.5, -wid*0.5);
	cornerPoint[6] = Vector3D(+len*0.5, -hei*0.5, +wid*0.5);
	cornerPoint[7] = Vector3D(+len*0.5, +hei*0.5, +wid*0.5);

	colliderEnable = 1;
	// 	//前面
	// 	cornerPoint[0] ={ pos.x - halfLen,pos.y - halfHei,pos.z + halfWid };
	// 	cornerPoint[1] = { pos.x+halfLen,pos.y - halfHei,pos.z + halfWid };
	// 	cornerPoint[2] = { pos.x + halfLen,pos.y +halfHei,pos.z + halfWid };
	// 	cornerPoint[3] = { pos.x - halfLen,pos.y + halfHei,pos.z + halfWid };
	// 	//后面
	// 	cornerPoint[4] = { pos.x - halfLen,pos.y - halfHei,pos.z -halfWid };
	// 	cornerPoint[5] = { pos.x + halfLen,pos.y - halfHei,pos.z -halfWid };
	// 	cornerPoint[6] = { pos.x + halfLen,pos.y + halfHei,pos.z -halfWid };
	// 	cornerPoint[7] = { pos.x - halfLen,pos.y + halfHei,pos.z -halfWid };
}


void Cobject::setAABBCollider(Vector3D vmin, Vector3D vmax,
	collider_selector fun_enter, collider_selector fun_exit, collider_selector listener_in)
{
	colliderEnable = true;
	aabbHit.Set(vmin, vmax);
	//aabb.Set(vmin,vmax);

	float len = (vmax - vmin).x;
	float hei = (vmax - vmin).y;
	float wid = (vmax - vmin).z;

	//具体看老师怎么说
	cornerPoint[0] = Vector3D(vmin.x, vmin.y, vmin.z);
	cornerPoint[1] = Vector3D(vmin.x, vmin.y, vmax.z);
	cornerPoint[2] = Vector3D(vmin.x, vmax.y, vmin.z);
	cornerPoint[3] = Vector3D(vmax.x, vmin.y, vmin.z);
	cornerPoint[4] = Vector3D(vmax.x, vmax.y, vmin.z);
	cornerPoint[5] = Vector3D(vmax.x, vmin.y, vmax.z);
	cornerPoint[6] = Vector3D(vmin.x, vmax.y, vmax.z);
	cornerPoint[7] = Vector3D(vmax.x, vmax.y, vmax.z);

	Vector3D temp;
	temp = aabbHit.m_vcCenter;
	float radius = (aabbHit.m_vcMax - aabbHit.m_vcMin).length()*0.5;
	sphereHit.Set(temp, radius);

	this->listener_enter = fun_enter;
	this->listener_exit = fun_exit;
	this->listener_in = listener_in;

}



GLAABB3D Cobject::getAABB()
{
	//&coBox=colliderBox;

	Vector3D ver[8];
	GLAABB3D coBox(Vector3D(-99999,-99999,-99999),Vector3D(99999,99999,99999));
	
	for (int i = 0;i < 8;++i)
	{
		ver[i]=Vec3TransformCoord(world_matrix,cornerPoint[i]);

		if (coBox.m_vcMin.x > ver[i].x)
			coBox.m_vcMin.x = ver[i].x;

		if (coBox.m_vcMin.y > ver[i].y)
			coBox.m_vcMin.y = ver[i].y;

		if (coBox.m_vcMin.z > ver[i].z)
			coBox.m_vcMin.z = ver[i].z;

		if (coBox.m_vcMax.x< ver[i].x)
			coBox.m_vcMax.x = ver[i].x;

		if (coBox.m_vcMax.y < ver[i].y)
			coBox.m_vcMax.y = ver[i].y;

		if (coBox.m_vcMax.z <ver[i].z)
			coBox.m_vcMax.z = ver[i].z;

	}

	return coBox;
}

aiScene *Cobject::GetScene()
{
	list<CElement*>::iterator iter;
	if (visible_elements.size() == 1)
	{
		iter = visible_elements.begin();
		return static_cast<CModel*>(*iter)->getAiScene(); 
	}

	return NULL;
}


void Cobject::CollisionDifference()
{
 	if (visible == false)
 		return;
 
 	lastAabb = aabbHit;
 	//计算从局部到全局的转换矩阵
 	Matrix3D scaleMatrix;
 	Matrix3D rotateMatrixX;
 	Matrix3D rotateMatrixY;
 	Matrix3D rotateMatrixZ;
 	Matrix3D transMatrix;
 
 	//放缩
 	scaleMatrix.Scale(scale.x, scale.y, scale.z);
 	//水平翻转
 	if (flip == true)
 		scaleMatrix._11 *= 1;
 	//旋转
 	
 	rotateMatrixY.YRotate(angle.y);
 	rotateMatrixX.XRotate(angle.x);
 	rotateMatrixZ.ZRotate(angle.z);
 
 
 	//平移
 	transMatrix.Translate(pos.x, pos.y, pos.z);
 	local_matrix = scaleMatrix*rotateMatrixY*rotateMatrixX*rotateMatrixZ*transMatrix;
 
 	if (parent == NULL)
 	{
 		world_color = local_color;
 		world_matrix = local_matrix;
 	}
 	else
 	{
 		sColor col = parent->getWorldColor();
 		world_color.r = local_color.r*col.r;
 		world_color.g = local_color.g*col.g;
 		world_color.b = local_color.b*col.b;
 		world_color.a = local_color.a*col.a;
 		world_matrix = local_matrix*parent->getWorldMatrix();
 	}
 	//if (isMove)
 	{
 		Vector3D vec[8];
 		for (int i = 0; i < 8; i++)
 		{
 			vec[i]=Vec3TransformCoord(world_matrix,cornerPoint[i]);
 		}
 		this;
 		aabbHit.Set(vec);
 		Vector3D temp;
 		temp = aabbHit.m_vcCenter;
 		float radius =0;
 		radius = (aabbHit.m_vcMax - aabbHit.m_vcMin).length();
 		
 		if (strcmp(this->name, "玩家") == 0)
 		{
 			radius = 128;
 		}
		else if (strcmp(this->name, "矿山") == 0)
		{
			radius*=0.15;
			temp.y -= aabbHit.height*0.5;
			aabbHit.Set(550, 550, 550, aabbHit.m_vcCenter);
		}
		else
 		{
 			radius *= 0.25;//半径是AABB长度的1/4;
 		}
 		sphereHit.Set(temp, radius);
 	}
}


GLAABB3D Cobject::getBoundBox()
	{
	GLAABB3D box(Vector3D(-99999,-99999,-99999),Vector3D(99999,99999,99999));

		list<CElement*>::iterator iter;
		for (iter = visible_elements.begin(); iter != visible_elements.end(); iter++)
		{
			GLAABB3D rc = (*iter)->getBoundBox();
			if (box.m_vcMin.x > rc.m_vcMin.x)
				box.m_vcMin.x = rc.m_vcMin.x;

			if (box.m_vcMin.y > rc.m_vcMin.y)
				box.m_vcMin.y = rc.m_vcMin.y;

			if (box.m_vcMin.z > rc.m_vcMin.z)
				box.m_vcMin.z = rc.m_vcMin.z;

			if (box.m_vcMax.x< rc.m_vcMax.x)
				box.m_vcMax.x = rc.m_vcMax.x;

			if (box.m_vcMax.y < rc.m_vcMax.y)
				box.m_vcMax.y = rc.m_vcMax.y;

			if (box.m_vcMax.z < rc.m_vcMax.z)
				box.m_vcMax.z = rc.m_vcMax.z;
		}

		return box;
	}

 
void Cobject::resetCollider()
{
	if (objectType == 1)
	{
		
		Matrix3D scaleMatrix;
		Matrix3D rotateMatrixX;
		Matrix3D rotateMatrixY;
		Matrix3D rotateMatrixZ;
		Matrix3D transMatrix;
		//放缩
		scaleMatrix.Scale(scale.x, scale.y, scale.z);
		//水平翻转
		if (flip == true)
			scaleMatrix._11 *= 1;
		//旋转

		rotateMatrixY.YRotate(angle.y);
		rotateMatrixX.XRotate(angle.x);
		rotateMatrixZ.ZRotate(angle.z);
		//平移
		transMatrix.Translate(pos.x, pos.y, pos.z);
		local_matrix = scaleMatrix*rotateMatrixY*rotateMatrixX*rotateMatrixZ*transMatrix;

		if (parent == NULL)
		{
			world_color = local_color;
			world_matrix = local_matrix;
		}
		else
		{
			sColor col = parent->getWorldColor();
			world_color.r = local_color.r*col.r;
			world_color.g = local_color.g*col.g;
			world_color.b = local_color.b*col.b;
			world_color.a = local_color.a*col.a;
			world_matrix = local_matrix*parent->getWorldMatrix();
		}
	}
	Vector3D ver[8];;
	Vector3D temp = Vec3TransformCoord(world_matrix, Vector3D(0, 0, 0));
	for (int i = 0; i < 8; ++i)
	{
		ver[i] = Vec3TransformCoord(world_matrix, cornerPoint[i]);
	}
	if (strcmp(name, "矿山") == 0)
	{/*不更新*/}
	else
	{
		aabbHit.Set(ver);
		sphereHit.Set(aabbHit.m_vcCenter, sphereHit.m_radius);
		aabbStop.Set(aabbStop.length, aabbStop.width, aabbStop.height, temp);
	}

	//Gizmo::drawAabbLine(aabbStop,sColor(1, 1,0, 0.2f));
	//Gizmo::drawAabbLine(aabbStop, sColor(1,1,0,0.5f));
}



	Cobject::~Cobject()
	{
		list<CElement*>::iterator iter;
		for (iter = visible_elements.begin(); iter != visible_elements.end();)
		{
			delete (*iter);
			visible_elements.erase(iter++);
		}
		visible_elements.clear();
	}

}

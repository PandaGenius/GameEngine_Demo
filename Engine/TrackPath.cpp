#include "Engine.h"

int CTrackPath::id=0;
CTrackPath::CTrackPath(PathType type)
{
	_id=id;
	id++;
	_type=type;
	_easeType=linear;
	runningTime=0;
	percentage=0;

	time=1.0f;
	isLoop=false;
	isMoveToPath=false;
	isOrientToPath=false;

	target=NULL;
	lookTargetPoint=NULL;

	sel_elm=None;
	sel_index=-1;
}

void CTrackPath::pathControlPointGenerator()
{
	if (_type==Curve)
	{
		int offset = 2;
		controlPoint.resize(path.size()+offset);

		controlPoint[0]=path[0] + (path[0] - path[1]);
		controlPoint[controlPoint.size()-1]=path[path.size()-1] + (path[path.size()-1] - path[path.size()-2]);
		for (int i=0;i<path.size();i++)
			controlPoint[i+1]=path[i];
	}
	else
	{
		controlPoint.resize(path.size());
		for (int i=0;i<path.size();i++)
			controlPoint[i]=path[i];
	}
}


Vector3D CTrackPath::interp(float t)
{
	Vector3D p;
	if (_type==Curve)
	{
		int numSections = controlPoint.size() - 3;
		int currPt = min(floor(t * (float) numSections), numSections - 1);
		float u = t * (float) numSections - (float) currPt;

		Vector3D a = controlPoint[currPt];
		Vector3D b = controlPoint[currPt + 1];
		Vector3D c = controlPoint[currPt + 2];
		Vector3D d = controlPoint[currPt + 3];

		p= ((-a + b * 3.f - c * 3.f + d) * (u * u * u)
			+ (a * 2.f - b * 5.f + c * 4.f - d) * (u * u)
			+ (-a + c) * u
			+ b * 2.f) * .5f;
	}
	else
	{
		int numSections = controlPoint.size() - 1;
		int currPt = min(floor(t * (float) numSections), numSections - 1);
		float u = t * (float) numSections - (float) currPt;

		Vector3D a = controlPoint[currPt];
		Vector3D b = controlPoint[currPt + 1];

		p=a + (b - a) * u;
	}
	return p;
}

float CTrackPath::pathLength()
{
	if (path.size()<=1)
		return 0;

	float pathLength = 0;
	if (_type==Curve)
	{
		Vector3D prevPt = interp(0);
		int SmoothAmount = path.size()*20;
		for (int i = 1; i <= SmoothAmount; i++) 
		{
			float pm = (float) i / SmoothAmount;
			Vector3D currPt = interp(pm);
			pathLength += (currPt-prevPt).length();
			prevPt = currPt;
		}
	}
	else
	{
		Vector3D prevPt = interp(0);
		for (int i = 1; i< path.size();i++)
		{
			float pm = (float) i / (path.size()-1);
			Vector3D currPt = interp(pm);
			pathLength += (currPt-prevPt).length();
			prevPt = currPt;
		}
	}

	return pathLength;
}

void CTrackPath::addNode(Vector3D &point)
{
	path.push_back(point);

	if (path.size() >= 2)
		pathControlPointGenerator();
}

void CTrackPath::delNode(int index)
{
	int i=0;
	vector<Vector3D>::iterator iter;
	for (iter=path.begin();iter!=path.end();iter++)
	{
		if (index==i)
		{
			path.erase(iter);

			if (path.size() >= 2)
				pathControlPointGenerator();

			break;
		}
		i++;
	}
}

void CTrackPath::updateNode(int index,Vector3D &dx,Vector3D &dy)
{
	path[index]+=dx+dy;

	if (path.size() >= 2)
		pathControlPointGenerator();
}

void CTrackPath::setMoveToPath(bool flag)
{
	isMoveToPath=flag;
	if(target!=NULL)
	{
		path.insert(path.begin(),target->getPosition());

		if (path.size() >= 2)
			pathControlPointGenerator();
	}
}


void CTrackPath::drawPath()
{
	glPushAttrib(GL_ENABLE_BIT);
	glDisable(GL_TEXTURE_2D);
	glDisable(GL_LIGHTING);
	
	for (int i=0;i<path.size();i++)
	{
		if (sel_index==i)
		{
			if (sel_elm==SEL_BODY)
			{
				drawNode(path[i],2,sColor(1,0,0,1));

				drawAxis(path[i],Vector3D(1,0,0),sColor(1,0,0,1));
				drawAxis(path[i],Vector3D(0,1,0),sColor(0,1,0,1));
				drawAxis(path[i],Vector3D(0,0,1),sColor(0,0,1,1));
				drawPlane(path[i],Vector3D(5,0,0),Vector3D(0,5,0),sColor(1,0,0,0.4));
				drawPlane(path[i],Vector3D(0,5,0),Vector3D(0,0,5),sColor(0,1,0,0.4));
				drawPlane(path[i],Vector3D(5,0,0),Vector3D(0,0,5),sColor(0,0,1,0.4));
			}
			else if (sel_elm==SEL_X)
			{
				drawAxis(path[i],Vector3D(1,0,0),sColor(1,1,1,1));

				drawNode(path[i],2,sColor(1,1,1,1));
				drawAxis(path[i],Vector3D(0,1,0),sColor(0,1,0,1));
				drawAxis(path[i],Vector3D(0,0,1),sColor(0,0,1,1));
				drawPlane(path[i],Vector3D(5,0,0),Vector3D(0,5,0),sColor(1,0,0,0.4));
				drawPlane(path[i],Vector3D(0,5,0),Vector3D(0,0,5),sColor(0,1,0,0.4));
				drawPlane(path[i],Vector3D(5,0,0),Vector3D(0,0,5),sColor(0,0,1,0.4));
			}
			else if (sel_elm==SEL_Y)
			{
				drawAxis(path[i],Vector3D(0,1,0),sColor(1,1,1,1));

				drawNode(path[i],2,sColor(1,1,1,1));
				drawAxis(path[i],Vector3D(1,0,0),sColor(1,0,0,1));
				drawAxis(path[i],Vector3D(0,0,1),sColor(0,0,1,1));
				drawPlane(path[i],Vector3D(5,0,0),Vector3D(0,5,0),sColor(1,0,0,0.4));
				drawPlane(path[i],Vector3D(0,5,0),Vector3D(0,0,5),sColor(0,1,0,0.4));
				drawPlane(path[i],Vector3D(5,0,0),Vector3D(0,0,5),sColor(0,0,1,0.4));
			}
			else if (sel_elm==SEL_Z)
			{
				drawAxis(path[i],Vector3D(0,0,1),sColor(1,1,1,1));

				drawNode(path[i],2,sColor(1,1,1,1));
				drawAxis(path[i],Vector3D(1,0,0),sColor(1,0,0,1));
				drawAxis(path[i],Vector3D(0,1,0),sColor(0,1,0,1));
				drawPlane(path[i],Vector3D(5,0,0),Vector3D(0,5,0),sColor(1,0,0,0.4));
				drawPlane(path[i],Vector3D(0,5,0),Vector3D(0,0,5),sColor(0,1,0,0.4));
				drawPlane(path[i],Vector3D(5,0,0),Vector3D(0,0,5),sColor(0,0,1,0.4));
			}
			else if (sel_elm==SEL_XY)
			{
				drawPlane(path[i],Vector3D(5,0,0),Vector3D(0,5,0),sColor(1,1,0,0.4));

				drawNode(path[i],2,sColor(1,1,1,1));
				drawAxis(path[i],Vector3D(1,0,0),sColor(1,0,0,1));
				drawAxis(path[i],Vector3D(0,1,0),sColor(0,1,0,1));
				drawAxis(path[i],Vector3D(0,0,1),sColor(0,0,1,1));
				drawPlane(path[i],Vector3D(0,5,0),Vector3D(0,0,5),sColor(0,1,0,0.4));
				drawPlane(path[i],Vector3D(5,0,0),Vector3D(0,0,5),sColor(0,0,1,0.4));
			}
			else if (sel_elm==SEL_YZ)
			{
				drawPlane(path[i],Vector3D(0,5,0),Vector3D(0,0,5),sColor(1,1,0,0.4));

				drawNode(path[i],2,sColor(1,1,1,1));
				drawAxis(path[i],Vector3D(1,0,0),sColor(1,0,0,1));
				drawAxis(path[i],Vector3D(0,1,0),sColor(0,1,0,1));
				drawAxis(path[i],Vector3D(0,0,1),sColor(0,0,1,1));
				drawPlane(path[i],Vector3D(5,0,0),Vector3D(0,5,0),sColor(1,0,0,0.4));
				drawPlane(path[i],Vector3D(5,0,0),Vector3D(0,0,5),sColor(0,0,1,0.4));
			}
			else if (sel_elm==SEL_XZ)
			{
				drawPlane(path[i],Vector3D(5,0,0),Vector3D(0,0,5),sColor(1,1,0,0.4));

				drawNode(path[i],2,sColor(1,1,1,1));
				drawAxis(path[i],Vector3D(1,0,0),sColor(1,0,0,1));
				drawAxis(path[i],Vector3D(0,1,0),sColor(0,1,0,1));
				drawAxis(path[i],Vector3D(0,0,1),sColor(0,0,1,1));
				drawPlane(path[i],Vector3D(5,0,0),Vector3D(0,5,0),sColor(1,0,0,0.4));
				drawPlane(path[i],Vector3D(0,5,0),Vector3D(0,0,5),sColor(0,1,0,0.4));
			}
		}
		else
		{
			drawNode(path[i],2,sColor(1,1,1,1));
			drawAxis(path[i],Vector3D(1,0,0),sColor(1,0,0,1));
			drawAxis(path[i],Vector3D(0,1,0),sColor(0,1,0,1));
			drawAxis(path[i],Vector3D(0,0,1),sColor(0,0,1,1));
			drawPlane(path[i],Vector3D(5,0,0),Vector3D(0,5,0),sColor(1,0,0,0.4));
			drawPlane(path[i],Vector3D(0,5,0),Vector3D(0,0,5),sColor(0,1,0,0.4));
			drawPlane(path[i],Vector3D(5,0,0),Vector3D(0,0,5),sColor(0,0,1,0.4));
		}

	}
	
	if (path.size() >= 2)
	{
		if (_type==Curve)
		{
			Vector3D prevPt = interp(0);
			int SmoothAmount = path.size()*20;
			for (int i = 1; i <= SmoothAmount; i++)
			{
				float pm = (float) i / SmoothAmount;
				Vector3D currPt = interp(pm);
				//画线
				drawLine(prevPt,currPt,sColor(1,1,0,1));
				prevPt = currPt;
			}
		}
		else
		{
			Vector3D prevPt = interp(0);
			for (int i = 1; i< path.size();i++)
			{
				float pm = (float) i / (path.size()-1);
				Vector3D currPt = interp(pm);
				//画线
				drawLine(prevPt,currPt,sColor(1,1,0,1));
				prevPt = currPt;
			}
		}
	}

	glPopAttrib();

}

void CTrackPath::update(float detlaTime)
{
	if (path.size()<2)
	{
		return;
	}

	Vector3D prePos= target->getPosition();
	if(percentage<=1.0f)
	{
		float t=0;
		if (_easeType==linear)
		{
			t=percentage;
		}
		else if (_easeType==easeInQuad)
		{
			t=percentage * percentage;
		}
		else if (_easeType==easeOutQuad)
		{
			t=-percentage * (percentage - 2);
		}
		else if (_easeType==easeInOutQuad)
		{
			percentage /= 0.5f;
			if (percentage < 1) 
				t=0.5f * percentage * percentage;
			else
			{
				percentage--;
				t=-0.5f * (percentage * (percentage - 2) - 1);
			}
		}
		if (t<0)t=0;
		if (t>1)t=1;
		target->setPosition(interp(t));
	}
	else
	{
		if (isLoop==true)
		{
			runningTime=0;
			percentage=0;
			target->setPosition(interp(percentage));
		}
	}

	if (percentage<=1.0f)
	{
		if (isOrientToPath==true)
		{
			Vector3D lookVec;
			if (percentage==0)
			{
				prePos = interp(percentage);
				Vector3D nextPos = interp((runningTime+detlaTime) / time);
				lookVec = nextPos - prePos;
			}
			else
			{
				lookVec = target->getPosition() - prePos;
			}
			lookVec.Normalize();
			
			Vector3D upVec=Vector3D(0,1,0);
			Vector3D rightVec = lookVec.cross(upVec);
			//target->setRotation(lookVec, rightVec);
		}
		else if (lookTargetPoint!=NULL)
		{
			Vector3D lookVec=*lookTargetPoint-target->getPosition();
			lookVec.Normalize();

			Vector3D upVec=Vector3D(0,1,0);
			Vector3D rightVec = lookVec.cross(upVec);
			//target->setRotation(lookVec,rightVec);
		}
	}
	
	runningTime += detlaTime;
	percentage = runningTime/time;
}

void CTrackPath::inEditor(Camera*editorCamera)
{
	MouseData md;
	if (Input::getMouseDown(LButton,&md))
	{
		GLRay3D &ray= editorCamera->getRayPick(md.mousePos.x,md.mousePos.y);
		
		//选中节点
		if (sel_index==-1)
		{
			float minDistance=1e12;
			Vector3D hitPoint;
			GLSphere node;
			for (int i=0;i<path.size();i++)
			{
				node.Set(path[i],2);
				if (ray.Intersects(node,hitPoint))
				{
					if ((hitPoint-editorCamera->getPosition()).length2q()<minDistance)
					{
						minDistance=(hitPoint-editorCamera->getPosition()).length2q();
						sel_index=i;
						sel_elm=SEL_BODY;
					}
				}
			}
		}

		//选中轴
		if (sel_index==-1)
		{
			float minDistance=1e12;
			Vector3D hitPoint;
			GLLine3D axis;
			for (int i=0;i<path.size();i++)
			{
				//x轴
				axis.Set(path[i],Vector3D(1,0,0),20);
				if (ray.Intersects(axis,hitPoint))
				{
					if ((hitPoint-editorCamera->getPosition()).length2q()<minDistance)
					{
						minDistance=(hitPoint-editorCamera->getPosition()).length2q();
						sel_index=i;
						sel_elm=SEL_X;
					}
				}

				//y轴
				axis.Set(path[i],Vector3D(0,1,0),20);
				if (ray.Intersects(axis,hitPoint))
				{
					if ((hitPoint-editorCamera->getPosition()).length2q()<minDistance)
					{
						minDistance=(hitPoint-editorCamera->getPosition()).length2q();
						sel_index=i;
						sel_elm=SEL_Y;
					}
				}

				//z轴
				axis.Set(path[i],Vector3D(0,0,1),20);
				if (ray.Intersects(axis,hitPoint))
				{
					if ((hitPoint-editorCamera->getPosition()).length2q()<minDistance)
					{
						minDistance=(hitPoint-editorCamera->getPosition()).length2q();
						sel_index=i;
						sel_elm=SEL_Z;
					}
				}
			}
		}

		////选中面
		//if (sel_index==-1)
		//{
		//	float minDistance=1e12;
		//	Vector3D hitPoint;
		//	GLPlane plane;
		//	for (int i=0;i<path.size();i++)
		//	{
		//		//xy面
		//		plane.Set(Vector3D(0,0,1),path[i]);
		//		if (ray.Intersects(plane,5,hitPoint))
		//		{
		//			if ((hitPoint-editorCamera->getPosition()).length()<minDistance)
		//			{
		//				minDistance=(hitPoint-editorCamera->getPosition()).length();
		//				sel_index=i;
		//				sel_elm=SEL_XY;
		//			}
		//		}

		//		//yz面
		//		plane.Set(Vector3D(1,0,0),path[i]);
		//		if (ray.Intersects(plane,5,hitPoint))
		//		{
		//			if ((hitPoint-editorCamera->getPosition()).length()<minDistance)
		//			{
		//				minDistance=(hitPoint-editorCamera->getPosition()).length();
		//				sel_index=i;
		//				sel_elm=SEL_YZ;
		//			}
		//		}

		//		//xz面
		//		plane.Set(Vector3D(0,1,0),path[i]);
		//		if (ray.Intersects(plane,5,hitPoint))
		//		{
		//			if ((hitPoint-editorCamera->getPosition()).length()<minDistance)
		//			{
		//				minDistance=(hitPoint-editorCamera->getPosition()).length();
		//				sel_index=i;
		//				sel_elm=SEL_XZ;
		//			}
		//		}
		//	}
		//}
		//
		if (sel_index==-1 && Input::getKey(VK_CONTROL))
		{
			Vector3D p=editorCamera->getPointPick(md.mousePos.x,md.mousePos.y);
			addNode(p);
		}

		if (sel_index!=-1 && sel_elm==SEL_BODY && Input::getKey(VK_SHIFT))
		{
			delNode(sel_index);
			sel_index=-1;
			sel_elm=None;
		}
	}
	else if (Input::getMouse(LButton,&md))
	{
		if (sel_index!=-1)
		{
			if (sel_elm==SEL_BODY)
			{
				updateNode(sel_index,editorCamera->getRight()*md.delta.x,-editorCamera->getUp()*md.delta.y);
			}
			else if (sel_elm==SEL_X)
			{
				Vector3D v=editorCamera->getScreenVector(Vector3D(1,0,0));
				float d=v.dot(Vector3D(1,0,0)*md.delta.x+Vector3D(0,1,0)*md.delta.y);
				updateNode(sel_index,Vector3D(1,0,0)*d,Vector3D(0,0,0));
			}
			else if (sel_elm==SEL_Y)
			{
				Vector3D v=editorCamera->getScreenVector(Vector3D(0,1,0));
				float d=v.dot(Vector3D(1,0,0)*md.delta.x+Vector3D(0,1,0)*md.delta.y);
				updateNode(sel_index,Vector3D(0,1,0)*d,Vector3D(0,0,0));
			}
			else if (sel_elm==SEL_Z)
			{
				Vector3D v=editorCamera->getScreenVector(Vector3D(0,0,1));
				float d=v.dot(Vector3D(1,0,0)*md.delta.x+Vector3D(0,1,0)*md.delta.y);
				updateNode(sel_index,Vector3D(0,0,1)*d,Vector3D(0,0,0));
			}
			else if (sel_elm==SEL_XY)
			{
				Vector3D vx=editorCamera->getScreenVector(Vector3D(1,0,0));
				Vector3D vy=editorCamera->getScreenVector(Vector3D(0,1,0));
				float dx=vx.dot(Vector3D(1,0,0)*md.delta.x+Vector3D(0,1,0)*md.delta.y);
				float dy=vy.dot(Vector3D(1,0,0)*md.delta.x+Vector3D(0,1,0)*md.delta.y);

				updateNode(sel_index,Vector3D(1,0,0)*dx,Vector3D(0,1,0)*dy);
			}
			else if (sel_elm==SEL_YZ)
			{
				Vector3D vy=editorCamera->getScreenVector(Vector3D(0,1,0));
				Vector3D vz=editorCamera->getScreenVector(Vector3D(0,0,1));
				float dy=vy.dot(Vector3D(1,0,0)*md.delta.x+Vector3D(0,1,0)*md.delta.y);
				float dz=vz.dot(Vector3D(1,0,0)*md.delta.x+Vector3D(0,1,0)*md.delta.y);

				updateNode(sel_index,Vector3D(0,1,0)*dy,Vector3D(0,0,1)*dz);
			}
			else if (sel_elm==SEL_XZ)
			{
				Vector3D vx=editorCamera->getScreenVector(Vector3D(1,0,0));
				Vector3D vz=editorCamera->getScreenVector(Vector3D(0,0,1));
				float dx=vx.dot(Vector3D(1,0,0)*md.delta.x+Vector3D(0,1,0)*md.delta.y);
				float dz=vz.dot(Vector3D(1,0,0)*md.delta.x+Vector3D(0,1,0)*md.delta.y);

				updateNode(sel_index,Vector3D(1,0,0)*dx,Vector3D(0,0,1)*dz);
			}
		}
	}

	else if (Input::getMouseUp(LButton))
	{
		sel_index=-1;
		sel_elm=None;
	}

	drawPath();
	if (lookTargetPoint!=NULL)
	{
		drawNode(*lookTargetPoint,4,sColor(1,0,1,1));
	}
	/*if (target!=NULL)
	{
		drawAxis(target->getPosition(), target->getRight(), sColor(1, 0, 0, 1));
		drawAxis(target->getPosition(), target->getUp(), sColor(0, 1, 0, 1));
		drawAxis(target->getPosition(), target->getLook(), sColor(0, 0, 1, 1));
	}*/
}

void CTrackPath::drawLine(Vector3D startPoint,Vector3D endPoint,sColor color)
{
	glLineWidth(2.0f);
	glColor3fv(color.color);

	glBegin(GL_LINES);
	glVertex3f(startPoint.x,startPoint.y,startPoint.z);
	glVertex3f(endPoint.x,endPoint.y,endPoint.z);
	glEnd();

	glLineWidth(1.0f);
	glColor4f(1,1,1,1);

}

void CTrackPath::drawNode(Vector3D center,float radius,sColor color)
{
	float dtor = GL_PI/180.0f;
	int dphi = 10; //纬度
	int dtheta = 10; //经度

	glColor3fv(color.color);

	glBegin(GL_TRIANGLE_STRIP);
	for (int phi=0; phi <=180-dphi; phi += dphi)
	{
		for (int theta=0; theta<=360-dtheta; theta += dtheta)
		{
			glVertex3f(radius*sinf(phi*dtor)*cosf(theta*dtor)+ center.x,
						radius*cosf(phi*dtor)+ center.y,
						radius*sinf(phi*dtor)*sinf(theta*dtor)+ center.z);

			glVertex3f(radius*sinf((phi+dphi)*dtor)*cosf(theta*dtor)+ center.x,
						radius*cosf((phi+dphi)*dtor)+ center.y,
						radius*sinf((phi+dphi)*dtor)*sinf(theta*dtor)+ center.z);

			glVertex3f(radius*sinf(phi*dtor)*cosf((theta-dtheta)*dtor)+ center.x,
						radius*cosf(phi*dtor)+ center.y,
						radius*sinf(phi*dtor)*sinf((theta-dtheta)*dtor)+ center.z);

			if(phi > -180 && phi < 180)
			{
				glVertex3f(radius*sinf((phi+dphi)*dtor)*cosf((theta-dtheta)*dtor)+ center.x,
							radius*cosf((phi+dphi)*dtor)+ center.y,
							radius*sinf((phi+dphi)*dtor)*sinf((theta-dtheta)*dtor)+ center.z);
			}
		}
	}
	glEnd();
	
	glColor3f(1,1,1);
}

void CTrackPath::drawAxis(Vector3D originPoint,Vector3D dir,sColor color)
{
	static GLUquadricObj *quadratic=NULL;
	if (quadratic==NULL)
	{
		quadratic=gluNewQuadric();
	}
	
	glLineWidth(2.0f);

	glColor3fv(color.color);
	glBegin(GL_LINES);
	glVertex3f(originPoint.x,originPoint.y,originPoint.z);
	glVertex3f(originPoint.x+dir.x*16,originPoint.y+dir.y*16,originPoint.z+dir.z*16);
	glEnd();

	/*glPushMatrix();
	glTranslatef(originPoint.x+dir.x*16,originPoint.y+dir.y*16,originPoint.z+dir.z*16);
	Matrix3 rotMat= FromToRotation(Vector3D(0,0,1),dir);
	glMultMatrixf(rotMat.mat);
	glTranslatef(0,0,-0.3f);
	gluCylinder(quadratic,0.6f,0.0f,2.25f,32,32);
	glPopMatrix();*/
	

	glLineWidth(1.0f);
	glColor3f(1,1,1);
}

void CTrackPath::drawPlane(Vector3D originPoint,Vector3D dirX,Vector3D dirY,sColor color)
{
	glColor4fv(color.color);
	glDisable(GL_CULL_FACE);
	if (color.color[3]<1)
	{
		glEnable(GL_BLEND);
		glBlendFunc(GL_SRC_ALPHA,GL_ONE_MINUS_SRC_ALPHA);
	}

	glBegin(GL_QUADS);
	glVertex3f(originPoint.x,originPoint.y,originPoint.z);
	glVertex3f(originPoint.x+dirX.x,originPoint.y+dirX.y,originPoint.z+dirX.z);
	glVertex3f(originPoint.x+dirX.x+dirY.x,originPoint.y+dirX.y+dirY.y,originPoint.z+dirX.z+dirY.z);
	glVertex3f(originPoint.x+dirY.x,originPoint.y+dirY.y,originPoint.z+dirY.z);
	glEnd();

	glColor4f(color.color[0],color.color[1],color.color[2],1);

	glBegin(GL_LINE_LOOP);
	glVertex3f(originPoint.x,originPoint.y,originPoint.z);
	glVertex3f(originPoint.x+dirX.x,originPoint.y+dirX.y,originPoint.z+dirX.z);
	glVertex3f(originPoint.x+dirX.x+dirY.x,originPoint.y+dirX.y+dirY.y,originPoint.z+dirX.z+dirY.z);
	glVertex3f(originPoint.x+dirY.x,originPoint.y+dirY.y,originPoint.z+dirY.z);
	glEnd();

	glColor4f(1,1,1,1);
	glDisable(GL_BLEND);
	glEnable(GL_CULL_FACE);
}

void CTrackPath::save()
{
	char fileName[20];
	sprintf(fileName,"%d.txt",id);
	FILE *file=fopen(fileName,"w");

	int i=0;
	if (isMoveToPath)
		i++;

	for (;i<path.size();i++)
	{
		fprintf(file,"%f %f %f\n",path[i].x,path[i].y,path[i].z);
	}

	fclose(file);
}

void CTrackPath::load()
{
	char fileName[20];
	sprintf(fileName,"%d.txt",id);
	FILE *file=fopen(fileName,"r");
	if (file!=NULL)
	{
		Vector3D point;
		while (true)
		{
			int fp=fscanf(file,"%f %f %f\n",&point.x,&point.y,&point.z);
			if (fp==-1)
			{
				break;
			}
			path.push_back(point);
		}
	}
	else
	{
		return;
	}

	fclose(file);

	if (path.size()>=2)
	{
		pathControlPointGenerator();
	}
}

CTrackPath::~CTrackPath(void)
{
}

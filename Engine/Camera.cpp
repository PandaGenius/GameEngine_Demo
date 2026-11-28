#include "Engine.h"


Camera *Camera::instance = NULL;


Camera::Camera()
{
	m_pos = { 0,0,0 };
	m_look = { 0,0,-1 };
	m_up = { 0,1,0 };
	m_right = { 1,0,0 };

	playToCameraLine.Set(Vector3D(0,0,0), Vector3D(0,-1,-1), 0);

	//FILE *file;
	//sprintf(Path, "CameraPosition/%s.txt", "MyCamera");
	//fopen_s(&file, Path, "r");
	//if (file == NULL)
	//	_mkdir("CameraPosition");
	//else
	//{
	//	int i = 0;
	//	while (1)
	//	{
	//		int flag=fscanf_s(file, "%f", &ViewMatrix.mat[i]);
	//		if (flag == -1)
	//			break;
	//		++i;
	//	}
	//}
	//if (file)
	//	fclose(file);
}

void Camera::allVecInit()
{
	m_look = { 0,0,-1 };
	m_up = { 0,1,0 };
	m_right = { 1,0,0 };
}


Camera*Camera::getInstance()
{
	if (instance == NULL)
		instance = new Camera;

	return instance;
}

void Camera::update()
{
	ViewMatrix = getViewMatrix();
	glMultMatrixf(ViewMatrix.mat);
}

void Camera::strafe(float units)
{
	m_pos += m_right*units;
}


void Camera::fly(float units)
{
	m_pos += m_up*units;
}


void Camera::walk(float units)
{
	m_pos += m_look*units;
}



//绕right向量旋转
void Camera::rightRotate(float angle)
{
	static GLfloat currPitchAng = 0.f;//当前的角度
	
	GLfloat upMax =60.0f;//往上看最多60度
	GLfloat downMax = 30.0f;//往下看最多30度

	currPitchAng += angle;

	if (currPitchAng < -upMax)
	{
		angle = angle - currPitchAng - upMax;
		currPitchAng = -upMax;
	}
	else if (currPitchAng > downMax)
	{
		angle = angle - currPitchAng + downMax;
		currPitchAng = downMax;
	}
	
	Matrix3D transform_matrix;
	transform_matrix = MatrixRotationAxis(m_right, angle);
	m_up = Vec3TransformNormal(transform_matrix, m_up);
	m_look = Vec3TransformNormal(transform_matrix, m_look);
}

// 以up向量旋转
void Camera::upRotate(float angle)
{
	Matrix3D transform_matrix;
	transform_matrix = YRotate(angle);
	m_right = Vec3TransformNormal(transform_matrix, m_right);
	m_look = Vec3TransformNormal(transform_matrix, m_look);
}



// 以look向量旋转
void Camera::lookRotate(float angle)
{
	Matrix3D transform_matrix;
	transform_matrix = MatrixRotationAxis(m_look, angle);
	m_up = Vec3TransformNormal(transform_matrix, m_up);
	m_right = Vec3TransformNormal(transform_matrix, m_right);
}


Matrix3D Camera::getViewMatrix()
{
	m_look = m_look.Normalize();
	Vector3D lookInv =-m_look;

	m_up = lookInv.cross(m_right);
	m_up = m_up.Normalize();

	m_right = m_up.cross(lookInv);
	m_right = m_right.Normalize();

	float x = -m_right.dot(m_pos);
	float y = -m_up.dot(m_pos);
	float z = -lookInv.dot(m_pos);

	Matrix3D res;
	res.mat[0] = m_right.x; res.mat[1] = m_up.x; res.mat[2] = lookInv.x; res.mat[3] = 0;
	res.mat[4] = m_right.y; res.mat[5] = m_up.y; res.mat[6] = lookInv.y; res.mat[7] = 0;
	res.mat[8] = m_right.z; res.mat[9] = m_up.z; res.mat[10] = lookInv.z; res.mat[11] = 0;
	res.mat[12] = x; res.mat[13] = y; res.mat[14] = z; res.mat[15] = 1;


	return res;
}


void Camera::setViewMatrix(Matrix3D viweMatrix)
{
	this->ViewMatrix= viweMatrix;
}


void Camera::Mouse()
{
 	//static POINT ptLastPos;
 	//static bool preState = false;
 	//bool nowState = false;
 
 	//MouseData mouseData;
 	//if (Input::getMouse(MouseCode::LButton, &mouseData)&& mouseData.mousePos.y<810)
 	//	nowState = true;

 	//if (nowState && !preState)
 	//{
 	//	SetCapture(CPlateForm::getInstance()->getHwnd());
 	//	//ShowCursor(false);
 	//	GetCursorPos(&ptLastPos);//获取当前坐标,并记录在点中
 	//}
 
 	//else if (nowState&& preState)
 	//{ 
 	//	//按住
 	//	POINT ptCurrentPos = { 0, 0 };//当前鼠标的新坐标
 	//	POINT ptDeltaPos = { 0, 0 }; //每次偏移的差值
 	//	GetCursorPos(&ptCurrentPos);
 	//	ptDeltaPos.x = ptCurrentPos.x - ptLastPos.x;//偏移值=现在的减去上一个点
 	//	ptDeltaPos.y = ptCurrentPos.y - ptLastPos.y;
 
 	//	mouseDalta.x = -(ptDeltaPos.x / 1280.0f * 100);
 	//	mouseDalta.y = (ptDeltaPos.y / 810.0f * 100);
 	//
 	//	rightRotate(ptDeltaPos.y / 810.f * 100);
 	//	upRotate(ptDeltaPos.x / 1280.0f * 100);
 	//	SetCursorPos(ptLastPos.x, ptLastPos.y);
 
 	//}
 
 	//else if (!nowState&&preState)
 	//{
 	//	//弹起
 	//	mouseDalta = Vector2(0, 0);
 	//	ReleaseCapture();
 	//	//ShowCursor(true);
 	//}
 	//
 	//preState = nowState;
}

void Camera::Key()
{

	if (GetAsyncKeyState('W'))
	{
		walk(MoveSpeed);
	}
	if (GetAsyncKeyState('S'))
	{
		walk(-MoveSpeed);
	}

	if (GetAsyncKeyState('A'))
	{
		strafe(-MoveSpeed);
	}
	if (GetAsyncKeyState('D'))
	{
		strafe(MoveSpeed);
	}
}


void Camera::getFrustrum(GLPlane *p)
{
	Matrix3D proj; //投影矩阵
	glGetFloatv(GL_PROJECTION_MATRIX, proj.mat);

	//视图矩阵*投影矩阵
	Matrix3D clip = ViewMatrix*proj;

	//取负将法线朝外
	//提取右面的平面方程系数
	p[0].m_vcN.x = -(clip.mat[3] - clip.mat[0]);
	p[0].m_vcN.y = -(clip.mat[7] - clip.mat[4]);
	p[0].m_vcN.z = -(clip.mat[11] - clip.mat[8]);
	p[0].m_fD = -(clip.mat[15] - clip.mat[12]);


	//提取左面的平面方程系数
	p[1].m_vcN.x = -(clip.mat[3] + clip.mat[0]);
	p[1].m_vcN.y = -(clip.mat[7] + clip.mat[4]);
	p[1].m_vcN.z = -(clip.mat[11] + clip.mat[8]);
	p[1].m_fD = -(clip.mat[15] + clip.mat[12]);


	//提取下面的平面方程系数
	p[2].m_vcN.x = -(clip.mat[3] + clip.mat[1]);
	p[2].m_vcN.y = -(clip.mat[7] + clip.mat[5]);
	p[2].m_vcN.z = -(clip.mat[11] + clip.mat[9]);
	p[2].m_fD = -(clip.mat[15] + clip.mat[13]);


	//提取上面的平面方程系数
	p[3].m_vcN.x = -(clip.mat[3] - clip.mat[1]);
	p[3].m_vcN.y = -(clip.mat[7] - clip.mat[5]);
	p[3].m_vcN.z = -(clip.mat[11] - clip.mat[9]);
	p[3].m_fD = -(clip.mat[15] - clip.mat[13]);


	//提取远面的平面方程系数
	p[4].m_vcN.x = -(clip.mat[3] - clip.mat[2]);
	p[4].m_vcN.y = -(clip.mat[7] - clip.mat[6]);
	p[4].m_vcN.z = -(clip.mat[11] - clip.mat[10]);
	p[4].m_fD = -(clip.mat[15] - clip.mat[14]);


	//提取近面的平面方程系数
	p[5].m_vcN.x = -(clip.mat[3] + clip.mat[2]);
	p[5].m_vcN.y = -(clip.mat[7] + clip.mat[6]);
	p[5].m_vcN.z = -(clip.mat[11] + clip.mat[10]);
	p[5].m_fD = -(clip.mat[15] + clip.mat[14]);


	for (int i = 0; i < 6; i++)
	{
		float fL = p[i].m_vcN.length();//先求出了法向量的模长
		p[i].m_vcN /= fL;				//求法线的单位化和距离的单位化
		p[i].m_fD /= fL;
	}

}

GLPlane*Camera::getFrustrum()
{
	GLPlane *p=new GLPlane[6];

	Matrix3D proj; //投影矩阵
	glGetFloatv(GL_PROJECTION_MATRIX, proj.mat);

	//视图矩阵*投影矩阵
	Matrix3D clip = ViewMatrix*proj;//转成标准视域体

	//取负将法线朝外
	//提取右面的平面方程系数
	p[0].m_vcN.x = -(clip.mat[3] - clip.mat[0]);
	p[0].m_vcN.y = -(clip.mat[7] - clip.mat[4]);
	p[0].m_vcN.z = -(clip.mat[11] - clip.mat[8]);
	p[0].m_fD = -(clip.mat[15] - clip.mat[12]);


	//提取左面的平面方程系数
	p[1].m_vcN.x = -(clip.mat[3] + clip.mat[0]);
	p[1].m_vcN.y = -(clip.mat[7] + clip.mat[4]);
	p[1].m_vcN.z = -(clip.mat[11] + clip.mat[8]);
	p[1].m_fD = -(clip.mat[15] + clip.mat[12]);


	//提取下面的平面方程系数
	p[2].m_vcN.x = -(clip.mat[3] + clip.mat[1]);
	p[2].m_vcN.y = -(clip.mat[7] + clip.mat[5]);
	p[2].m_vcN.z = -(clip.mat[11] + clip.mat[9]);
	p[2].m_fD = -(clip.mat[15] + clip.mat[13]);


	//提取上面的平面方程系数
	p[3].m_vcN.x = -(clip.mat[3] - clip.mat[1]);
	p[3].m_vcN.y = -(clip.mat[7] - clip.mat[5]);
	p[3].m_vcN.z = -(clip.mat[11] - clip.mat[9]);
	p[3].m_fD = -(clip.mat[15] - clip.mat[13]);


	//提取远面的平面方程系数
	p[4].m_vcN.x =- (clip.mat[3] - clip.mat[2]);
	p[4].m_vcN.y = -(clip.mat[7] - clip.mat[6]);
	p[4].m_vcN.z = -(clip.mat[11] - clip.mat[10]);
	p[4].m_fD = -(clip.mat[15] - clip.mat[14]);


	//提取近面的平面方程系数
	p[5].m_vcN.x = -(clip.mat[3] + clip.mat[2]);
	p[5].m_vcN.y = -(clip.mat[7] + clip.mat[6]);
	p[5].m_vcN.z = -(clip.mat[11] + clip.mat[10]);
	p[5].m_fD = -(clip.mat[15] + clip.mat[14]);


	for (int i = 0; i < 6; i++)
	{
		float fL = p[i].m_vcN.length();//先求出了法向量的模长
		p[i].m_vcN /= fL;				//求法线的单位化和距离的单位化
		p[i].m_fD /= fL;
	}

	return p;
}

void Camera::getFrustrum(Vector3D p[8])
{
	//远
	//4 5
	//7 6

	//近
	//0 1
	//3 2

	float zNear = -1;
	float zFar = -3000;

	float fovHalf = tan(45 * 0.5*PI / 180);
	float nearHeiHalf = zNear*fovHalf;
	float nearWidHalf = nearHeiHalf*600.0f / 600.0f;

	float farHeiHalf = zFar*fovHalf;
	float farWidHalf = farHeiHalf*600.0f / 600.0f;

	m_frustumPoints[0] = Vector3D(-nearWidHalf, nearHeiHalf, zNear);
	m_frustumPoints[1] = Vector3D(nearWidHalf, nearHeiHalf, zNear);
	m_frustumPoints[2] = Vector3D(nearWidHalf, -nearHeiHalf, zNear);
	m_frustumPoints[3] = Vector3D(-nearWidHalf, -nearHeiHalf, zNear);

	m_frustumPoints[4] = Vector3D(-farWidHalf, farHeiHalf, zFar);
	m_frustumPoints[5] = Vector3D(farWidHalf, farHeiHalf, zFar);
	m_frustumPoints[6] = Vector3D(farWidHalf, -farHeiHalf, zFar);
	m_frustumPoints[7] = Vector3D(-farWidHalf, -farHeiHalf, zFar);


	Matrix3D invViewMat = MatrixInverse(getViewMatrix());
	for (int i = 0;i < 8;++i)
	{
		m_frustumPoints[i] = Vec3TransformCoord(invViewMat, m_frustumPoints[i]);
	}
	memcpy(p, m_frustumPoints, sizeof(Vector3D) * 8);

}


GLRay3D Camera::getMouseRay(POINT M_pos)
{ 
	Matrix3D proj;
	glGetFloatv(GL_PROJECTION_MATRIX, proj.mat);
	 
	float x = (2 * M_pos.x -1280) /1280.0f;
	float y = (-2 * M_pos.y +810.0f)/810.0f;

	Vector3D tempPos;
	tempPos.x = x / proj._11;
	tempPos.y = y / proj._22;
	tempPos.z = -1;

	tempPos = Vec3TransformNormal(MatrixInverse(getViewMatrix()), tempPos);
	GLRay3D temp;
	temp.Set(Camera::getInstance()->getPosition(), tempPos);

	return temp;

}


GLRay3D &Camera::getRayPick(int winX, int winY)
{
	static GLRay3D ray;
	GLint viewport[4];
	GLdouble view[16];
	GLdouble projection[16];
	GLdouble posX, posY, posZ;

	glGetDoublev(GL_PROJECTION_MATRIX, projection);
	glGetIntegerv(GL_VIEWPORT, viewport);
	for (int i = 0;i<16;i++)
		view[i] = getViewMatrix().mat[i];

	winY = viewport[3] - winY - 1;
	gluUnProject(winX, winY, 0, view, projection, viewport, &posX, &posY, &posZ);

	ray.Set(m_pos, Vector3D(posX - m_pos.x, posY - m_pos.y, posZ - m_pos.z));

	return ray;
}

float Camera::getMoveSpeed()
{return MoveSpeed;}

float Camera::getRotation()
{return RotitionSpeed;}

 

Vector3D Camera::_3DP_TO_2DP(Vector3D worldPoint)
{
	static Vector3D point;
	GLint viewport[4];
	GLdouble view[16];
	GLdouble projection[16];
	GLdouble winX, winY, winZ;

	glGetDoublev(GL_PROJECTION_MATRIX, projection);
	glGetIntegerv(GL_VIEWPORT, viewport);
	for (int i = 0; i < 16; i++)
		view[i] =ViewMatrix.mat[i];

	gluProject(worldPoint.x, worldPoint.y, worldPoint.z, view, projection, viewport, &winX, &winY, &winZ);
	point = Vector3D(winX, viewport[3] - winY - 1, winZ);

	return point;
}



Vector3D &Camera::getScreenVector(Vector3D worldVec)
{
	static Vector3D vec;
	GLint viewport[4];
	GLdouble view[16];
	GLdouble projection[16];
	GLdouble winX1, winY1, winZ1;
	GLdouble winX2, winY2, winZ2;

	glGetDoublev(GL_PROJECTION_MATRIX, projection);
	glGetIntegerv(GL_VIEWPORT, viewport);
	for (int i = 0;i<16;i++)
		view[i] = ViewMatrix.mat[i];

	gluProject(0, 0, 0, view, projection, viewport, &winX1, &winY1, &winZ1);
	gluProject(worldVec.x, worldVec.y, worldVec.z, view, projection, viewport, &winX2, &winY2, &winZ2);
	vec = Vector3D(winX2 - winX1, winY1 - winY2, 0);
	vec.Normalize();
	return vec;
}



Vector3D &Camera::getPointPick(int winX, int winY)
{
	static Vector3D point;
	GLint viewport[4];
	GLdouble view[16];
	GLdouble projection[16];
	GLdouble posX, posY, posZ;

	glGetDoublev(GL_PROJECTION_MATRIX, projection);
	glGetIntegerv(GL_VIEWPORT, viewport);
	for (int i = 0;i<16;i++)
		view[i] = ViewMatrix.mat[i];

	winY = viewport[3] - winY - 1;
	float winZ;
	glReadPixels(winX, winY, 1, 1, GL_DEPTH_COMPONENT, GL_FLOAT, &winZ);
	/*if (winZ>0.9996)
	winZ = 0.9996;*/

	gluUnProject(winX, winY, winZ, view, projection, viewport, &posX, &posY, &posZ);
	point = Vector3D(posX, posY, posZ);

	return point;
}


void Camera::setRotation(Vector3D look, Vector3D right)
{
	m_look = look.Normalize();
	m_right = right.Normalize();
}

Camera::~Camera()
{

}

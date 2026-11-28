#include "Engine.h"

freeCamera* freeCamera::instance = NULL;
bool freeCamera::IsPull = false;

static GLfloat angle = 0.0f;

freeCamera::freeCamera()
{
	m_pos = { 500,100,950 };
	m_look = { 0,0,1 };
	m_up = { 0,1,0 };
	m_right = { 1,0,0 };

	angle = 1.0f;
}

freeCamera::freeCamera(Vector3D pos[4])
{
	m_pos = pos[0];
	m_look = pos[1];
	m_up = pos[2];
	m_right = pos[3];

}

freeCamera* freeCamera::getInstance()
{
	if (instance == NULL)
		instance = new freeCamera;

	return instance;
}


void freeCamera::update()
{

	if (!IsPull)
	{
		Key();
		Mouse();
	}
	else if (IsPull)
	{
		//ShowCursor(TRUE);
		Key();
	}
	//glPushMatrix();

	Matrix3D &viewMatrix = getViewMatrix();
	glMultMatrixf(viewMatrix.mat);
}

void freeCamera::drawFrustum()
{
	Camera::getInstance()->getFrustrum(m_frustumPoints);
	Gizmo::drawFrustum(m_frustumPoints,sColor(0.4f,0.1f,0.2f,0.2f));
}


void freeCamera::strafe(float units)
{
	m_pos += m_right*units;
}



void freeCamera::fly(float units)
{
	m_pos += m_up*units;
}


void freeCamera::walk(float units)
{
	m_pos += m_look*units;
}


//绕right向量旋转
void freeCamera::rightRotate(float angle)
{
	Matrix3D transform_matrix;
	transform_matrix=MatrixRotationAxis(m_right,angle);
	m_up = Vec3TransformNormal(transform_matrix, m_up);
	m_look = Vec3TransformNormal(transform_matrix, m_look);
}

// 以up向量旋转
void freeCamera::upRotate(float angle)
{
	Matrix3D transform_matrix;
	transform_matrix = YRotate(angle);
	m_right = Vec3TransformNormal(transform_matrix, m_right);
	m_look = Vec3TransformNormal(transform_matrix, m_look);
}



// 以look向量旋转
void freeCamera::lookRotate(float angle)
{
	Matrix3D transform_matrix;
	transform_matrix = MatrixRotationAxis(m_look, angle);
	m_up = Vec3TransformNormal(transform_matrix, m_up);
	m_right = Vec3TransformNormal(transform_matrix, m_right);
}


Matrix3D freeCamera::getViewMatrix()
{
	m_look = m_look.Normalize();

	m_up = m_look.cross(m_right);
	m_up = m_up.Normalize();

	m_right = m_up.cross(m_look);
	m_right = m_right.Normalize();

	float x = -m_right.dot(m_pos);
	float y = -m_up.dot(m_pos);
	float z = -m_look.dot(m_pos);

	Matrix3D res;
	res.mat[0] = m_right.x; res.mat[1] = m_up.x; res.mat[2] = m_look.x; res.mat[3] = 0;
	res.mat[4] = m_right.y; res.mat[5] = m_up.y; res.mat[6] = m_look.y; res.mat[7] = 0;
	res.mat[8] = m_right.z; res.mat[9] = m_up.z; res.mat[10] = m_look.z; res.mat[11] = 0;
	res.mat[12] = x; res.mat[13] = y; res.mat[14] = z; res.mat[15] = 1;


	return res;
}



void freeCamera::Mouse()
{
	static POINT ptLastPos;
	static bool preState = false;
	bool nowState = false;
 
	MouseData mouseData;
	if (Input::getMouse(MouseCode::LButton, &mouseData)&& mouseData.mousePos.x <840)
		nowState = true;
	

	if (nowState && !preState)
	{
		SetCapture(CPlateForm::getInstance()->getHwnd());
		ShowCursor(false);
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

		rightRotate(ptDeltaPos.y / 800.0f * 100);
		upRotate(ptDeltaPos.x / 600.0f * 100);
		
		SetCursorPos(ptLastPos.x, ptLastPos.y);
	}

	else if (!nowState&&preState)
	{
		//弹起
		ReleaseCapture();
		ShowCursor(true);
	}

	preState = nowState;

	
}

void freeCamera::Key()
{

	if (GetAsyncKeyState('W'))
	{
		walk(-MOVESPEED);
	}
	if (GetAsyncKeyState('S'))
	{
		walk(MOVESPEED);
	}

	if (GetAsyncKeyState('A'))
	{
		strafe(-MOVESPEED);
	}
	if (GetAsyncKeyState('D'))
	{
		strafe(MOVESPEED);
	}
	if (GetAsyncKeyState('Q'))
	{
		fly(MOVESPEED);
	}
	if (GetAsyncKeyState('F'))
	{
		fly(-MOVESPEED);
	}

}


void freeCamera::VMatMult(GLfloat *mat, Vector3D *vec_c, Vector3D *vec)
{
	GLfloat temp[3];

	temp[0] = mat[0] * vec_c->x + mat[1] * vec_c->y + mat[2] * vec_c->z;
	temp[1] = mat[4] * vec_c->x + mat[5] * vec_c->y + mat[6] * vec_c->z;
	temp[2] = mat[8] * vec_c->x + mat[9] * vec_c->y + mat[10] * vec_c->z;

	vec->x = temp[0];
	vec->y = temp[1];
	vec->z = temp[2];
}



//void CCamera::getFrustrum(GLPlane *p)
//{
//	Matrix3D proj; //投影矩阵
//	glGetFloatv(GL_PROJECTION_MATRIX, proj.mat);
//
//	//视图矩阵*投影矩阵
//	Matrix3D clip = viewMatrix*proj;
//
//	//取负将法线朝外
//	//提取右面的平面方程系数
//	p[0].m_vcN.x = -(clip.mat[3] - clip.mat[0]);
//	p[0].m_vcN.y = -(clip.mat[7] - clip.mat[4]);
//	p[0].m_vcN.z = -(clip.mat[11] - clip.mat[8]);
//	p[0].m_fD = -(clip.mat[15] - clip.mat[12]);
//
//
//	//提取左面的平面方程系数
//	p[1].m_vcN.x = -(clip.mat[3] + clip.mat[0]);
//	p[1].m_vcN.y = -(clip.mat[7] + clip.mat[4]);
//	p[1].m_vcN.z = -(clip.mat[11] + clip.mat[8]);
//	p[1].m_fD = -(clip.mat[15] + clip.mat[12]);
//
//
//	//提取下面的平面方程系数
//	p[2].m_vcN.x = -(clip.mat[3] + clip.mat[1]);
//	p[2].m_vcN.y = -(clip.mat[7] + clip.mat[5]);
//	p[2].m_vcN.z = -(clip.mat[11] + clip.mat[9]);
//	p[2].m_fD = -(clip.mat[15] + clip.mat[13]);
//
//
//	//提取上面的平面方程系数
//	p[3].m_vcN.x = -(clip.mat[3] - clip.mat[1]);
//	p[3].m_vcN.y = -(clip.mat[7] - clip.mat[5]);
//	p[3].m_vcN.z = -(clip.mat[11] - clip.mat[9]);
//	p[3].m_fD = -(clip.mat[15] - clip.mat[13]);
//
//
//	//提取远面的平面方程系数
//	p[4].m_vcN.x = -(clip.mat[3] - clip.mat[2]);
//	p[4].m_vcN.y = -(clip.mat[7] - clip.mat[6]);
//	p[4].m_vcN.z = -(clip.mat[11] - clip.mat[10]);
//	p[4].m_fD = -(clip.mat[15] - clip.mat[14]);
//
//
//	//提取近面的平面方程系数
//	p[5].m_vcN.x = -(clip.mat[3] + clip.mat[2]);
//	p[5].m_vcN.y = -(clip.mat[7] + clip.mat[6]);
//	p[5].m_vcN.z = -(clip.mat[11] + clip.mat[10]);
//	p[5].m_fD = -(clip.mat[15] + clip.mat[14]);
//
//
//	for (int i = 0;i < 6;i++)
//	{
//		float fL = p[i].m_vcN.length();
//		p[i].m_vcN /= fL;
//		p[i].m_fD /= fL;
//	}
//
//}




GLRay3D freeCamera::getMouseRay(POINT M_pos)
{
	Matrix3D proj;
	glGetFloatv(GL_PROJECTION_MATRIX, proj.mat);

	float x = (2 * M_pos.x - 840) / 840.0f; 
	float y = (-2 * M_pos.y +960.0f)/960.0f;

	Vector3D tempPos;
	tempPos.x = x / proj._11;
	tempPos.y = y / proj._22;
	tempPos.z = -1;

	tempPos = Vec3TransformNormal(MatrixInverse(getViewMatrix()), tempPos);
	GLRay3D temp;
	temp.Set(getPosition(), tempPos);

	return temp;
}




void freeCamera::getFrustrum(Vector3D p[8])
{
	//远
	//4 5
	//7 6

	//近
	//0 1
	//3 2

	float zNear = -5;
	float zFar = -1500;

	float fovHalf = tan(45 *0.5*PI / 180);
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


freeCamera::~freeCamera()
{
}

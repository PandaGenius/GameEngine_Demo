#pragma once

#define  MOVESPEED 50
#define  ROTSPEED 1.0f

class freeCamera
{
	Vector3D m_frustumPoints[8];
	static freeCamera *instance;
	
public:
	static bool IsPull;
	static freeCamera* getInstance();
	Vector3D m_pos;//摄像机的坐标位(眼睛的位置)
	Vector3D m_look;//朝向的单位向量
	Vector3D m_up; //向上的单位向量 
	Vector3D m_right;//向右的单位向量;

	void Mouse();
	void Key();

	void strafe(float units);	// 左右平移
	void fly(float units);		// 上下平移
	void walk(float units);		// 前后平移

	void rightRotate(float angle);	// 以right向量旋转
	void upRotate(float angle);		// 以up向量旋转
	void lookRotate(float angle);	// 以look向量旋转

	void VMatMult(GLfloat *mat, Vector3D *vec_c, Vector3D *vec);
	void update();
	void drawFrustum();
		
	Vector3D getPosition() { return m_pos;}
	Matrix3D getViewMatrix();
	void getFrustrum(Vector3D p[8]);
	GLRay3D freeCamera::getMouseRay(POINT M_pos);


	freeCamera(Vector3D pos[4]);//1:m_pos 2:m_look 3:m_up 4:m_right
	freeCamera();
	~freeCamera();
};


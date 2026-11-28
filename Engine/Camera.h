#pragma once


class Camera
{
	//friend class CPlayer;
private:
	 float MoveSpeed=5.0f;
	 float RotitionSpeed;
	//float  rightAngle=0;
	static Camera *instance;
	Matrix3D ViewMatrix;
	Vector3D m_frustumPoints[8];

	Vector3D m_pos;
	Vector3D m_up; //向上的单位向量 
	Vector3D m_right;//向右的单位向量;
	Vector3D m_look;//朝向的单位向量

	GLLine3D playToCameraLine;

protected:
	
public:
	static bool IsPull;//默认为假没有拖动,为真代表在拖动
	static Camera*getInstance();

	void update();
	void Mouse();
	void Key();

	void strafe(float units);	// 左右平移
	void fly(float units);		// 上下平移
	void walk(float units);		// 前后平移

	void rightRotate(float angle);	// 以right向量旋转
	void upRotate(float angle);		// 以up向量旋转
	void lookRotate(float angle);	// 以look向量旋转


	//get//////////////////////
	Vector3D getPosition() { return m_pos; }
	Vector3D getUp() { return m_up; }
	Vector3D getRight() {return m_right;}
	Vector3D getLook() { return m_look; }
	GLRay3D getMouseRay(POINT M_pos);
	Matrix3D getViewMatrix();
	void getFrustrum(Vector3D p[8]);
	void getFrustrum(GLPlane *p);
	GLPlane*getFrustrum();
	float getMoveSpeed();
	float getRotation();
	GLLine3D getPlayToCameraLine() { return playToCameraLine; }

	//set//////////////////////////////////
	void setPosition(Vector3D pos) { this->m_pos = pos; }
	void setViewMatrix(Matrix3D viweMatrix);
	void setplayToCameraLine(GLLine3D playToCameraLine) {this->playToCameraLine = playToCameraLine; }
	void setRotation(Vector3D look,Vector3D right);

	////////////4.0函数///////////////////////////////////
	Vector3D _3DP_TO_2DP(Vector3D worldPoint);
	GLRay3D &getRayPick(int winX, int winY);
	Vector3D & getScreenVector(Vector3D worldVec);
	Vector3D & getPointPick(int winX, int winY);

	void allVecInit();

	Camera();
	~Camera();
};
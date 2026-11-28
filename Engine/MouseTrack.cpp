#include "Engine.h"

CMouseTrack*CMouseTrack::instance = NULL;

Matrix3D CMouseTrack::oldMat;
Matrix3D CMouseTrack::newMat;


CMouseTrack::CMouseTrack()
{

}


CMouseTrack*CMouseTrack::getInstance()
{
	if (instance == NULL)
		instance = new CMouseTrack;
	
	return instance;
}


void CMouseTrack::converPoint(int mouseX, int mouseY, Vector3D &vec)
{
	float adjustWidth = 1.0f / ((800 - 1) * 0.5f);
	float adjustHeight = 1.0f / ((600 - 1) * 0.5f);

	float tempX = (mouseX * adjustWidth) - 1.0f;
	float tempY = 1.0f - (mouseY * adjustHeight);

	float length2 = tempX*tempX + tempY*tempY;
	if (length2 > 1.0f) //半径为1,大于半径的平方
	{
		vec.x = tempX / sqrt(length2);
		vec.y = tempY / sqrt(length2);
		vec.z = 0;
	}
	else
	{
		vec.x = tempX;
		vec.y = tempY;
		vec.z = sqrt(1.0 - length2);
	}
}

void CMouseTrack::click(int mouseX, int mouseY)
{
	converPoint(mouseX, mouseY, clickVec);
}

void CMouseTrack::move(int mouseX, int mouseY)
{
	converPoint(mouseX, mouseY, moveVec);

	Vector3D Perp;
	Perp = clickVec.cross(moveVec);

	char temp[255];
	sprintf(temp, "%f,%f,%f\n", Perp.x, Perp.y, Perp.z);
	//OutputDebugString(temp);

	if (Perp.length() > 1.0e-5)
	{
		//旋转轴/夹角
		rotateQuat.x = Perp.x;
		rotateQuat.y = Perp.y;
		rotateQuat.z = Perp.z;
		rotateQuat.w = clickVec.dot(moveVec);
	}
	else
	{
		rotateQuat.x = 0;
		rotateQuat.y = 0;
		rotateQuat.z = 0;
		rotateQuat.w = 0;
	}
}

Matrix3D CMouseTrack::getRotateMat()
{
	Matrix3D rotateMat;
	float n, s;
	float xs, ys, zs;
	float wx, wy, wz;
	float xx, xy, xz;
	float yy, yz, zz;

	n = (rotateQuat.x * rotateQuat.x) + (rotateQuat.y * rotateQuat.y) +
		(rotateQuat.z * rotateQuat.z) + (rotateQuat.w * rotateQuat.w);
	s = (n > 0.0f) ? (2.0f / n) : 0.0f;

	xs = rotateQuat.x * s;  ys = rotateQuat.y * s;  zs = rotateQuat.z * s;
	wx = rotateQuat.w * xs; wy = rotateQuat.w * ys; wz = rotateQuat.w * zs;
	xx = rotateQuat.x * xs; xy = rotateQuat.x * ys; xz = rotateQuat.x * zs;
	yy = rotateQuat.y * ys; yz = rotateQuat.y * zs; zz = rotateQuat.z * zs;

	//行矩阵(列主序)，在数组中以行放置
	rotateMat.mat[0] = 1.0f - (yy + zz); rotateMat.mat[1] = xy + wz;			rotateMat.mat[2] = xz - wy;			 rotateMat.mat[3] = 0.0f;
	rotateMat.mat[4] = xy - wz;			rotateMat.mat[5] = 1.0f - (xx + zz); rotateMat.mat[6] = yz + wx;			 rotateMat.mat[7] = 0.0f;
	rotateMat.mat[8] = xz + wy;			rotateMat.mat[9] = yz - wx;			rotateMat.mat[10] = 1.0f - (xx + yy); rotateMat.mat[11] = 0.0f;
	rotateMat.mat[12] = 0.0f;			rotateMat.mat[13] = 0.0f;			rotateMat.mat[14] = 0.0f;			 rotateMat.mat[15] = 1.0f;

	return rotateMat;
}

LRESULT  CMouseTrack::MsgProc(HWND hWnd, UINT msg, WPARAM wParam, LPARAM lParam)
{
	static bool isPress = false;
	switch (msg)
	{
	case WM_LBUTTONDOWN:
		isPress = true;
		click(LOWORD(lParam), HIWORD(lParam));
		break;

	case WM_MOUSEMOVE:
		if (isPress)
		{
			move(LOWORD(lParam), HIWORD(lParam));
			newMat = getRotateMat();
		}
		break;
	case WM_LBUTTONUP:
		isPress = false;
		memset(&rotateQuat, 0, sizeof(Vector4D));
		oldMat = oldMat*newMat;
		newMat.Identity();
		break;
	}
	return 0;
}

CMouseTrack::~CMouseTrack()
{
}
#pragma once


class CMouseTrack
{
private:
	Vector3D clickVec; //保存鼠标单击时的vec
	Vector3D moveVec;	//保存鼠标移动时的vec
	Vector4D rotateQuat; //旋转四元数
	static Matrix3D oldMat;
	static Matrix3D newMat;
	static CMouseTrack*instance;
public:
	static CMouseTrack*getInstance();
	static Matrix3D getoldMat() {return oldMat;}
	static Matrix3D getnewMat() {return newMat;}
	void converPoint(int mouseX, int mouseY, Vector3D &vec);
	void click(int mouseX, int mouseY);
	void move(int mouseX, int mouseY);
	Matrix3D getRotateMat();
	LRESULT  MsgProc(HWND hWnd, UINT msg, WPARAM wParam, LPARAM lParam);

	CMouseTrack();
	~CMouseTrack();
};


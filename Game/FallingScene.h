#pragma once


class FallingScene:public U3D::CScene
{
private:
	bool saveCameraPos = false;				//摄像机的位置只保存一次
	bool isSavefallPos = false;				//是否保存了迫降点的坐标
	bool isSaveInSkyPos = false;			//是否保存了在天空点的坐标
	CSpaceCraft *craft;
	Vector3D fallPos;						//迫降点的坐标
	Vector3D inSkyPos;						//在天空中的坐标
	Vector3D dir;							//用(天空的坐标-陨落坐标)的单位化算出一个方向
											//用inSkyPos+=dir让飞船缓缓下落

	Vector3D dir_speed;						//摄像机抖动方向
								//第几次移过来
	float fudu = 0;							//角度
	bool isShake=false;						//是否能抖动
	float fallSpeed = 20.0f;				//飞船迫降速度越大越快
	float lookDistance = 3000.0f;			//摄像机在距离look向量_米以外
	float upDistance = 1000.0f;				//摄像机在距离up_向量_米以上
	bool isSaveLanding = false;				//控制着陆变量只保存一次
	bool  isLanding = false;				//是否着陆
	bool  isMove = false;					//是否已经把摄像机移动过去
	bool isPlayBangAudio = false;			//有没有播放飞船坠落的声音

public:
	void update();
	void gotoMainScene();


	FallingScene();
	~FallingScene();
};


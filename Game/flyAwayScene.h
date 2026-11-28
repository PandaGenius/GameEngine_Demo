#pragma once


class flyAwayScene:public U3D::CScene
{
private:
	CSpaceCraft *craft;
	bool ready = false;
	bool rotationOver = false;
	bool isUp = false;			//上了吗？
	bool isGo = false;			//可以起飞了吗？
	bool Go = false;			//起飞了吗？
	int up = 0;					//飞船是否向上升？0:不升 ，1:再升，99:完毕
	int go = 0;					//是否要起飞	  0:没有起飞,1:正在起飞,99:飞走了
	int accelerate =1;			//飞船的加速度

public:
	void update();
	flyAwayScene();
	~flyAwayScene();
};


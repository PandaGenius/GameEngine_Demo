#include "Engine.h"

namespace U2D
{
	CAnimation::CAnimation()
	{
		animate = NULL;
		listener_movementEvent = NULL;
	}

	CAnimate* CAnimation::addAnimate(char *animName, char *fileName, UINT rows, UINT cols)
	{
		CAnimate* anim = findAnimate(animName);//查找这个动画名字，如果找不到就会返回空
		if (anim != NULL)						//如果不为空就说明找到了
			return anim;
		this->rows = rows;
		this->cols = cols;
		this->fileName = fileName;
		anim = new CAnimate(fileName, rows, cols); //如果为空就new一个对象压进去。并且把名字设置好
		anim->setName(animName);					//设置动画名字
		anim->setParent(this);						//CAnimation是CNode的子类,子类拥有父类的所有数据,所以压入CAnimation就等同于压入了CNode。
		anim->setMovementEventCallFunc(animate_selector(&CAnimation::animateEvent));//回调函数
		animateList.push_back(anim);				//压进链表
		setAnimate(animName);						//设置动画
		return animateList.back();					//把刚压进去的对象返回出去
	}

	CAnimate* CAnimation::addAnimate(char *animName, CCTexture *tex, UINT rows, UINT cols)
	{
		CAnimate* anim = findAnimate(animName);
		if (anim != NULL)
			return anim;
		this->rows = rows;
		this->cols = cols;
		anim = new CAnimate(tex, rows, cols);
		anim->setName(animName);
		anim->setParent(this);
		anim->setMovementEventCallFunc(animate_selector(&CAnimation::animateEvent));
		animateList.push_back(anim);
		setAnimate(animName);
		return animateList.back();
	}

	CAnimate* CAnimation::findAnimate(char *animName)
	{
		list<CAnimate*>::iterator iter;
		for (iter = animateList.begin(); iter != animateList.end(); iter++)
		{
			if (strcmp((*iter)->name, animName) == 0)
			{
				return *iter;
			}
		}
		return NULL;
	}

	void CAnimation::setAnimate(char *animName)
	{
		animate = findAnimate(animName);
		animate->startIndex = animate->startIndex;//这个写的不对、明天去参考伟哥的写法
		//animate->curIndex = animate->startIndex;
		animate->isPlaying = true;
		animate->frameTimer = 0;
	}

	void CAnimation::setName_FrameIndex(char*name, UINT startIndex, UINT endIndex)
	{
		CAnimate* anim = findAnimate(name);
		anim = new CAnimate(fileName, rows, cols);				//如果为空就new一个对象压进去。并且把名字设置好
		anim->setName(name);								//设置动画名字
		anim->setParent(this);								//CAnimation是CNode的子类,子类拥有父类的所有数据,所以压入CAnimation就等同于压入了CNode。
		anim->setFrameIndex(startIndex, endIndex);
		anim->frameTimer = 0;
		animateList.push_back(anim);						//压进链表
		setAnimate(name);									//设置动画
	}


	void CAnimation::draw()
	{
		Matrix3 scaleMatrix;
		Matrix3 rotateMatrix;
		Matrix3 transMatrix;

		//放缩图片
		Scale(scaleMatrix, scale.x, scale.y);
		//水平翻转
		if (flip == true)
			scaleMatrix._11 *= -1;
		//旋转图片
		Rotate(rotateMatrix, angle);
		// 平移图片到我们的指定位置
		Translate(transMatrix, pos.x, pos.y);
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

		if (visible == false)
			return;

		animate->draw();
	}

	void CAnimation::setCurrentAllanchor(float ox, float oy)
	{

	}


	void CAnimation::setMovementEventCallFunc(animation_selector fun_movementEvent)
	{
		listener_movementEvent = fun_movementEvent;
	}

	void CAnimation::animateEvent(CAnimate* animate, MovementEvent type)
	{
		if (listener_movementEvent)
		{
			if (parent != NULL)
				(parent->*listener_movementEvent)(this, type, animate->name);
			else
				(this->*listener_movementEvent)(this, type, animate->name);
		}
	}


	RECT CAnimation::getBoundBox()
	{
		return animate->getBoundBox();
	}

	CAnimation::~CAnimation()
	{
	}

}
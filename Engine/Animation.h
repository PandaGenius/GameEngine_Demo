#pragma once


namespace U2D {

	class CAnimation :public CElement
	{
		friend class CPlayer;
	protected:
		list<CAnimate*> animateList;					//动画的链表用名字判断，有就返回，没有就new一个
		CAnimate *animate;								//当前播放的动画
		animation_selector listener_movementEvent;		//动画集事件监听
		void animateEvent(CAnimate* animate, MovementEvent type);
		UINT rows;
		UINT cols;
		char*fileName;


	public:
		CAnimation();
		CAnimate* addAnimate(char *animName, char *fileName, UINT rows, UINT cols);
		CAnimate* addAnimate(char *animName, CCTexture *tex, UINT rows, UINT cols);
		CAnimate* findAnimate(char *animName);
		void setAnimate(char *animName);

		Vector2 getFrameSize() { return animate->getFrameSize(); }
		UINT getFrameCount() { return animate->getFrameCount(); }


		void play() { animate->play(); }
		void stop() { animate->stop(); }
		void repeat(bool isLoop) { animate->repeat(isLoop); }
		void setDelayUnit(UINT frameSpeed) { animate->setDelayUnit(frameSpeed); }
		void setFrameIndex(UINT startIndex, UINT endIndex) { return animate->setFrameIndex(startIndex, endIndex); }
		void setName_FrameIndex(char*name, UINT startIndex, UINT endIndex);
		void setMovementEventCallFunc(animation_selector fun_movementEvent);
		void draw();
		void setCurrentAllanchor(float ox, float oy);

		RECT getBoundBox();
		~CAnimation();
	};
}

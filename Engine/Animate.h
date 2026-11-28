#pragma once


namespace U2D
{
	enum MovementEvent
	{
		START,
		COMPLETE,
	};


	class CAnimate :public CPicture
	{
		friend class CAnimation;
	private:
		char name[50];	//动画名
		UINT frameWidth;//每一帧的宽度
		UINT frameHeight;//每一帧的高度
		UINT rows;//总行数
		UINT cols;//总列数
		UINT startIndex;//开始的索引编号
		UINT endIndex;//结束的索引编号
		UINT curIndex;//当前的索引编号
		bool isPlaying;//是否播放
		bool isLoop;//是否循环
		UINT frameSpeed;//每一帧的速度
		UINT frameTimer;//每一帧的时间
		animate_selector listener_movementEvent; //动画事件监听
	public:

		CAnimate(char *fileName, UINT rows, UINT cols);
		CAnimate(CCTexture *tex, UINT rows, UINT cols);
		void setName(char *name) { strcpy(this->name, name); }
		char *getName() { return this->name; }
		void setFrameIndex(UINT startIndex, UINT endIndex)
		{
			this->startIndex = startIndex;
			this->endIndex = endIndex;
			curIndex = startIndex;
		}

		Vector2 getFrameSize() { return Vector2(frameWidth, frameHeight); }
		UINT getFrameCount() { return endIndex - startIndex + 1; }
		void play() { isPlaying = true; }
		void stop() { isPlaying = false; }
		void repeat(bool isLoop) { this->isLoop = isLoop; }
		void setDelayUnit(UINT frameSpeed) { this->frameSpeed = frameSpeed; }
		void setMovementEventCallFunc(animate_selector fun_movementEvent);//设置动画事件的回调函数
		void draw();
		void all_Anchor_0_0();
		void all_Anchor_05_05();
	public:
		CAnimate() {}
		~CAnimate(void) {}
	};

}
#pragma once


namespace U2D
{

	class CAnimation_UP :public CPicture
	{

	protected:
		char name[50];	//¶¯»­Ãû
		UINT PicNum;
		UINT frameWidth;
		UINT frameHeight;
		vector<CCTexture*>pic_list;

		int startIndex;
		int endIndex;
		int curIndex;

		bool isPlaying;
		bool isLoop;
		UINT frameSpeed;
		UINT frameTimer;

	public:
		CAnimation_UP(char * FileName, int sNum, int eNum, char*type);
		void setName(char *name) { strcpy_s(this->name, 50, name); }
		char *getName() { return this->name; }
		void setFrameIndex(UINT startIndex, UINT endIndex) {};
		UINT getFrameCount();
		void play() { isPlaying = true; }
		void stop() { isPlaying = false; }
		void repeat(bool isLoop) { this->isLoop = isLoop; }
		void setDelayUnit(UINT frameSpeed) { this->frameSpeed = frameSpeed; }
		void draw();
		int getWid() { return frameWidth; }
		int getHei() { return frameHeight; }
		RECT getRect() { return getRect(); }
		RECT getBoundBox();
		Vector2 getFrameSize() { return Vector2(frameWidth, frameHeight); }
		CAnimation_UP();
		~CAnimation_UP();
	};
}
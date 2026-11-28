#pragma once


	//sprite file header
	const int SPX_HEADER = 0x58525053; //SPRX
	//sprite class version
	const int SPX_VERSION = 34; //3.4
	//byte sequence
	const int SPX_BYTE_SEQUENCE_C = 0;

	//sprite transform type
	enum SPX_Transform
	{
		TRANS_NONE = 0,
		TRANS_ROT90 = 5,
		TRANS_ROT180 = 3,
		TRANS_ROT270 = 6,
		TRANS_MIRROR = 2,
		TRANS_MIRROR_ROT90 = 7,
		TRANS_MIRROR_ROT180 = 1,
		TRANS_MIRROR_ROT270 = 4,
	};

	//frame attrib
	const int FRAME_HEADER_SIZE = 8;

	//frame data bit
	enum SPX_FRAME
	{
		FRAME_TILE_COUNT_BIT = 1,
		FRAME_COLLISION_COUNT_BIT = 2,
		FRAME_REFERENCE_POINT_COUNT_BIT = 3,
		FRAME_TOP_POS_BIT = 4,
		FRAME_BOTTOM_POS_BIT = 5,
		FRAME_LEFT_POS_BIT = 6,
		FRAME_RIGHT_POS_BIT = 7,
	};

	//action attrib
	const int ACTION_HEADER_SIZE = 4;

	//action data bit
	enum SPX_ACTION
	{
		ACTION_SEQUENCE_LENGTH_BIT = 1,
		ACTION_SEQUENCE_DELAY_BIT = 2,
		ACTION_TRANSFORM_BIT = 3,
	};

	const int INVERTED_AXES = 0x4;


	class CCSpx
	{
		friend class U2D::CAnimateEx;
		friend class CCSpxManager;
	private:
		char spxName[255];
		short** tileData; //tile data
		int tileCount; //tile count
		short** actionData; //action data
		int actionCount; //action count
		short** frameData; //frame data
		int frameCount; //frame count
		UINT uReference; //引用计数

	public:
		CCSpx(char *fileName);
		char *getName() { return spxName; }
		~CCSpx();
	};

	class CCSpxManager
	{
	private:
		CCSpxManager(void);
		list<CCSpx*> spxList;
		static CCSpxManager*instance;
		~CCSpxManager(void);
	public:
		static CCSpxManager*getInstance();
		CCSpx* addSpx(char *fileName);
		void releaseRef();//
		void resetRef();//
		void clear();
	};

	class U2D::CAnimateEx :public CPicture
	{
	private:
		CCSpx *pSpx; //动画数据
		int actionIndex; //当前动作索引
		int sequenceIndex; //当前动作序列帧

		bool isPlaying;
		bool isLoop;
		UINT delay;  //延迟时间(毫秒)
		DWORD lastTime; //last update sequence time
		bool firstUpdate; //frist update sequence
		U2D::animateEx_selector listener_movementEvent; //动画事件监听
	public:

		CAnimateEx(char *spxName, char* imageName);
		void setAnimate(int actionIndex, bool loop = true); //根据索引设置动画
		Vector2 getFrameSize();
		UINT getFrameCount() { return getSequenceLength(actionIndex); }

		void play() { isPlaying = true; }
		void stop() { isPlaying = false; }
		void repeat(bool isLoop) { this->isLoop = isLoop; }
		void setDelayUnit(UINT frameSpeed);
		void setMovementEventCallFunc(U2D::animateEx_selector fun_movementEvent);

		Vector2 getReferencePoint(int index); //参考点
		int getReferencePointCount();
		RECT getCollidesAabb(int index);	//碰撞区
		int getCollidesCount();
		RECT getBoundBox();//
		void draw();

		~CAnimateEx() {}
	protected:
		/************************************************************************/
		/* Action【动作】														*/
		int getAction() { return actionIndex; }	//当前正在播放的动作索引
		int getActionCount() { return pSpx->actionCount; } //动作数
		/************************************************************************/


		/************************************************************************/
		/* SequenceFrame【动作序列帧】									        */
		int getSequenceFrame(int actionIndex, int sequenceIndex); //由指定的动作帧获得动画帧
		int getSequenceLength(int actionIndex); //获得指定动作的帧数
		void setCurrentFrame(int sequenceIndex);  //从指定的动作帧播放
		int getCurrentFrame() { return sequenceIndex; }	//获取当前播放的动作帧
		void nextFrame();					//下一帧
		void prevFrame();					//上一帧
		/************************************************************************/

		/************************************************************************/
		/* Transform【动作矩阵变化】                                            */
		int getActionTransform(int actionIndex);  //获取指定动作的旋转变形
		/************************************************************************/


		/************************************************************************/
		/* Frame【动画帧】												        */
		RECT getFrameRect(int actionIndex, int sequenceIndex); //获取指定动画帧的大小位置
		/************************************************************************/


		/************************************************************************/
		/* ReferencePoint【参考点】                                             */
		Vector2 getReferencePoint(int actionIndex, int sequenceIndex, int index); //获取指定动画帧中的某一参考点
		int getReferencePointCount(int actionIndex, int sequenceIndex); //获取指定动画帧中参考点个数
		/************************************************************************/


		/************************************************************************/
		/* Collides【碰撞区】                                                   */
		RECT getCollidesAabb(int actionIndex, int sequenceIndex, int index);  //获取指定动画帧的碰撞区
		int getCollidesCount(int actionIndex, int sequenceIndex);			//指定动画帧中碰撞区的数量
		/************************************************************************/


		/************************************************************************/
		/* Delay【延迟】                                                        */
		//从spriteX编辑器中读取
		bool isDelayByEditor();
		UINT getDelayByEditor();
		/************************************************************************/

	};

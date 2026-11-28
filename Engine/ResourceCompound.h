#pragma once


namespace U3D
{
	class CResourceCompound
	{
		static CResourceCompound*instance;

		int Index = 0;
		bool  haveCompound_= false;			//有没有能合成的道具(如果能合成会出现一个道具,这个变量控制只new一次)
		vector<CResource*>waitCompound;
		CResource *compoundResult = NULL;	//混合结果:如果能合成就会显示一个道具
		Vector3D CompoundLocationIndex[4];
		Button *compoundGroove[3];
		int isHave[3];						//检测格子是否被占用,如果被占用了为:1,没有被占用为:0
		Vector3D notCompoundHint = Vector3D(750,380,0);

	public:
		static CResourceCompound*getInstance();
		void init();
		//操作的是本地三个按钮的list
		void addWantToCompound(CResource *addResource);
		void addWantToCompound(char *addResourceName);
		void minusWantToCompound(char *minusName,int occ=-1);
		void eraseWantToCompound(char *eraseName);
		CResource* findWaitCompoundRes(char *findName);
		int findWaitCompoundResNumber(char *findName);	//找到等待合成物品的数量

		void compoundMsgProc(HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam);
		void AllMinus();
		char* judge(CResource *a=NULL, CResource*b=NULL);//判断两个对象是否能合成,如果能则返回一个名字,如果不能返回NULL
		void deleteResultRes();
		
		void draw();
		void update();
		void updateOccupy(int x);//更新格子的占有状态

		void allwaitCompoundResClear();

		///////回调函数//////////////////////////////////////////						 
		void deleteUi(CUI *ui);
		void OK(CUI*ui);
		CResourceCompound();
		~CResourceCompound();
	};
}



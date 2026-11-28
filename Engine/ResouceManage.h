#pragma once

//背包里面有很多道具::道具是元素

#define USE 0	//使用
#define COM 1	//合成
#define DIS 2	//丢弃


namespace U3D
{
	class CResource:public CElement
	{
		friend class CResourceCompound;
		friend class CResouceManage; 
	protected:
		int ArticleNumber;//物品数量
		Button *res;
		CUI_Label *label;
		Button *spreadMenu[3];			//3个展开菜单的按钮 //0:使用,1:合成,2:丢弃
		
		int atBagRow=0;
		int atCol=0;
		bool isSpread = false;			//是否展开物品的菜单
		
	public:
		void setElementNumber(int num);
		int getElementNumber();
		void draw();
		CResource(const char*artName,int num,float wid=0,float hei=0);
		CResource();
		~CResource();
	};


#define BAG_GROOVE_NUMBER		35
#define SHORTCUT_GROOVE_NUMBER	14
#define MAX_RES					35


	class CResouceManage
	{
	private:
		char resoucePaht[256];
		int currentResNum=0;
		vector<Button*>nullGroove;//空的物品槽
		list<CResource*>allArticleList;//所有物品的list
		static CResouceManage* instance;
		CCTexture *Bag;

	private:
		int shortcutRows = 0;//快捷栏行位置索引 max:2 默认在一行一列的位置
		int shortcutCols = 0;//快捷栏列位置索引 max:7
		Vector3D ShortcutIndex[2][7];//快捷栏位置索引
		void ShortcutGrooveDraw();
		
	private:
		int bagRows = 0;
		int bagCols = 0;
		Vector3D BagLocationIndex[5][7];//背包的位置索引
		void BagGrooveDraw();
		void BagResouceDraw();
		void ShortcutResouceDraw();
		void ResouceUpdate();
		
	public:
		bool isOpenBag = false;
		void Init();
		static CResouceManage*getInstance();
		void saveResouce();
		void loadResouce();
		void addResouce(char *addName, int num =1);
		void eraseResouce(char*eraseName);
		void minusResouce(char*minusName,int num=1);
		CResource*findResouce(char *findName);
		int findResouceNumber(char *findName);
		void ResMsgProc(HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam);
		
		void draw();
		void update();
		
		void openBag();
		void closeBag();
		bool getIsOpenBag();
		int getCurrentResNum() { return currentResNum;}
		char *haveAdd();//能不能添加

		void select(CUI *ui);				//选择决定要干什么
		void use(char *useName);			//使用这个物品
		void addComArt(char*addName); 

		void useing(CUI*ui);				//使用:调用了会调用use函数
		void compound(CUI*ui);				//准备合成:调用了会调用addComArt函数
		void discard(CUI *ui);				//扔掉

		void allResClear();

	public:
		CResouceManage();
		~CResouceManage();
	};

}


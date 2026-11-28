#pragma once


#define Map_Wid 100
#define Map_Hei 100


namespace U2D
{
	class CMap0 :public Cobject
	{
	private:
		int **m_MapData;
		int num = 0;
		int m_rows;
		int m_cols;

		CGridPicture*map_pic;
	public:
		int display_x;//过渡层,真的用到的是map_pic里面的display_x;
		int display_y;
		void scroll_up(int distance);//上卷动
		void scroll_down(int distance);//下卷动
		void scroll_left(int distance);//左卷动
		void scroll_right(int distance);//右卷动
		int  getDisplay_x()const { return display_x; }//返回X卷动量
		int  getDisplay_y()const { return display_y; }
		CMap0(char* filePath, char*PicturePath);
		CGridPicture*getMap() { return map_pic; }


		void update();
		CMap0();
		~CMap0();
	};
}
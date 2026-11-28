#pragma once

#define Grid_Size 32


namespace U2D
{
	class CGridPictureEX :public CPicture
	{
	protected:
		friend class CPlayer;
		int **m_MapData;
		int num = 0;
		int m_rows;
		int m_cols;
		map<int, CPicture*>m_MpaPic;
		map<int, RECT*>temp_Rect;
		map<int, RECT*>m_Rect;

		static int display_x;			//地图的偏移量x
		static int display_y;			//地图的偏移量y

	public:
		void draw();
		CGridPictureEX();
		CGridPictureEX(char *PicPath, int **data, int rows, int cols);


		//卷屏

		static void SetX(int xx) { display_x = xx; }
		static void SetY(int yy) { display_y = yy; }
		int  getDisplay_x()const { return display_x; }//返回X卷动量
		int  getDisplay_y()const { return display_y; }


		~CGridPictureEX();

	};

}
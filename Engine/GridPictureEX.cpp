#include "Engine.h"



namespace U2D {
	int CGridPictureEX::display_x = 0;
	int CGridPictureEX::display_y = 0;


	CGridPictureEX::CGridPictureEX()
	{
		m_MapData = NULL;
	}


	CGridPictureEX::CGridPictureEX(char*PicPath, int **data, int rows, int cols) :CPicture(PicPath)
	{
		m_MapData = data;
		m_rows = rows;
		m_cols = cols;

		static int n = 3;
		for (int i = 0; i < 10;i++)
		{
			for (int j = 0; j < 8;j++)
			{
				temp_Rect[n] = new RECT{ j*Grid_Size,(10 - i)*Grid_Size,(j + 1)*Grid_Size,(10 - i - 1)*Grid_Size };
				n++;
				if (n == 83)
					temp_Rect[n] = new RECT{ j*Grid_Size,(10 - i)*Grid_Size,(j + 1)*Grid_Size,(10 - i - 1)*Grid_Size };
			}
		}

		for (int i = 3;i <= n;i++)
		{
			m_MpaPic[i] = new CPicture("res/树.png");
			m_MpaPic[i]->setAnchor(0, 0);
			m_MpaPic[i]->setTextureRect(*temp_Rect[i]);
		}

		m_MpaPic[1] = new CPicture(PicPath);
		m_MpaPic[1]->setAnchor(0, 0);
		m_MpaPic[1]->setTextureRect(0, 0, 32, 32);

		m_MpaPic[2] = new CPicture(PicPath);
		m_MpaPic[2]->setAnchor(0, 0);
		m_MpaPic[2]->setTextureRect(32, 0, 32, 32);
	}


	void CGridPictureEX::draw()
	{
		float MaxGridCols = CPlateForm::getInstance()->Get_win_width() / Grid_Size;
		float MaxGridRows = CPlateForm::getInstance()->Get_win_height() / Grid_Size;

		for (int i = display_y / Grid_Size; i < MaxGridRows + display_y / Grid_Size; i++)
		{
			for (int j = display_x / Grid_Size; j < MaxGridCols + display_x / Grid_Size; j++)
			{
				//pic是map结构,二维数组里都是相关的索引.索引到就可以根据相关的索引找出相对应的结构(也就是里面的数据)
				m_MpaPic[m_MapData[i][j]]->setPosition((j - display_x / Grid_Size)*Grid_Size, (i - display_y / Grid_Size)*Grid_Size);
				m_MpaPic[m_MapData[i][j]]->draw();
			}
		}
	}

	CGridPictureEX::~CGridPictureEX()
	{
		for (int i = 0;i < m_rows;i++)
			delete[] m_MapData[i];

		delete[]m_MapData;
		for (auto deiter = m_MpaPic.begin();deiter != m_MpaPic.end();deiter++)
			delete deiter->second;
		m_MpaPic.clear();
	}

}
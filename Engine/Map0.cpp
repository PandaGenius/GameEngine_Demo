#include "Engine.h"

namespace U2D
{
	CMap0::CMap0()
	{
		display_x = 0;
		display_y = 0;
	}


	CMap0::CMap0(char* filePath, char*PicturePath)
	{
		FILE *file;
		fopen_s(&file, filePath, "r");
		if (file == NULL)
			return;

		fscanf_s(file, "[rows:%d cols:%d]", &m_rows, &m_cols);
		m_MapData = new int*[m_rows];

		for (int i = 0; i < m_rows; i++)
		{
			m_MapData[i] = new int[m_cols];
			for (int j = 0; j < m_cols; j++)
			{
				fscanf_s(file, "%d", &m_MapData[i][j]);
			}
		}
		fclose(file);

		map_pic = new CGridPicture(PicturePath, m_MapData, m_rows, m_cols);
		addElement(map_pic);

	}

	void CMap0::scroll_up(int distance)
	{
		display_y = max(display_y - distance, 0);
		map_pic->SetY(display_y);
	}

	void CMap0::scroll_down(int distance)
	{
		display_y = min(display_y + distance, (m_rows * 0.5) * Grid_Size);
		map_pic->SetY(display_y);
	}

	void CMap0::scroll_left(int distance)
	{
		display_x = max(display_x - distance, 0);
		map_pic->SetX(display_x);
	}

	void CMap0::scroll_right(int distance)
	{
		display_x = min(display_x + distance, (m_cols * 0.5) * Grid_Size);
		map_pic->SetX(display_x);
	}

	void CMap0::update()
	{
		setPosition(-display_x, -display_y);
	}

	CMap0::~CMap0()
	{
	}

}
#include "Engine.h"


namespace U2D {
	int CGridPicture::display_x = 0;
	int CGridPicture::display_y = 0;


	CGridPicture::CGridPicture()
	{
		m_MapData = NULL;
	}


	CGridPicture::CGridPicture(char*PicPath, int **data, int rows, int cols) :CPicture(PicPath)
	{
		m_MapData = new int*[rows];
		for (int i = 0;i < rows;i++)
			m_MapData[i] = new int[cols];


		m_MapData = data;
		m_rows = rows;
		m_cols = cols;

	}

	void CGridPicture::draw()
	{

		float MaxGridRows = CPlateForm::getInstance()->Get_win_height();
		float MaxGridCols = CPlateForm::getInstance()->Get_win_width();

		Matrix3 scaleMatrix;
		Matrix3 rotateMatrix;
		Matrix3 transMatrix;
		//放缩图片
		Scale(scaleMatrix, scale.x, scale.y);
		//水平翻转
		if (flip == true)
			scaleMatrix._11 *= -1;
		//旋转图片
		Rotate(rotateMatrix, angle);
		// 平移图片到我们的指定位置
		Translate(transMatrix, pos.x, pos.y);
		local_matrix = scaleMatrix*rotateMatrix*transMatrix;

		if (parent == NULL)
		{
			world_color = local_color;
			world_matrix = local_matrix;
		}
		else
		{
			sColor col = parent->getWorldColor();
			world_color.r = local_color.r*col.r;
			world_color.g = local_color.g*col.g;
			world_color.b = local_color.b*col.b;
			world_color.a = local_color.a*col.a;
			world_matrix = local_matrix*parent->getWorldMatrix();//行*列矩阵相乘__计算得到新矩阵
		}
		if (visible == false)
			return;

		glPushMatrix();
		glLoadMatrixf(world_matrix.mat);//把我们的世界矩阵变成openGL的矩阵
		glEnable(GL_BLEND);
		glEnable(GL_TEXTURE_2D);
		glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
		glBindTexture(GL_TEXTURE_2D, pTexture->getTextureID());
		glColor4fv(world_color.color);


		for (int i = 0; i < m_rows; i++)
		{
			for (int j = 0; j < m_cols; j++)
			{
				glBegin(GL_TRIANGLE_STRIP);

				int blockId = m_MapData[i][j];//m_gameMap->bottomMapData[i][j];

				int picWid = pTexture->getWidth();
				int picHei = pTexture->getHeight();

				RECT rect = { blockId % 5 * Grid_Size,blockId / 5 * Grid_Size,blockId % 5 * Grid_Size + Grid_Size,blockId / 5 * Grid_Size + Grid_Size };

				glTexCoord2f((float)rect.left / picWid, 1 - (float)rect.top / picHei);
				glVertex2f(j * 32, i * 32);

				glTexCoord2f((float)rect.left / picWid, 1 - (float)rect.bottom / picHei);
				glVertex2f((j) * 32, (i + 1) * 32);

				glTexCoord2f((float)rect.right / picWid, 1 - (float)rect.top / picHei);
				glVertex2f((j + 1) * 32, (i * 32));

				glTexCoord2f((float)rect.right / picWid, 1 - (float)rect.bottom / picHei);
				glVertex2f((j + 1) * 32, (i + 1) * 32);

				glEnd();
			}
		}
		glDisable(GL_BLEND);
		glDisable(GL_TEXTURE_2D);
		glPopMatrix();
	}


	CGridPicture::~CGridPicture()
	{
		for (int i = 0;i < m_rows;i++)
			delete[] m_MapData[i];

		delete[]m_MapData;
		for (auto deiter = m_MpaPic.begin();deiter != m_MpaPic.end();deiter++)
			delete deiter->second;
		m_MpaPic.clear();
	}

}
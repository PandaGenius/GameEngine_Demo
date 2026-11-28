#include "Engine.h"


namespace U3D
{

	CBoard::CBoard()
	{
		//如果用户没有设置面片的大小就用图片的大小

		boardTex = CTextureManager::getInstance()->addTexture("res/树.png");
		width = boardTex->getWidth();
		height =boardTex->getHeight();
		deep = 1;

		_lenght = width;
		_height = height;
		_width = (width + height) / 2;
		setAnchor(0.5f, 1.0f, 1.0f);
	}

	CBoard::CBoard(char *texfile,float wid, float hei,float d)
	{
		width = wid;
		height = hei;
		deep = d;

		boardTex = CTextureManager::getInstance()->addTexture(texfile);
		_lenght = width;
		_height = height;
		_width = (width+ height) /2;
		setAnchor(0.5f, 1.0f, 1.0f);
	}



	void CBoard::draw(float deltaTime)
	{

		if (visible == false)
			return;

		Matrix3D temp;

		if (CPlateForm::getInstance()->getGameMode() == EDITMODE)
		{
			temp=CPlateForm::getInstance()->godCamera->getViewMatrix();
		}
		else if (CPlateForm::getInstance()->getGameMode()!=EDITMODE)
		{
			temp = Camera::getInstance()->getViewMatrix();
		}
		temp = MatrixTranspose(temp);
		temp._41 = 0;
		temp._42 = 0;
		temp._43 = 0;

		temp._21 = 0;
		temp._22 = 1;
		temp._23 = 0;
		temp._12 = 0;
		temp._32 = 0;


		Matrix3D scaleMatrix;
		Matrix3D rotateMatrix;
		Matrix3D transMatrix;

		//放缩图片
		scaleMatrix.Scale(scale.x, scale.y, scale.z);
		//水平翻转
		if (flip == true)
			scaleMatrix._11 *= -1;
		//旋转图片
		Matrix3D tempx, tempy, tempz;
		tempy.YRotate(angle.y);
		tempx.XRotate(angle.x);
		tempz.ZRotate(angle.z);
		rotateMatrix = tempy*tempx*tempz;

		// 平移图片到我们的指定位置
		transMatrix.Translate(pos.x, pos.y, pos.z);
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

		glPushMatrix();
		glColor4fv(world_color.color);
		Matrix3D t = temp*world_matrix;
		glMultMatrixf(t.mat);//把我们的世界矩阵变成openGL的矩阵
		
		glEnable(GL_ALPHA_TEST);
		glAlphaFunc(GL_GREATER, 0.5);

		glEnable(GL_TEXTURE_2D);
		glBindTexture(GL_TEXTURE_2D, boardTex->getTextureID());
		
		glBegin(GL_QUADS);

		/*glTexCoord2f(0, 1);		glVertex2f(-wid*anchor.x, -hei*anchor.y);
		glTexCoord2f(0, 0);		glVertex2f(-wid*anchor.x, hei*(1 - anchor.y));
		glTexCoord2f(1, 1);		glVertex2f(wid*(1 - anchor.x), -hei*anchor.y);
		glTexCoord2f(1, 0);		glVertex2f(wid*(1 - anchor.x), hei*(1 - anchor.y));*/

		glTexCoord2f(0, 1); 	glVertex3f(-width*anchor.x, height*anchor.y, deep);
		glTexCoord2f(0, 0); 	glVertex3f(-width, -height*(1-anchor.y), deep);
		glTexCoord2f(1, 0); 	glVertex3f(width*(1 - anchor.x), -height*(1 - anchor.y), deep);
		glTexCoord2f(1, 1); 	glVertex3f(width*(1 - anchor.x), height, deep);
		glEnd();

		glDisable(GL_ALPHA_TEST);
		glDisable(GL_TEXTURE_2D);
		glColor3f(1, 1, 1);
		glPopMatrix();

	}


	void CBoard::drawSelect()
	{
	
			if (visible == false)
				return;

			Matrix3D temp;
			if (CPlateForm::getInstance()->getGameMode() == EDITMODE)
			{
				temp = CPlateForm::getInstance()->godCamera->getViewMatrix();
			}
			else if (CPlateForm::getInstance()->getGameMode() != EDITMODE)
			{
				temp = Camera::getInstance()->getViewMatrix();
			}
			temp = MatrixTranspose(temp);
			temp._41 = 0;
			temp._42 = 0;
			temp._43 = 0;

			temp._21 = 0;
			temp._22 = 1;
			temp._23 = 0;


			Matrix3D scaleMatrix;
			Matrix3D rotateMatrix;
			Matrix3D transMatrix;

			//放缩图片
			scaleMatrix.Scale(scale.x, scale.y, scale.z);
			//水平翻转
			if (flip == true)
				scaleMatrix._11 *= -1;
			//旋转图片
			rotateMatrix.YRotate(angle.y);//y旋转
			rotateMatrix.XRotate(angle.x);//x旋转
			rotateMatrix.ZRotate(angle.z);//z旋转

			// 平移图片到我们的指定位置
			transMatrix.Translate(pos.x, pos.y, pos.z);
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

			glPushMatrix();

			Matrix3D t = temp*world_matrix;
			glMultMatrixf(t.mat);//把我们的世界矩阵变成openGL的矩阵

			glEnable(GL_ALPHA_TEST);
			glAlphaFunc(GL_GREATER, 0.5);

			glEnable(GL_TEXTURE_2D);
			glBindTexture(GL_TEXTURE_2D, boardTex->getTextureID());

			glBegin(GL_QUADS);
			glTexCoord2f(0, 1); 	glVertex3f(-width, height, deep);
			glTexCoord2f(0, 0); 	glVertex3f(-width, -height, deep);
			glTexCoord2f(1, 0); 	glVertex3f(width, -height, deep);
			glTexCoord2f(1, 1); 	glVertex3f(width, height, deep);
			glEnd();

			glDisable(GL_ALPHA_TEST);
			glDisable(GL_TEXTURE_2D);

			glPopMatrix();
	}



	CBoard::~CBoard()
	{
	}
}
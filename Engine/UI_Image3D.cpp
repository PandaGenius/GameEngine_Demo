#include "Engine.h"

namespace U3D
{
	CUI_Image::CUI_Image()
	{
	}
	CUI_Image::CUI_Image(char *imageName)
	{
		texture = CTextureManager::getInstance()->addTexture(imageName);

		int wid = texture->getWidth();
		int hei = texture->getHeight();
		cornerPoint[0] = Vector2(-wid*anchor.x, -hei*anchor.y);
		cornerPoint[1] = Vector2(-wid*anchor.x, hei*(1 - anchor.y));
		cornerPoint[2] = Vector2(wid*(1 - anchor.x), hei*(1 - anchor.y));
		cornerPoint[3] = Vector2(wid*(1 - anchor.x), -hei*anchor.y);

	}

	void CUI_Image::drawDebug()
	{
		if (visible == false)
			return;

		//计算从局部到全局的转换矩阵
		Matrix3D scaleMatrix;
		Matrix3D rotateMatrix;
		Matrix3D transMatrix;

		//放缩
		scaleMatrix.Scale(scale.x, scale.y,scale.z);
		//水平翻转
		if (flip == true)
			scaleMatrix._11 *= -1;
		//旋转
		rotateMatrix.XRotate(angle.x);
		rotateMatrix.YRotate(angle.y);
		rotateMatrix.ZRotate(angle.z);
		//平移
		transMatrix.Translate(pos.x, pos.y,pos.z);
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
			world_matrix = local_matrix*parent->getWorldMatrix();
		}

		glPushMatrix();
		glLoadMatrixf(world_matrix.mat);

		glEnable(GL_BLEND);
		glEnable(GL_TEXTURE_2D);
		glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
		glBindTexture(GL_TEXTURE_2D, texture->getTextureID());
		glColor4fv(world_color.color);

		glBegin(GL_TRIANGLE_STRIP);
		int wid = texture->getWidth();
		int hei = texture->getHeight();
		glTexCoord2f(0, 1);		glVertex3f(-wid*anchor.x, -hei*anchor.y,0);
		glTexCoord2f(0, 0);		glVertex3f(-wid*anchor.x, hei*(1 - anchor.y), 0);
		glTexCoord2f(1, 1);		glVertex3f(wid*(1 - anchor.x), -hei*anchor.y, 0);
		glTexCoord2f(1, 0);		glVertex3f(wid*(1 - anchor.x), hei*(1 - anchor.y), 0);
		glEnd();
		glDisable(GL_BLEND);
		glDisable(GL_TEXTURE_2D);
		glPopMatrix();
	}



	CUI_Image::~CUI_Image()
	{
	}

}

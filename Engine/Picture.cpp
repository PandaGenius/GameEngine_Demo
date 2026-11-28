#include "Engine.h"


	CPicture::CPicture()
	{
		SetRect(&srcRect, 0, 0, 0, 0);
		anchor = Vector2(0.5f, 0.5f);
		pTexture = NULL;
	}

	CPicture::CPicture(char *fileName)
	{
		pTexture = CTextureManager::getInstance()->addTexture(fileName);
		SetRect(&srcRect, 0, 0, pTexture->getWidth(), pTexture->getHeight());
	}

	CPicture::CPicture(CCTexture *tex)
	{
		/*visible = true;
		pos = Vector2(0, 0);
		scale = Vector2(1, 1);
		angle = 0;
		flip = false;
		anchor = Vector2(0.5f, 0.5f);*/
		pTexture = tex;
		SetRect(&srcRect, 0, 0, pTexture->getWidth(), pTexture->getHeight());
	}


	void CPicture::setTexture(char* fileName)
	{
		pTexture = CTextureManager::getInstance()->addTexture(fileName);
		SetRect(&srcRect, 0, 0, pTexture->getWidth(), pTexture->getHeight());
	}

	void CPicture::setTexture(CCTexture *tex)
	{
		pTexture = tex;
		SetRect(&srcRect, 0, 0, pTexture->getWidth(), pTexture->getHeight());
	}

	void CPicture::setTextureRect(float left, float top, float wid, float hei)
	{
		srcRect.left = left;
		srcRect.top = top;
		srcRect.right = srcRect.left + wid;
		srcRect.bottom = srcRect.top + hei;
	}

	void CPicture::draw()
	{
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

		if (CPlateForm::getInstance()->getIsDebugMode())
		{
			Gizmo::drawRect(getBoundBox(), sColor(0, 1, 0, 1));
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

		glBegin(GL_TRIANGLE_STRIP);
		int  wid = srcRect.right - srcRect.left;
		int  hei = srcRect.bottom - srcRect.top;
		int  picWid = pTexture->getWidth();
		int  picHei = pTexture->getHeight();

		glTexCoord2f((float)srcRect.left / picWid,/*1.0-*/((float)srcRect.bottom / picHei));	glVertex2f(-wid*anchor.x, -hei*anchor.y);
		glTexCoord2f((float)srcRect.left / picWid, ((float)srcRect.top / picHei));				glVertex2f(-wid*anchor.x, hei*(1 - anchor.y));
		glTexCoord2f((float)srcRect.right / picWid, ((float)srcRect.bottom / picHei));			glVertex2f(wid*(1 - anchor.x), -hei*anchor.y);
		glTexCoord2f((float)srcRect.right / picWid, ((float)srcRect.top / picHei));				glVertex2f(wid*(1 - anchor.x), hei*(1 - anchor.y));

		glEnd();
		glDisable(GL_BLEND);
		glDisable(GL_TEXTURE_2D);
		glPopMatrix();

	}


	RECT CPicture::getBoundBox()
	{
		int wid = srcRect.right - srcRect.left;
		int hei = srcRect.bottom - srcRect.top;
		Vector2 ver[4];
		ver[0] = Vector2(-wid*anchor.x, -hei*anchor.y);
		ver[1] = Vector2(wid*(1 - anchor.x), -hei*anchor.y);
		ver[2] = Vector2(wid*(1 - anchor.x), hei*(1 - anchor.y));
		ver[3] = Vector2(-wid*anchor.x, hei*(1 - anchor.y));

		RECT dst = { 9999,9999,-9999,-9999 };
		for (int i = 0; i < 4; i++)
		{
			Vec2TransformCoord(ver[i], ver[i], world_matrix);
			if (dst.left > ver[i].x)
				dst.left = ver[i].x;
			if (dst.top > ver[i].y)
				dst.top = ver[i].y;
			if (dst.right < ver[i].x)
				dst.right = ver[i].x;
			if (dst.bottom < ver[i].y)
				dst.bottom = ver[i].y;
		}
		return dst;

	}


	CPicture::~CPicture()
	{
	}
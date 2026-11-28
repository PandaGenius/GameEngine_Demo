#include "Engine.h"


namespace U3D
{
	CCubeBox::CCubeBox(float width,float height,float thickness)
	{
		anchor = { 0.5,0.5,0.5 };
		this->width = width;
		this->height = height;
		this->thickness = thickness;

		_lenght = width;
		_width = thickness;
		_height = height;

		cubeTex = CTextureManager::getInstance()->addTexture("res/color/b.bmp");
	}

	CCubeBox::CCubeBox()
	{
		//如果用户没有设置面片的大小就用图片的大小
		anchor = { 0.5,0.5,0.5 };
		cubeTex = CTextureManager::getInstance()->addTexture("res/color/g.bmp");
		width = cubeTex->getWidth();
		height = cubeTex->getHeight();
		thickness =(width+height)/2;

		_lenght = width;
		_width = thickness;
		_height = height;
	}

	void CCubeBox::draw(float deltaTime)
	{
		if (visible == false)
			return;

		glDisable(GL_CULL_FACE);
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
		glColor3fv(world_color.color);
		glMultMatrixf(world_matrix.mat);//把我们的世界矩阵变成openGL的矩阵
		//前
		glEnable(GL_TEXTURE_2D);
		glBindTexture(GL_TEXTURE_2D, cubeTex->getTextureID());

		glBegin(GL_QUADS);
		glTexCoord2f(1.0f, 1.0f); 	glVertex3f(-width*anchor.x,			height*(1-anchor.y),		thickness*(1.0f-anchor.z));
		glTexCoord2f(0.0f, 1.0f); 	glVertex3f(width*(1.0-anchor.x),	height*(1 - anchor.y),		thickness*(1.0f - anchor.z));
		glTexCoord2f(0.0f, 0.0f); 	glVertex3f(width*(1.0 - anchor.x),  -height*anchor.y,			thickness*(1.0f - anchor.z));
		glTexCoord2f(1.0f, 0.0f); 	glVertex3f(-width*anchor.x,			-height*anchor.y,			thickness*(1.0f - anchor.z));
		glEnd();

		//后
		glBegin(GL_QUADS);
		glTexCoord2f(1.0f, 1.0f);	glVertex3f(width*(1.0 - anchor.x),		height*(1 - anchor.y),		-thickness*anchor.z);
		glTexCoord2f(0.0f, 1.0f);	glVertex3f(-width*anchor.x,				height*(1 - anchor.y),		-thickness*anchor.z);
		glTexCoord2f(0.0f, 0.0f);	glVertex3f(-width*anchor.x,				-height*anchor.y,			-thickness*anchor.z);
		glTexCoord2f(1.0f, 0.0f);	glVertex3f(width*(1.0 - anchor.x),		-height*anchor.y,			-thickness*anchor.z);
		glEnd();

		//上
		glBegin(GL_QUADS);
		glTexCoord2f(1.0f, 1.0f);	 glVertex3f(-width*anchor.x,			height*(1 - anchor.y),		-thickness*anchor.z);
		glTexCoord2f(0.0f, 1.0f);	 glVertex3f(width*(1.0 - anchor.x),		height*(1 - anchor.y),		-thickness*anchor.z);
		glTexCoord2f(0.0f, 0.0f);	 glVertex3f(width*(1.0 - anchor.x),		height*(1 - anchor.y),		thickness*(1.0f - anchor.z));
		glTexCoord2f(1.0f, 0.0f);	 glVertex3f(-width*anchor.x,			height*(1 - anchor.y),		thickness*(1.0f - anchor.z));
		glEnd();

		//下
		glBegin(GL_QUADS);
		glTexCoord2f(1.0f, 0.0f); glVertex3f(-width*anchor.x,			-height*anchor.y,		 -thickness*anchor.z);
		glTexCoord2f(1.0f, 1.0f); glVertex3f(-width*anchor.x,			-height*anchor.y,		thickness*(1.0f - anchor.z));
		glTexCoord2f(0.0f, 1.0f); glVertex3f(width*(1.0 - anchor.x),	 -height*anchor.y,		thickness*(1.0f - anchor.z));
		glTexCoord2f(0.0f, 0.0f); glVertex3f(width*(1.0 - anchor.x),	 -height*anchor.y,		-thickness*anchor.z);
		glEnd();

		//左	
		glBegin(GL_QUADS);
		glTexCoord2f(0.0f, 1.0f); 	glVertex3f(-width*anchor.x,			height*(1 - anchor.y),		thickness*(1.0f - anchor.z));
		glTexCoord2f(0.0f, 0.0f); 	glVertex3f(-width*anchor.x,			-height*anchor.y,			thickness*(1.0f - anchor.z));
		glTexCoord2f(1.0f, 0.0f); 	glVertex3f(-width*anchor.x,			-height*anchor.y,			-thickness*anchor.z);
		glTexCoord2f(1.0f, 1.0f); 	glVertex3f(-width*anchor.x,			height*(1 - anchor.y),		-thickness*anchor.z);
		glEnd();


		//右
		glBegin(GL_QUADS);
		glTexCoord2f(0.0f, 1.0f); glVertex3f(width*(1.0 - anchor.x), height*(1 - anchor.y), -thickness*anchor.z);
		glTexCoord2f(0.0f, 0.0f); glVertex3f(width*(1.0 - anchor.x), -height*anchor.y, -thickness*anchor.z);
		glTexCoord2f(1.0f, 0.0f); glVertex3f(width*(1.0 - anchor.x), -height*anchor.y, thickness*(1.0f - anchor.z));
		glTexCoord2f(1.0f, 1.0f); glVertex3f(width*(1.0 - anchor.x), height*(1 - anchor.y), thickness*(1.0f - anchor.z));
		glEnd();

		glDisable(GL_TEXTURE_2D);
		glEnable(GL_CULL_FACE);
		glColor3f(1, 1, 1);
		glPopMatrix();
		
	}



	CCubeBox::~CCubeBox()
	{
	}
}
#include "Engine.h"

namespace U3D
{

	CWater::CWater()
	{
	}

	void CWater::draw(float deltaTime)
	{
		//update();
		//glPushMatrix();
		//glTranslatef(-100, 2, -100);
		if (visible == false)
			return;


		Matrix3D scaleMatrix;
		Matrix3D rotateMatrix;
		Matrix3D transMatrix;

		//放缩图片
		scaleMatrix.Scale(scale.x, scale.y, scale.z);
		//水平翻转
		if (flip == true)
			scaleMatrix._11 *=-1;
		//旋转图片
		Matrix3D tempx, tempy, tempz;
		tempy.YRotate(angle.y);
		tempx.XRotate(angle.x);
		tempz.ZRotate(angle.z);
		rotateMatrix = tempy*tempx*tempz;

		// 平移图片到我们的指定位置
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
			world_matrix = local_matrix*parent->getWorldMatrix();//行*列矩阵相乘__计算得到新矩阵
		}

		glPushMatrix();
		glColor4fv(world_color.color);
		glMultMatrixf(world_matrix.mat);//把我们的世界矩阵变成openGL的矩阵

		glActiveTexture(GL_TEXTURE1);
		glEnable(GL_TEXTURE_2D);
		glEnable(GL_BLEND);
		glBlendFunc(GL_ONE, GL_DST_COLOR);
		if (CPlateForm::getInstance()->getEnvironment() == DAYTIME)
			glBindTexture(GL_TEXTURE_2D, water->getTextureID());
		else if (CPlateForm::getInstance()->getEnvironment() == NIGHT)
			glBindTexture(GL_TEXTURE_2D, waterNight->getTextureID());
		glTexEnvi(GL_TEXTURE_ENV, GL_TEXTURE_ENV_MODE, GL_REPLACE);

		glActiveTexture(GL_TEXTURE2);
		glEnable(GL_TEXTURE_2D);
		if (CPlateForm::getInstance()->getEnvironment() == DAYTIME)
			glBindTexture(GL_TEXTURE_2D, sky->getTextureID());
		else if (CPlateForm::getInstance()->getEnvironment() == NIGHT)
			glBindTexture(GL_TEXTURE_2D, skyNight->getTextureID());

		glTexEnvi(GL_TEXTURE_ENV, GL_TEXTURE_ENV_MODE, GL_COMBINE);
		glTexEnvi(GL_TEXTURE_ENV, GL_COMBINE_RGB, GL_INTERPOLATE);
		glTexEnvi(GL_TEXTURE_ENV, GL_SOURCE0_RGB, GL_TEXTURE1);
		glTexEnvi(GL_TEXTURE_ENV, GL_SOURCE1_RGB, GL_TEXTURE2);
		glTexEnvi(GL_TEXTURE_ENV, GL_SOURCE2_RGB, GL_CONSTANT);
		float color[] = { 0.5f, 0.5f, 0.5f, 0.5f };
		glTexEnvfv(GL_TEXTURE_ENV, GL_TEXTURE_ENV_COLOR, color);

		glTexEnvi(GL_TEXTURE_ENV, GL_COMBINE_ALPHA, GL_REPLACE);
		glTexEnvi(GL_TEXTURE_ENV, GL_SOURCE0_ALPHA, GL_PRIMARY_COLOR);

		glBegin(GL_TRIANGLES);
		glBindTexture(GL_TEXTURE_2D, water->getTextureID());

		float dong = 0.01;
	
		//glColor4f(1,1,1,0.5);
		
		for (int y = 1; y < verty_nums - 1; y++)
		{
			for (int x = 1; x < vertx_nums - 1; x++)
			{
				glMultiTexCoord2f(GL_TEXTURE1, waterVertex[y][x].uv1.x += dong, waterVertex[y][x].uv1.y);
				glMultiTexCoord2f(GL_TEXTURE2, waterVertex[y][x].uv2.x, waterVertex[y][x].uv2.y);
				//glTexCoord2f(waterVertex[y][x].uv2.x, waterVertex[y][x].uv2.y);
				glVertex3f(waterVertex[y][x].pos.x, waterVertex[y][x].pos.y, waterVertex[y][x].pos.z);

				glMultiTexCoord2f(GL_TEXTURE1, waterVertex[y + 1][x].uv1.x, waterVertex[y + 1][x].uv1.y);
				glMultiTexCoord2f(GL_TEXTURE2, waterVertex[y + 1][x].uv2.x, waterVertex[y + 1][x].uv2.y);
				glVertex3f(waterVertex[y + 1][x].pos.x, waterVertex[y + 1][x].pos.y, waterVertex[y + 1][x].pos.z);

				glMultiTexCoord2f(GL_TEXTURE1, waterVertex[y][x + 1].uv1.x, waterVertex[y][x + 1].uv1.y);
				glMultiTexCoord2f(GL_TEXTURE2, waterVertex[y][x + 1].uv2.x, waterVertex[y][x + 1].uv2.y);
				glVertex3f(waterVertex[y][x + 1].pos.x, waterVertex[y][x + 1].pos.y, waterVertex[y][x + 1].pos.z);

				//////////////////////////////////////////////////////////////////////////
				glMultiTexCoord2f(GL_TEXTURE1, waterVertex[y + 1][x].uv1.x, waterVertex[y + 1][x].uv1.y);
				glMultiTexCoord2f(GL_TEXTURE2, waterVertex[y + 1][x].uv2.x, waterVertex[y + 1][x].uv2.y);
				glVertex3f(waterVertex[y + 1][x].pos.x, waterVertex[y + 1][x].pos.y, waterVertex[y + 1][x].pos.z);

				glMultiTexCoord2f(GL_TEXTURE1, waterVertex[y + 1][x + 1].uv1.x, waterVertex[y + 1][x + 1].uv1.y);
				glMultiTexCoord2f(GL_TEXTURE2, waterVertex[y + 1][x + 1].uv2.x, waterVertex[y + 1][x + 1].uv2.y);
				glVertex3f(waterVertex[y + 1][x + 1].pos.x, waterVertex[y + 1][x + 1].pos.y, waterVertex[y + 1][x + 1].pos.z);

				glMultiTexCoord2f(GL_TEXTURE1, waterVertex[y][x + 1].uv1.x, waterVertex[y][x + 1].uv1.y);
				glMultiTexCoord2f(GL_TEXTURE2, waterVertex[y][x + 1].uv2.x, waterVertex[y][x + 1].uv2.y);
				glVertex3f(waterVertex[y][x + 1].pos.x, waterVertex[y][x + 1].pos.y, waterVertex[y][x + 1].pos.z);

				glEnable(GL_BLEND);
				glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_COLOR);

			}
		}

		glEnd();
		
		glDisable(GL_BLEND);
		glActiveTexture(GL_TEXTURE2);
		glDisable(GL_TEXTURE_2D);
		glActiveTexture(GL_TEXTURE1);
		glDisable(GL_TEXTURE_2D);
		glActiveTexture(GL_TEXTURE0);
		
		glColor4f(1, 1, 1, 1);
		glPopMatrix();


	}

	void CWater::update()
	{
		for (int y = 0; y < verty_nums; y++)
		{
			for (int x = 0; x < vertx_nums; x++)
			{
				if (y > 0 && waterVertex[y][x].cnt == 0 && waterVertex[y - 1][x].cnt > waveSpeed)
				{
					waterVertex[y][x].cnt += waveSpeed;
				}
				else
				{
					waterVertex[y][x].cnt += waveSpeed;
					waterVertex[y][x].pos.y = sin(waterVertex[y][x].cnt + x)*waveAmplitude;
				}
			}
		}
	}

	void CWater::create(GLuint wid, GLuint len, GLuint xnum, GLuint ynum, float waveSpeed, float waveAmplitude)
	{
		this->waveSpeed = waveSpeed;
		this->waveAmplitude = waveAmplitude;
		pixel_width = wid;
		pixel_length = len;

		vertx_nums = xnum;
		verty_nums = ynum;

		GLfloat step_wid = (float)pixel_width / (vertx_nums - 1);//水平相邻顶点的象素距离
		GLfloat step_len = (float)pixel_length / (verty_nums - 1);//垂直相邻顶点的象素距离
		GLfloat unit_u = 1.0f / (vertx_nums - 1);//u纹理值步进
		GLfloat unit_v = 1.0f / (verty_nums - 1);//v纹理值步进

		waterVertex = new Vertex*[verty_nums];
		for (int y = 0; y < verty_nums; y++)
		{
			waterVertex[y] = new Vertex[vertx_nums];
			for (int x = 0; x < vertx_nums; x++)
			{
				waterVertex[y][x].pos = Vector3D(x*step_wid, 0, y*step_len);
				waterVertex[y][x].uv1 = Vector2(x*unit_u * 5, (1.0 - y*unit_v) * 5);
				waterVertex[y][x].uv2 = Vector2(x*unit_u, (1.0 - y*unit_v));
				waterVertex[y][x].cnt = 0;
			}
		}

		water = new CCTexture("res/水/water.png");
		sky = new CCTexture("res/水/天空.jpg");
		waterNight = new CCTexture("res/水/waterNight.png");
		skyNight = new CCTexture("res/水/天空Night.png");

	}



	CWater::~CWater()
	{
	}

}

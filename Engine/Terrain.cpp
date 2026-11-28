#include "Engine.h"


namespace U3D
{
	int CTerrain::CurrentTex = 1;
	static int showType;
	static int ear = 0;
	GLuint CTerrain::pixel_length;
	GLuint CTerrain::pixel_width;
	GLuint CTerrain::map_width;
	GLuint CTerrain::map_length;
	GLuint CTerrain::vertx_nums;
	GLuint CTerrain::verty_nums;
	GLfloat CTerrain::height_ratio =6;
	CCTexture* CTerrain::heightMap = NULL;
	bool CTerrain::exist = false;

	CTerrain::CTerrain()
	{
		vertx_nums =100;
		verty_nums = 100;
		exist = true;
	}

	CTerrain::CTerrain(char *file, GLuint wid, GLuint len)
	{
		showType = 0;
		exist = true;
		pixel_width = wid;
		pixel_length =len;
		map_width = pixel_width;
		map_length = pixel_length;

		terrain_bw = CTextureManager::getInstance()->addTexture("res/混合图/alphaBlend.bmp");//加载alpha图
		if (terrain_bw->getImageData()==NULL)
		{
			terrain_bw = CTextureManager::getInstance()->addTexture("alphaMix", 4096, 4096, 32);
		}
		resultTexture = CTextureManager::getInstance()->addTexture("resultMix", 4096, 4096, 24);
		heightMap = CTextureManager::getInstance()->addTexture(file);
		terrain_brush[0] = CTextureManager::getInstance()->addTexture("res/地形资源/lowTile.bmp");
		terrain_brush[1] = CTextureManager::getInstance()->addTexture("res/地形资源/sand.bmp");

		vertx_nums = heightMap->getWidth();
		verty_nums = heightMap->getHeight();

		label = new CUI_Label("aa", "宋体", 24);

		buildVBOs();
		createAABBMATRIX();

		//if (CPlateForm::getInstance()->getfVBOSupported())
		//{
		//	//BuildVBOs(m_pVertices, m_pTexCoords);
		//}
	}

	void CTerrain::buildVBOs()
	{
		step_wid = (float)pixel_width / (vertx_nums - 1);
		step_len = (float)pixel_length / (verty_nums - 1);
		GLfloat unit_u = 1.0f / (vertx_nums - 1); //U纹理的步进值
		GLfloat unit_v = 1.0f / (verty_nums - 1);//v纹理的步进值
		nVertexCount = (vertx_nums)*(verty_nums); //继承NODE的顶点个数
		const int sw = 5;
		const int sh = 5;
	
		index = 0;
		m_VerTexs = new VSVERTEX[nVertexCount];
		memset(m_VerTexs, 0, sizeof(VSVERTEX)*vertx_nums*verty_nums);

		//地图必须要是奇数
		for (int z = 1; z < verty_nums; z += 2)
		{
			for (int x = 1; x < vertx_nums; x += 2)
			{
				//float u = (float)x / (vertx_nums - 1);
				//float v = (float)z / (verty_nums - 1);

				//1 4|
				//	 | 对应4个格子的左上
				//2 3|

				float u1 = (float)(x - 1) / (vertx_nums - 1);
				float v1 = (float)(z - 1) / (verty_nums - 1);

				float u2 = (float)(x - 1) / (vertx_nums - 1);
				float v2 = (float)z / (verty_nums - 1);

				float u3 = (float)x / (vertx_nums - 1);
				float v3 = (float)z / (verty_nums - 1);

				float u4 = (float)x / (vertx_nums - 1);
				float v4 = (float)(z - 1) / (verty_nums - 1);

				Vector3D tempPos;
				Vector2  tempTexCoord;


				//2 9 8
				//3 1 7
				//4 5 6

				//中心点：1
				tempPos = Vector3D(x*step_wid, getHeight(vertx_nums - 1 - x, z)*height_ratio, z*step_len);
				tempTexCoord = Vector2(1 - u3, v3);
				m_VerTexs[z*vertx_nums + x].Position = tempPos;
				m_VerTexs[z*vertx_nums + x].TexCoord = tempTexCoord;
				m_VerTexs[z*vertx_nums + x].TexCoord_map = tempTexCoord*sw;

				//左上：2
				tempPos = Vector3D((x - 1)*step_wid, getHeight(vertx_nums - 1 - (x - 1), (z - 1))*height_ratio, (z - 1)*step_len);
				tempTexCoord = Vector2(1 - u1, v1);
				m_VerTexs[(z - 1)*vertx_nums + (x - 1)].Position = tempPos;
				m_VerTexs[(z - 1)*vertx_nums + (x - 1)].TexCoord = tempTexCoord;
				m_VerTexs[(z - 1)*vertx_nums + (x - 1)].TexCoord_map = tempTexCoord*sw;

				//左中：3
				tempPos = Vector3D((x - 1)*step_wid, getHeight(vertx_nums - 1 - (x - 1), z)*height_ratio, z*step_len);
				tempTexCoord = Vector2(1 - u1, v1 + unit_v);
				m_VerTexs[z*vertx_nums + (x - 1)].Position = tempPos;
				m_VerTexs[z*vertx_nums + (x - 1)].TexCoord = tempTexCoord;
				m_VerTexs[z*vertx_nums + (x - 1)].TexCoord_map = tempTexCoord*sw;

				//左下：4
				tempPos = Vector3D((x - 1)*step_wid, getHeight(vertx_nums - 1 - (x - 1), z + 1)*height_ratio, (z + 1)*step_len);
				tempTexCoord = Vector2(1 - u2, v2 + unit_v);
				m_VerTexs[(z + 1)*vertx_nums + (x - 1)].Position = tempPos;
				m_VerTexs[(z + 1)*vertx_nums + (x - 1)].TexCoord = tempTexCoord;
				m_VerTexs[(z + 1)*vertx_nums + (x - 1)].TexCoord_map = tempTexCoord*sw;

				//中下：5
				tempPos = Vector3D(x*step_wid, getHeight(vertx_nums - 1 - x, z + 1)*height_ratio, (z + 1)*step_len);
				tempTexCoord = Vector2(1 - (u2 + unit_u), v2 + unit_v);
				m_VerTexs[(z + 1)*vertx_nums + x].Position = tempPos;
				m_VerTexs[(z + 1)*vertx_nums + x].TexCoord = tempTexCoord;
				m_VerTexs[(z + 1)*vertx_nums + x].TexCoord_map = tempTexCoord*sw;

				//右下：6
				tempPos = Vector3D((x + 1)*step_wid, getHeight(vertx_nums - 1 - (x + 1), z + 1)*height_ratio, (z + 1)*step_len);
				tempTexCoord = Vector2(1 - (u3 + unit_u), v3 + unit_v);
				m_VerTexs[(z + 1)*vertx_nums + (x + 1)].Position = tempPos;
				m_VerTexs[(z + 1)*vertx_nums + (x + 1)].TexCoord = tempTexCoord;
				m_VerTexs[(z + 1)*vertx_nums + (x + 1)].TexCoord_map = tempTexCoord*sw;

				//右中：7
				tempPos = Vector3D((x + 1)*step_wid, getHeight(vertx_nums - 1 - (x + 1), z)*height_ratio, z*step_len);
				tempTexCoord = Vector2(1 - (u3 + unit_u), v3);
				m_VerTexs[z*vertx_nums + (x + 1)].Position = tempPos;
				m_VerTexs[z*vertx_nums + (x + 1)].TexCoord = tempTexCoord;
				m_VerTexs[z*vertx_nums + (x + 1)].TexCoord_map = tempTexCoord*sw;

				//右上：8
				tempPos = Vector3D((x + 1)*step_wid, getHeight(vertx_nums - 1 - (x + 1), z - 1)*height_ratio, (z - 1)*step_len);
				tempTexCoord = Vector2(1 - (u4 + unit_u), v4);
				m_VerTexs[(z - 1)*vertx_nums + (x + 1)].Position = tempPos;
				m_VerTexs[(z - 1)*vertx_nums + (x + 1)].TexCoord = tempTexCoord;
				m_VerTexs[(z - 1)*vertx_nums + (x + 1)].TexCoord_map = tempTexCoord*sw;

				//中上：9
				tempPos = Vector3D(x*step_wid, getHeight(vertx_nums - 1 - x, z - 1)*height_ratio, (z - 1)*step_len);
				tempTexCoord = Vector2(1 - (u1 + unit_u), v1);
				m_VerTexs[(z - 1)*vertx_nums + x].Position = tempPos;
				m_VerTexs[(z - 1)*vertx_nums + x].TexCoord = tempTexCoord;
				m_VerTexs[(z - 1)*vertx_nums + x].TexCoord_map = tempTexCoord*sw;

				//左上：10
				tempPos = Vector3D((x - 1)*step_wid, getHeight(vertx_nums - 1 - (x - 1), (z - 1))*height_ratio, (z - 1)*step_len);
				tempTexCoord = Vector2(1 - u1, v1);
				m_VerTexs[(z - 1)*vertx_nums + (x - 1)].Position = tempPos;
				m_VerTexs[(z - 1)*vertx_nums + (x - 1)].TexCoord = tempTexCoord;
				m_VerTexs[(z - 1)*vertx_nums + (x - 1)].TexCoord_map = tempTexCoord*sw;
				++index;
			}//
		}
		
		//存定顶点法线
		int *polys_touch_vertex = new int[vertx_nums*verty_nums];
		memset(polys_touch_vertex, 0, sizeof(int)*vertx_nums*verty_nums);

		for (int z = 0; z < verty_nums-1; ++z)
		{
			int z_width = z * verty_nums;
			for (int x = 0; x < vertx_nums-1; ++x)
			{
				int z_width_x = z_width + x;
				{
					int i0 = z_width_x;
					int i1 = z_width_x + verty_nums;
					int i2 = z_width_x + 1;

					Vector3D u = m_VerTexs[i1].Position - m_VerTexs[i0].Position;
					Vector3D v = m_VerTexs[i2].Position - m_VerTexs[i0].Position;
					Vector3D n = u.cross(v);

					//对重复的顶点进行累加
					polys_touch_vertex[i0]++;
					polys_touch_vertex[i1]++;
					polys_touch_vertex[i2]++;
					//对法线的合向量计算
					m_VerTexs[i0].Normal += n;
					m_VerTexs[i1].Normal += n;
					m_VerTexs[i2].Normal += n;
				}
				{
					int i0 = z_width_x + 1;
					int i1 = z_width_x + verty_nums;
					int i2 = z_width_x + verty_nums + 1;

					Vector3D u = m_VerTexs[i1].Position - m_VerTexs[i0].Position;
					Vector3D v = m_VerTexs[i2].Position - m_VerTexs[i0].Position;
					Vector3D n = u.cross(v);

					//对重复的顶点进行累加
					polys_touch_vertex[i0]++;
					polys_touch_vertex[i1]++;
					polys_touch_vertex[i2]++;
					//对法线的合向量计算
					m_VerTexs[i0].Normal += n;
					m_VerTexs[i1].Normal += n;
					m_VerTexs[i2].Normal += n;
				}

			}
		}
		

		for (int i = 0; i <(vertx_nums-1)*(verty_nums-1); i++)
		{
			if (polys_touch_vertex[i] >= 1)
			{
				m_VerTexs[i].Normal /= polys_touch_vertex[i];
				m_VerTexs[i].Normal.normalize();
			}
		}
		delete[]polys_touch_vertex;

	}

	void CTerrain::LoadTerrainTile(CCTexture ter[], int num)
	{
		TileNum = num;
		m_TexTile = new CCTexture[num];
		for (int i = 0;i < num;++i)
			m_TexTile[i] = ter[i];

	}

	void CTerrain::draw(float deltaTime)
	{
		if (visible == false)
			return;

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
		rotateMatrix = tempx*tempy*tempz;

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
		glDisable(GL_LIGHTING);
		glMultMatrixf(world_matrix.mat);//把我们的世界矩阵变成openGL的矩阵
		
		glActiveTexture(GL_TEXTURE0);
		glEnable(GL_TEXTURE_2D);
		glBindTexture(GL_TEXTURE_2D, terrain_bw->getTextureID());
		glTexEnvi(GL_TEXTURE_ENV, GL_TEXTURE_ENV_MODE, GL_REPLACE);

		glActiveTexture(GL_TEXTURE1);
		glEnable(GL_TEXTURE_2D);
		glBindTexture(GL_TEXTURE_2D, resultTexture->getTextureID());
		glTexEnvi(GL_TEXTURE_ENV, GL_TEXTURE_ENV_MODE, GL_MODULATE);
	
		glActiveTexture(GL_TEXTURE2);
		glEnable(GL_TEXTURE_2D);
		glBindTexture(GL_TEXTURE_2D, terrain_brush[1]->getTextureID());
		glTexEnvi(GL_TEXTURE_ENV, GL_TEXTURE_ENV_MODE, GL_COMBINE);
		glTexEnvi(GL_TEXTURE_ENV, GL_COMBINE_RGB, GL_INTERPOLATE);

		//arg0
		glTexEnvi(GL_TEXTURE_ENV, GL_SOURCE0_RGB, GL_TEXTURE2);
		//arg1
		glTexEnvi(GL_TEXTURE_ENV, GL_SOURCE1_RGB, GL_TEXTURE1);
		//arg2
		glTexEnvi(GL_TEXTURE_ENV, GL_SOURCE2_RGB, GL_TEXTURE0);

		glActiveTexture(GL_TEXTURE3);
		glEnable(GL_TEXTURE_2D);
		glColor4fv(world_color.color);
		glBindTexture(GL_TEXTURE_2D, resultTexture->getTextureID());
		glTexEnvi(GL_TEXTURE_ENV, GL_TEXTURE_ENV_MODE, GL_COMBINE);
		glTexEnvi(GL_TEXTURE_ENV, GL_COMBINE_RGB, GL_MODULATE);
		glTexEnvi(GL_TEXTURE_ENV, GL_SOURCE0_RGB, GL_PREVIOUS);
		glTexEnvi(GL_TEXTURE_ENV, GL_SOURCE0_RGB, GL_PRIMARY_COLOR);
	
		cullQuatNode((vertx_nums-1) / 2, (vertx_nums-1) / 2, vertx_nums, Camera::getInstance()->getFrustrum());
		
		glActiveTexture(GL_TEXTURE3);
		glDisable(GL_TEXTURE_2D);
		glActiveTexture(GL_TEXTURE2);
		glDisable(GL_TEXTURE_2D);
		glActiveTexture(GL_TEXTURE1);
		glDisable(GL_TEXTURE_2D);
		glActiveTexture(GL_TEXTURE0);
		glEnable(GL_TEXTURE_2D);
		glTexEnvi(GL_TEXTURE_ENV, GL_TEXTURE_ENV_MODE, GL_MODULATE);
		
		glColor4f(1, 1, 1, 1);
		//glEnable(GL_LIGHTING);
		glPopMatrix(); 
		
		
	}

	void CTerrain::drawDebug()
	{
		/*label->setString("当前三角形数量:%d", index);
		label->setPosition(190,1,1);
		label->draw();*/

		glEnable(GL_TEXTURE_2D);
		if (Input::getKeyDown('1'))
		{
			showType = 0;
		}
		else if (Input::getKeyDown('2'))
		{
			showType = 1;
		}
		else if (Input::getKeyDown('3'))
		{
			showType = 2;
		}

		if (showType == 0)
		{
			glBindTexture(GL_TEXTURE_2D, terrain_bw->getTextureID());
			if (CPlateForm::getInstance()->getGameMode()==EDITMODE)
			{
				if (Input::getKeyDown(VK_F1))
					ear = 0;
				else if (Input::getKeyDown(VK_F5))
					ear = -1;
				 
					if (Input::getKeyDown(VK_F12))
					{
						terrain_bw->saveBmp("res/混合图/alphaBlend.bmp");
						MessageBox(CPlateForm::getInstance()->getHwnd(), L"ALPHA图保存成功", L"OK", NULL);
					}
 
				glTexSubImage2D(GL_TEXTURE_2D, 0, 0, 0, terrain_bw->getWidth(), terrain_bw->getHeight(), GL_RGBA, GL_UNSIGNED_BYTE, terrain_bw->getImageData());
			}
		}

		else if (showType == 1)
			glBindTexture(GL_TEXTURE_2D, heightMap->getTextureID());

		else if (showType == 2)
		{
			MouseData mousePos;
			glBindTexture(GL_TEXTURE_2D, resultTexture->getTextureID());
			if (Input::getMouseDown(MouseCode::RButton, &mousePos))
			{
				resultTexture->saveBmp("res/混合图/BlendPicture.bmp");
				MessageBox(CPlateForm::getInstance()->getHwnd(), L"保存成功", L"OK", NULL);
			}
		}

		
		glBegin(GL_TRIANGLE_STRIP);
		// 前侧面
		glTexCoord2f(1.0f, 0.0f); glVertex2f(440, 760);
		glTexCoord2f(1.0f, 1.0f); glVertex2f(440, 420);
		glTexCoord2f(0.0f, 0.0f); glVertex2f(0, 760);
		glTexCoord2f(0.0f, 1.0f); glVertex2f(0, 420);
		glEnd();
		glDisable(GL_TEXTURE_2D);
		Gizmo::drawArrowLine(Vector2(440, 755), Vector2(2, 755), sColor(1, 0, 0, 1));
		Gizmo::drawArrowLine(Vector2(430, 760), Vector2(430, 420), sColor(0,0,1, 1));
	}


	void CTerrain::update()
	{
		
		if (GetAsyncKeyState(VK_NUMPAD1))
			CurrentTex = 0;
		else if (GetAsyncKeyState(VK_NUMPAD2))
			CurrentTex = 1;
		else if (GetAsyncKeyState(VK_NUMPAD3))
			CurrentTex =2;

	}

	void CTerrain::brush_CircleFill(GLubyte *alphaTexData, int xc, int yc, int r)
	{
		static Vector2 oldxy = Vector2(0, 0);
		GLubyte newColor;
		GLubyte newColor1;
		GLubyte newColor2;
		GLubyte newAlpha;

		if (sqrt((xc - oldxy.x)*(xc - oldxy.x) + (yc - oldxy.y)*(yc - oldxy.y)) >= 6)
		{
			oldxy.x = xc;	oldxy.y = yc;
		}
		else
			return;

		//yc = terrain_bw->getHeight() - 1 - yc;
		xc = terrain_bw->getWidth() - 1 - xc;

		for (int j = yc - r; j <= yc + r; j++)
		{
			for (int i = xc - r; i <= xc + r; i++)
			{
				float len = (j - yc)*(j - yc) + (i - xc)*(i - xc);
				if (len <= r*r)
				{

					if (j<0 || i<0 || j >terrain_bw->getHeight()-1 || i>terrain_bw->getWidth() - 1)
					{
						continue;
					}


					float alpha = sqrt(len) / r;
					alpha = pow(cos(alpha*3.14159*0.5), 2);
			
						newColor = 255 * alpha + alphaTexData[(j * terrain_bw->getWidth() + i) * 4 + 0] * (1 - alpha);
						newColor1 = 255 * alpha + alphaTexData[(j * terrain_bw->getWidth() + i) * 4 + 1] * (1 - alpha);
						newColor2 = 255 * alpha + alphaTexData[(j * terrain_bw->getWidth() + i) * 4 + 2] * (1 - alpha);
						newAlpha = 255 * alpha + alphaTexData[(j * terrain_bw->getWidth() + i) * 4 + 3] * (1 - alpha);

						alphaTexData[(j * terrain_bw->getWidth() + i) * 4 + 0] = newColor;
						alphaTexData[(j * terrain_bw->getWidth() + i) * 4 + 1] = newColor1;
						alphaTexData[(j * terrain_bw->getWidth() + i) * 4 + 2] = newColor2;
						alphaTexData[(j * terrain_bw->getWidth() + i) * 4 + 3] = newAlpha;
					
				}
			}
		}
	}

	void CTerrain::erase_CircleFill(GLubyte *alphaTexData, int xc, int yc, int r)
	{
		static Vector2 oldxy = Vector2(0, 0);
		GLubyte newColor;
		GLubyte newColor1;
		GLubyte newColor2;
		GLubyte newAlpha;
		if (sqrt((xc - oldxy.x)*(xc - oldxy.x) + (yc - oldxy.y)*(yc - oldxy.y)) >= 6)
		{
			oldxy.x = xc;	oldxy.y = yc;
		}
		else
			return;

		yc = terrain_bw->getHeight() - 1 - yc;
		for (int j = yc - r; j <= yc + r; j++)
		{
			for (int i = xc - r; i <= xc + r; i++)
			{
				float len = (j - yc)*(j - yc) + (i - xc)*(i - xc);
				if (len <= r*r)
				{

					if (j<0 || i<0 || j >terrain_bw->getHeight() - 1 || i>terrain_bw->getWidth() - 1)
					{
						continue;
					}

					
					float alpha = sqrt(len) / r;
					alpha = pow(cos(alpha*3.14159*0.5), 2);

					newColor = 0 * alpha + alphaTexData[(j * terrain_bw->getWidth() + i) * 4 + 0] * (1 - alpha);
					newColor1 = 0 * alpha + alphaTexData[(j * terrain_bw->getWidth() + i) * 4 + 1] * (1 - alpha);
					newColor2 = 0 * alpha + alphaTexData[(j * terrain_bw->getWidth() + i) * 4 + 2] * (1 - alpha);
					newAlpha = 0 * alpha + alphaTexData[(j * terrain_bw->getWidth() + i) * 4 + 3] * (1 - alpha);

					alphaTexData[(j * terrain_bw->getWidth() + i) * 4 + 0] = newColor;
					alphaTexData[(j * terrain_bw->getWidth() + i) * 4 + 1] = newColor1;
					alphaTexData[(j * terrain_bw->getWidth() + i) * 4 + 2] = newColor2;
					alphaTexData[(j * terrain_bw->getWidth() + i) * 4 + 3] = newAlpha;

				}
			}
		}
}

	
	float CTerrain::getHeight(int x, int z)
	{
		return heightMap->getImageData()[x+z*vertx_nums];
	}

	float CTerrain::getFilpHeightX(int x, int z)
	{
		return heightMap->getImageData()[vertx_nums*z + (verty_nums - 1 - x)]*height_ratio;
	}



	float CTerrain::getPixelHeight(int x, int z)
	{
		int heiWid = vertx_nums - 1;
		int heiHei = verty_nums - 1;

		int daWid = pixel_width - 1;
		int daHei = pixel_length - 1;

		float hmap_height;

		//线性过滤
		float fw = heiWid / (float)daWid;
		float fh = heiHei / (float)daHei;

		float x0 = x*fw;
		float y0 = z*fh;

		int x1 = int(x0);
		int x2 = x1 + 1;

		int y1 = int(y0);
		int y2 = y1 + 1;

		if (x2 > heiWid)
			x2 = x1;
		if (y2 > heiHei)
			y2 = y1;
		//图中4个点的坐标

		float fx1 = x2 - x0;
		float fx2 = 1 - fx1;

		float fy1 = y2 - y0;
		float fy2 = 1 - fy1;

		float s1 = fx1*fy1;
		float s2 = fx2*fy1;
		float s3 = fx1*fy2;
		float s4 = fx2*fy2;


		//存点的时候点是反着存的，所以
		hmap_height = getFilpHeightX(x1, y1)*s1
			+ getFilpHeightX(x2, y1)*s2
			+ getFilpHeightX(x1, y2)*s3
			+ getFilpHeightX(x2, y2)*s4;//每个点的高度值

		return hmap_height;
	
	}



	void  CTerrain::texGen()
	{
		GLubyte *imageData_blend = NULL;

		CCTexture *temp = CTextureManager::getInstance()->addTexture("res/混合图/BlendPicture.bmp");
		if (temp->getImageData())
			imageData_blend = temp->getImageData();

		else
		{
			GLfloat hmap_height = 0;
			GLfloat iLastHeight = 0;//持续的高(高度计数器)
			GLfloat fBlend[4];//混合系数
			imageData_blend = resultTexture->getImageData();


			int heiWid = heightMap->getWidth() - 1;
			int heiHei = heightMap->getHeight() - 1;
			int daWid = resultTexture->getWidth() - 1;
			int daHei = resultTexture->getHeight() - 1;

			iLastHeight = -1;
			for (int i = 0; i < TileNum; i++)
			{
				iLastHeight++;
				m_TexTile[i].Tex->m_iLowHeight = iLastHeight;
				iLastHeight += 255/ TileNum-1;
				m_TexTile[i].Tex->m_iOptimalHeight = iLastHeight;
				m_TexTile[i].Tex->m_iHighHeight = (iLastHeight - m_TexTile[i].Tex->m_iLowHeight) + iLastHeight;
			}

			float fMapRatio = (float)((heightMap->getHeight() - 1)*1.0f) / (resultTexture->getHeight() - 1);//高度图的高/大图的高

			//对大图的宽高循环，根据高度图对每一个像素混合。
			for (int y = 0; y <= daHei; y++)//大图的高
			{
				for (int x = 0; x <= daWid; x++)//大图的宽
				{
					//线性滤波:目的：为了使不同高度的的颜色拼接显得有过渡效果(如果不用线性滤波拼接出来的图层之间没有过渡效果，都是一块块的)
					float  fHeightDataZ = y*fMapRatio;						//Z的高度数据
					int  iHeightDataZ = fHeightDataZ;
					int iHeightDataZ_1 = fHeightDataZ + 1;
					if (iHeightDataZ_1 >= heightMap->getHeight())//越界
						iHeightDataZ_1 = fHeightDataZ;

					float fPercentZ_1 = fHeightDataZ - iHeightDataZ;		//右下比例
					float fPercentZ = 1.0 - fPercentZ_1;					//左上

					float fHeightDataX = x*fMapRatio;							//X的高度数据
					int iHeightDataX = (int)fHeightDataX;
					int iHeightDataX_1 = iHeightDataX + 1;
					if (iHeightDataX_1 >= heightMap->getHeight())//越界
						iHeightDataX_1 = iHeightDataX;

					float fPercentX_1 = fHeightDataX - iHeightDataX;		//右下比例
					float fPercentX = 1.0f - fPercentX_1;
																
					//线性过滤
			
		
					//最终高度
					BYTE ucHeightZ_X = getHeight(iHeightDataX, iHeightDataZ);  //左上
					BYTE ucHeightZ_X_1 = getHeight(iHeightDataX_1, iHeightDataZ);//右上
					BYTE ucHeightZ_1_X = getHeight(iHeightDataX, iHeightDataZ_1);//左下
					BYTE ucHeightZ_1_X_1 = getHeight(iHeightDataX_1, iHeightDataZ_1);//右下

					BYTE hmap_height = BYTE(ucHeightZ_X * fPercentX * fPercentZ +
						ucHeightZ_X_1 * fPercentX_1 * fPercentZ +
						ucHeightZ_1_X * fPercentX * fPercentZ_1 +
						ucHeightZ_1_X_1 * fPercentX_1 * fPercentZ_1);

					GLfloat fTotalRed = 0;//混合好的R点
					GLfloat fTotalGreen = 0;//混合好的的G点
					GLfloat fTotalBlue = 0;//混合好的B点
			////////////////////////////////////////////////////////////////
					for (BYTE i = 0; i < TileNum; i++)
					{
						int uiTexX = x;
						int uiTexZ = y;
						int uiWidth = m_TexTile[i].getWidth();
						int uiHeight = m_TexTile[i].getHeight();
						while (uiTexX >= uiWidth)
						{
							uiTexX = uiTexX - uiWidth;
						}
						while (uiTexZ >= uiHeight)//越界
						{
							uiTexZ = uiTexZ - uiHeight;
						}
						BYTE * ucpBuffer = m_TexTile[i].getImageData();//临时保存图像数据
						BYTE ucRed = ucpBuffer[(uiTexZ * uiWidth + uiTexX) * 3];//图片格式为24位
						BYTE ucGreen = ucpBuffer[(uiTexZ * uiWidth + uiTexX) * 3 + 1];//计算每个像素的RGB值
						BYTE ucBlue = ucpBuffer[(uiTexZ * uiWidth + uiTexX) * 3 + 2];

						////////////////////////////////////////////////////////////////
								//----------对应4张图
						if (hmap_height < m_TexTile[i].Tex->m_iLowHeight ||
							hmap_height >m_TexTile[i].Tex->m_iHighHeight)
							fBlend[i] = 0.0f;//超出图导的高度范围
						else
						{
							if (hmap_height >= m_TexTile[i].Tex->m_iOptimalHeight)//大于最好高度值
							{
								if (i == TileNum - 1)//假如是最后一张图片
								{
									fBlend[i] = 1.0f;
								}
								else//假如是其它层图片
								{
									float fTemp1 = (float)m_TexTile[i].Tex->m_iHighHeight
										- m_TexTile[i].Tex->m_iOptimalHeight;
									float fTemp2 = (float)m_TexTile[i].Tex->m_iHighHeight
										- hmap_height;
									fBlend[i] = fTemp2 / fTemp1;
								}
							}
							else//小于最好高度值
							{
								if (i == 0)//假如是第一张图片
								{
									fBlend[i] = 1.0f;
								}
								else//假如是其它层图片
								{
									float fTemp1 = (float)m_TexTile[i].Tex->m_iOptimalHeight - m_TexTile[i].Tex->m_iLowHeight;
									float fTemp2 = (float)hmap_height - m_TexTile[i].Tex->m_iLowHeight;
									fBlend[i] = fTemp2 / fTemp1;
								}
							}
						}
						fTotalRed += ucRed*fBlend[i];		//新的混合RGB值=点像素的RGB*混合系数
						fTotalGreen += ucGreen*fBlend[i];
						fTotalBlue += ucBlue*fBlend[i];
					}
					imageData_blend[(y *resultTexture->getWidth()+ x) * 3 + 0] = fTotalRed;
					imageData_blend[(y *resultTexture->getWidth() + x) * 3 + 1] = fTotalGreen;
					imageData_blend[(y *resultTexture->getWidth() + x) * 3 + 2] = fTotalBlue;
				}
			}
			//resultTexture->setImageData(imageData_blend);
			resultTexture->saveBmp("res/混合图/BlendPicture.bmp");
		}
		glBindTexture(GL_TEXTURE_2D, resultTexture->getTextureID());
		glTexSubImage2D(GL_TEXTURE_2D, 0, 0, 0, resultTexture->getWidth(),resultTexture->getHeight(), GL_RGB, GL_UNSIGNED_BYTE, imageData_blend);

	}


	static float rad = 30.0f;
	//剔除四叉树节点
	void CTerrain::cullQuatNode(int iX, int iZ, int iEdgeVertNum, GLPlane *pPlanes)
	{
		GLAABB3D *pAabb = getAABBMATRIX(iX, iZ);//如果进来了就设置中心点为ix,iz
		
		if (pAabb->Cull(pPlanes, 6) == VSCULLED) //被刨除,什么也不做
		{
			return;
		}

		//最小单元格时绘制
		if (iEdgeVertNum ==17)				//控制3层:高度图顶点数257//
		{
			MouseData mouseData;
			Vector3D hitpos;
			bool ispress = false;
			GLRay3D godRay;
			static bool preState = false;
			bool nowState = false;

			if (CPlateForm::getInstance()->getGameMode()==EDITMODE)
			{
				if (Input::getKey(VK_SHIFT))
				{
					if (Input::getMouse(MouseCode::LButton, &mouseData))
					{
						godRay = CPlateForm::getInstance()->godCamera->getMouseRay(mouseData.mousePos);
						nowState = true;
					}
				}
			
				mouseData.scroll = 0;
				if (Input::getMouseWheel(&mouseData))
				{
					if (mouseData.scroll == 120)
						rad ++;
					else if (mouseData.scroll == -120)
						rad --;
				}
			}
			
			int forNum = (iEdgeVertNum - 1)*0.5;	//算出现在四叉树的中间点
			for (int z = iZ - forNum + 1; z < iZ + forNum; z += 2)
			{
				for (int x = iX - forNum+1; x < iX + forNum; x += 2)
				{
					Vector3D TN;//tempNormal
					Vector3D TP;//tempPoint
					Vector2	TC;//tempTexCoord
					Vector2	TCM;//tempTexCoord_map

					int IndexValue[10] = {
						z*vertx_nums + x,
						(z - 1)*vertx_nums + (x - 1),
						z*vertx_nums + (x - 1),
						(z + 1)*vertx_nums + (x - 1),
						(z + 1)*vertx_nums + x,
						(z + 1)*vertx_nums + (x + 1),
						z*vertx_nums + (x + 1),
						(z - 1)*vertx_nums + (x + 1),
						(z - 1)*vertx_nums + x,
						(z - 1)*vertx_nums + (x - 1)
					};
					glBegin(GL_TRIANGLE_FAN);
					for (int i = 0; i < 10; ++i)
					{
						//点：1-10
						TP = m_VerTexs[IndexValue[i]].Position;
						TN = m_VerTexs[IndexValue[i]].Normal;
						//TN = m_VerTexs[IndexValue[i]].Position+m_VerTexs[IndexValue[i]].Normal * 10;
						TC = m_VerTexs[IndexValue[i]].TexCoord;
						TCM = m_VerTexs[IndexValue[i]].TexCoord_map;
				
						glNormal3f(TN.x, TN.y, TN.z);
						glMultiTexCoord2f(GL_TEXTURE0, TC.x, TC.y);
						glMultiTexCoord2f(GL_TEXTURE1, TC.x, TC.y);
						glMultiTexCoord2f(GL_TEXTURE2, TCM.x, TCM.y);
						glVertex3f(TP.x, TP.y, TP.z);
					}glEnd();
					
					if (!preState&&nowState)
					{
					}
					else if (preState&&nowState)
					{
						if (Collider::Intersects(godRay, *getAABBMATRIX(x, z), Vector3D(0, 0, 0)))
						{
							GLTrianglePlane temp[8];
							for (int i = 0; i < 8;++i)
							{
								temp[i].set(m_VerTexs[IndexValue[0]].Position, m_VerTexs[IndexValue[i + 1]].Position, m_VerTexs[IndexValue[i + 2]].Position);
								if (Collider::Intersects(godRay, temp[i], hitpos))
								{
									CPlateForm::getInstance()->godCamera->IsPull = 1;
									brush_CircleFill(terrain_bw->getImageData(), hitpos.x/3, hitpos.z/3, rad);
									continue;
								}
							}
						}
					}
					else if(!nowState&&preState)
					{
						CPlateForm::getInstance()->godCamera->IsPull = 0;
					}
				}
			}
			preState = nowState;
			return;
		}

		int iChildOffset = ((iEdgeVertNum - 1) >> 2);
		int iChildEdgeVertNum = (iEdgeVertNum + 1) >> 1;	//貌似是在算在第几层

		//lower left
		cullQuatNode(iX - iChildOffset, iZ - iChildOffset, iChildEdgeVertNum, pPlanes);

		//lower right
		cullQuatNode(iX + iChildOffset, iZ - iChildOffset, iChildEdgeVertNum, pPlanes);

		//upper left
		cullQuatNode(iX - iChildOffset, iZ + iChildOffset, iChildEdgeVertNum, pPlanes);

		//upper right
		cullQuatNode(iX + iChildOffset, iZ + iChildOffset, iChildEdgeVertNum, pPlanes);

	}
	
	VSVERTEX* CTerrain::getRealData(int x, int z)
	{
		return &m_VerTexs[x+z*vertx_nums];
	}


	void CTerrain::createAABBMATRIX()
	{
		AABBMATRIX = new GLAABB3D[vertx_nums*verty_nums];
		memset(AABBMATRIX, 0, vertx_nums*verty_nums);

		int iEdgeVertNum = 3;				//边缘顶点数量
		while (iEdgeVertNum <= vertx_nums)
		{
			int iEdgeOffset = (iEdgeVertNum - 1) >> 1;//一半的偏移
			int iChildOffset = (iEdgeVertNum - 1) >> 2;//孩子的一般的偏移

			for (int z = iEdgeOffset; z < verty_nums-1; z += (iEdgeVertNum - 1))
			{
				for (int x = iEdgeOffset; x < vertx_nums-1; x += (iEdgeVertNum - 1))
				{
					if (iEdgeVertNum == 3)
					{
						VSVERTEX *iHeight[9];							//|为了取到m_VerTexs数组里的实际坐标
						//MIDDLE										//|这个循环应该就把所有的AABB矩阵都填满实际坐标
						iHeight[0] = getRealData(x, z);
						//TOP-LEFT
						iHeight[1] = getRealData(x - iEdgeOffset, z - iEdgeOffset);
						//TOP-MIDDLE
						iHeight[2] = getRealData(x, z - iEdgeOffset);
						//TOP-RIGHT
						iHeight[3] = getRealData(x + iEdgeOffset, z - iEdgeOffset);
						//RIGHT-MIDDLE
						iHeight[4] = getRealData(x + iEdgeOffset, z);
						//BOTTOM-RIGHT
						iHeight[5] = getRealData(x + iEdgeOffset, z + iEdgeOffset);
						//BOTTOM-MIDDLE
						iHeight[6] = getRealData(x, z + iEdgeOffset);
						//BOTTOM-LEFT
						iHeight[7] = getRealData(x - iEdgeOffset, z + iEdgeOffset);
						//LEFT-MIDDTL
						iHeight[8] = getRealData(x - iEdgeOffset, z);

						Vector3D vcMin = iHeight[0]->Position;
						Vector3D vcMax = iHeight[0]->Position;
						for (int i = 1; i < 9; i++)
						{
							if (vcMax.x < iHeight[i]->Position.x)
								vcMax.x = iHeight[i]->Position.x;

							if (vcMax.y < iHeight[i]->Position.y)
								vcMax.y = iHeight[i]->Position.y;

							if (vcMax.z < iHeight[i]->Position.z)
								vcMax.z = iHeight[i]->Position.z;

							if (vcMin.x > iHeight[i]->Position.x)
								vcMin.x = iHeight[i]->Position.x;

							if (vcMin.y > iHeight[i]->Position.y)
								vcMin.y = iHeight[i]->Position.y;

							if (vcMin.z > iHeight[i]->Position.z)
								vcMin.z = iHeight[i]->Position.z;

						}

						GLAABB3D Aabb;
						Aabb.Set(vcMin, vcMax);//取最小和最大点
						setAABBMATRIX(x, z, Aabb);//中心点和小AABB的中心点重合
					}
					else
					{
						GLAABB3D *iHeight[4];
						//LEFT-TOP CHILD 1
						iHeight[0] = getAABBMATRIX(x - iChildOffset, z - iChildOffset);

						//RIGHT-TOP CHILD 2
						iHeight[1] = getAABBMATRIX(x + iChildOffset, z - iChildOffset);

						//RIGHT-BOTTOM CHILD 3
						iHeight[2] = getAABBMATRIX(x + iChildOffset, z + iChildOffset);

						//LEFT-BOTTOM CHILD 4
						iHeight[3] = getAABBMATRIX(x - iChildOffset, z + iChildOffset);

						Vector3D vcMin = iHeight[0]->m_vcMin;
						Vector3D vcMax = iHeight[0]->m_vcMax;
						for (int i = 1; i < 4; i++)
						{
							if (vcMax.x < iHeight[i]->m_vcMax.x)
								vcMax.x = iHeight[i]->m_vcMax.x;

							if (vcMax.y < iHeight[i]->m_vcMax.y)
								vcMax.y = iHeight[i]->m_vcMax.y;

							if (vcMax.z < iHeight[i]->m_vcMax.z)
								vcMax.z = iHeight[i]->m_vcMax.z;

							if (vcMin.x > iHeight[i]->m_vcMin.x)
								vcMin.x = iHeight[i]->m_vcMin.x;

							if (vcMin.y > iHeight[i]->m_vcMin.y)
								vcMin.y = iHeight[i]->m_vcMin.y;

							if (vcMin.z > iHeight[i]->m_vcMin.z)
								vcMin.z = iHeight[i]->m_vcMin.z;

						}

						GLAABB3D Aabb;
						Aabb.Set(vcMin, vcMax);
						setAABBMATRIX(x, z, Aabb);
						
					}
				}
			}
			iEdgeVertNum = (iEdgeVertNum << 1) - 1;
		}
	}



	void CTerrain::setAABBMATRIX(int iX, int iY, GLAABB3D &aabb)
	{
		AABBMATRIX[iX + iY*vertx_nums]=aabb;
	}

	GLAABB3D *CTerrain::getAABBMATRIX(int iX, int iY)
	{
		return &AABBMATRIX[iX+iY*vertx_nums];
	}


	float CTerrain::_getHeight(float x, float y)
	{
 		float fWidth = pixel_width*0.5;
 				if (x > fWidth || x < -fWidth ||
 					y > fWidth || y < -fWidth)
 				{
 					return 9999.0f;
 				}
 				
 				float fTempBase = 1.0f / 255.0f * verty_nums;
 				// (-fHalfWidth, -fHalfWidth)
 				float fXLength = x - (-0);
 				float fYLength = y - (-0);
 				float fXTileIndex = fXLength / step_len;
 				float fYTileIndex = fYLength / step_len;
 				UINT uiXTileIndex = static_cast<UINT>(fXTileIndex);
 				UINT uiYTileIndex = static_cast<UINT>(fYTileIndex);
 				// ( uiXTileIndex, uiYTileIndex )
 		
 				/*
 				2-----3
 				|    /|
 				|  /  |
 				|/    |
 				0-----1
 				*/
 				//heightMap->getImageData()[x + z*vertx_nums];
 				float fHeight0 = heightMap->getImageData()[uiXTileIndex+uiYTileIndex *heightMap->getWidth()] *2/** fTempBase*/;
 				float fHeight1 = heightMap->getImageData()[(uiXTileIndex + 1)+uiYTileIndex *heightMap->getWidth()]*2 /** fTempBase*/;
 				float fHeight2 = heightMap->getImageData()[uiXTileIndex+(uiYTileIndex + 1) *heightMap->getWidth()]*2 /** fTempBase*/;
 				float fHeight3 = heightMap->getImageData()[(uiXTileIndex+1)+(uiYTileIndex + 1) *heightMap->getWidth()]*2 /** fTempBase*/;
 		
 		
 				float t1 = fHeight0;
 				float t2 = fHeight1;
 				float b1 = fHeight2;
 				float b2 = fHeight3;
 		
 				float x_pct = fXTileIndex - uiXTileIndex;
 				float y_pct = fYTileIndex - uiYTileIndex;
 		
 				float midpoint = (b1 + t2) / 2.0f;
 		
 				if (x_pct + y_pct <= 1) {
 					b2 = midpoint + (midpoint - t1);
 				}
 				else {
 					t1 = midpoint + (midpoint - b2);
 				}
 		
 				float t = (t1 * (1 - x_pct)) + (t2 * (x_pct));
 				float b = (b1 * (1 - x_pct)) + (b2 * (x_pct));
 		
 				float h = (t * (1 - y_pct)) + (b * (y_pct));
 		
 				return h;
		//return  0;
	}
	
	
	bool CTerrain::getVertex(float px, float pz, Vector3D *vertexs)
	{
		int col, row;
		float xx, zz;
		xx= px / (map_width / float(vertx_nums - 1));
		zz= pz / (map_length / float(verty_nums - 1));
		
		px = xx;
		pz = zz;
		
		col = (int)px;
		row = (int)pz;

		vertexs[0] = m_VerTexs[row*verty_nums+col].Position;
		//vertexs[0].y=getPixelHeight(vertexs[0].x, vertexs[0].z);

		vertexs[1] = m_VerTexs[row*verty_nums + col + 1].Position;
		//vertexs[1].y = getPixelHeight(vertexs[1].x, vertexs[1].z);

 		vertexs[2] = m_VerTexs[(row + 1)*verty_nums + col].Position;
		//vertexs[2].y = getPixelHeight(vertexs[2].x, vertexs[2].z);

		vertexs[3] = m_VerTexs[(row + 1)*verty_nums + col + 1].Position;
		//vertexs[3].y = getPixelHeight(vertexs[3].x, vertexs[3].z);
		return true;
	}


	CTerrain::~CTerrain()
	{
	
	}
}

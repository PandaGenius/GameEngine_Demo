#include"Engine.h"



namespace U3D
{

	CSkyBox::CSkyBox(char **Texture)
	{
		this->texTure = Texture;
	}


	void CSkyBox::create(float fSize)
	{
		fHlafSize = fSize*0.5f;
	
		glGenTextures(1, &cubeTexture);
		glBindTexture(GL_TEXTURE_CUBE_MAP, cubeTexture);//创建立方体纹理对象
														
		glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_MAG_FILTER, GL_LINEAR);//设置立方体纹理过滤方式
		glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);
		glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
		glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
		glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_WRAP_R, GL_CLAMP_TO_EDGE);
		glPixelStorei(GL_UNPACK_ALIGNMENT, 1);


		GLenum _CUBE[6] = { GL_TEXTURE_CUBE_MAP_POSITIVE_X,//右
			GL_TEXTURE_CUBE_MAP_NEGATIVE_X,					//左
			GL_TEXTURE_CUBE_MAP_POSITIVE_Y,					//上
			GL_TEXTURE_CUBE_MAP_NEGATIVE_Y,					//下
			GL_TEXTURE_CUBE_MAP_POSITIVE_Z,					//后
			GL_TEXTURE_CUBE_MAP_NEGATIVE_Z };				//前	

		/*char *texTure[6] = {"res/skyBox/skybox_left.bmp",
							"res/skyBox/skybox_right.bmp",
							"res/skyBox/skybox_top.bmp",
							"res/skyBox/skybox_bottom.bmp" ,
							"res/skyBox/skybox_front.bmp",
							"res/skyBox/skybox_back.bmp"
		};*/
		

		if (texTure == NULL)
		{
			texTure = new char*[6];
			texTure[0] = "res/skyBox/skybox_left.bmp";
			texTure[1] = "res/skyBox/skybox_right.bmp";
			texTure[2] = "res/skyBox/skybox_top.bmp";
			texTure[3] = "res/skyBox/skybox_bottom.bmp";
			texTure[4] = "res/skyBox/skybox_back.bmp";
			texTure[5] = "res/skyBox/skybox_front.bmp";
		}
		CCTexture *tex;
		for (int i = 0; i < 6; i++)
		{
			//指定立方体6个面纹理 
			tex = CTextureManager::getInstance()->addTexture(texTure[i]);
			glTexImage2D(_CUBE[i], 0, tex->getType(), tex->getWidth(), tex->getHeight(), 0, tex->getType(), GL_UNSIGNED_BYTE, tex->getImageData());
		}
		delete tex;
		glGenerateMipmap(GL_TEXTURE_CUBE_MAP);//为立方体每个面生成多级纹理

	}
	

	void CSkyBox::draw(float deltaTime)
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
		 

		if (CPlateForm::getInstance()->getGameMode()!=EDITMODE)
		{
			Vector3D &camerPos = Camera::getInstance()->getPosition();
			glTranslatef(camerPos.x, camerPos.y, camerPos.z);
		}
		else
		{
			Vector3D &GodCamerPos = CPlateForm::getInstance()->godCamera->getPosition();
			glTranslatef(GodCamerPos.x, GodCamerPos.y, GodCamerPos.z);
		}
		glMultMatrixf(world_matrix.mat);//把我们的世界矩阵变成openGL的矩阵
		glDepthMask(GL_FALSE);//禁止深度写入
		glEnable(GL_TEXTURE_CUBE_MAP);//激活立方体纹理
		glBindTexture(GL_TEXTURE_CUBE_MAP, cubeTexture);//指定当前立方体纹理为活动纹理

		//前
		glBegin(GL_QUADS);
		glNormal3f(0, 1, 0);
		glTexCoord3f(-1.0f, -1.0f, 1.0);	glVertex3f(-fHlafSize, fHlafSize, fHlafSize);
		glTexCoord3f(1.0f, -1.0f, 1.0);		glVertex3f(fHlafSize, fHlafSize, fHlafSize);
		glTexCoord3f(1.0f, 1.0f, 1.0);		glVertex3f(fHlafSize, -fHlafSize, fHlafSize);
		glTexCoord3f(-1.0f, 1.0f, 1.0f);	glVertex3f(-fHlafSize, -fHlafSize, fHlafSize);
		glEnd();

		//后
		glBegin(GL_QUADS);
		glNormal3f(0, 1, 0);
		glTexCoord3f(1.0, -1.0, -1);	glVertex3f(fHlafSize, fHlafSize, -fHlafSize);
		glTexCoord3f(-1.0, -1.0, -1.0);	glVertex3f(-fHlafSize, fHlafSize, -fHlafSize);
		glTexCoord3f(-1.0f, 1.0f, -1.0f);	glVertex3f(-fHlafSize, -fHlafSize, -fHlafSize);
		glTexCoord3f(1.0f, 1.0f, -1.0);	glVertex3f(fHlafSize, -fHlafSize, -fHlafSize);
		glEnd();

		//上
		glBegin(GL_QUADS);
		glNormal3f(0, 1, 0);
		glTexCoord3f(1.0f, 1.0f,-1.0);		 glVertex3f(-fHlafSize, fHlafSize, -fHlafSize);
		glTexCoord3f(-1.0f, 1.0f,-1.0);		 glVertex3f(fHlafSize, fHlafSize, -fHlafSize);
		glTexCoord3f(-1.0f, 1.0f,1.0);		 glVertex3f(fHlafSize, fHlafSize, fHlafSize);
		glTexCoord3f(1.0f, 1.0f,1.0);		 glVertex3f(-fHlafSize, fHlafSize, fHlafSize);
		glEnd();


		//下
		glBegin(GL_QUADS);
		glNormal3f(0, 1, 0);
		glTexCoord3f(1.0f, -1.0f, -1.0); glVertex3f(-fHlafSize, -fHlafSize, -fHlafSize);
		glTexCoord3f(1.0f, -1.0f, 1.0); glVertex3f(-fHlafSize, -fHlafSize, fHlafSize);
		glTexCoord3f(-1.0f, -1.0f, 1.0); glVertex3f(fHlafSize, -fHlafSize, fHlafSize);
		glTexCoord3f(-1.0f, -1.0f, -1.0); glVertex3f(fHlafSize, -fHlafSize, -fHlafSize);
		glEnd();

		//左	
		glBegin(GL_QUADS);
		glNormal3f(0, 1, 0);
		glTexCoord3f(-1.0f, -1.0f, 1.0);glVertex3f(-fHlafSize, fHlafSize, fHlafSize);
		glTexCoord3f(-1.0f, 1.0f, 1.0);glVertex3f(-fHlafSize, -fHlafSize, fHlafSize);
		glTexCoord3f(-1.0f, 1.0f, -1.0);glVertex3f(-fHlafSize, -fHlafSize, -fHlafSize);
		glTexCoord3f(-1.0f, -1.0f, -1.0);glVertex3f(-fHlafSize, fHlafSize, -fHlafSize);
		glEnd();


		//右
		glBegin(GL_QUADS);
		glNormal3f(0, 1, 0);
		glTexCoord3f(1.0f, -1.0f, -1.0);glVertex3f(fHlafSize, fHlafSize, -fHlafSize);
		glTexCoord3f(1.0f, 1.0f, -1.0);	glVertex3f(fHlafSize, -fHlafSize, -fHlafSize);
		glTexCoord3f(1.0f, 1.0f, 1.0);	glVertex3f(fHlafSize, -fHlafSize, fHlafSize);
		glTexCoord3f(1.0f, -1.0f, 1.0);glVertex3f(fHlafSize, fHlafSize, fHlafSize);
		glEnd();

		glDisable(GL_TEXTURE_CUBE_MAP);
		glDepthMask(GL_TRUE);
		
		glColor4f(1, 1, 1, 1);
		glPopMatrix();
	}

	static float rotAngle = 0.0f;
	void CSkyBox::update()
	{
		rotAngle+=0.035;
		setAngleY(rotAngle);
	}

	CSkyBox::~CSkyBox()
	{
	
	
	}




//
//CSkyBox::CSkyBox()
//	:half_x(2000), y(2000), half_z(2000)
//{
//	
//	CCTexture *tex;
//
//	GLenum  cube[6] = { GL_TEXTURE_CUBE_MAP_POSITIVE_X,
//		GL_TEXTURE_CUBE_MAP_NEGATIVE_X,
//		GL_TEXTURE_CUBE_MAP_POSITIVE_Y,
//		GL_TEXTURE_CUBE_MAP_NEGATIVE_Y,
//		GL_TEXTURE_CUBE_MAP_POSITIVE_Z,
//		GL_TEXTURE_CUBE_MAP_NEGATIVE_Z };
//
// char *szCubeFaces[6] = {
//		"res/Terrain_posx_0001.png",
//		"res/Terrain_negx_0001.png",
//		"res/Terrain_posy_0001.png",
//		"res/Terrain_negy_0001.png",
//		"res/Terrain_negz_0001.png",
//		"res/Terrain_posz_0001.png" };
//
//	glCullFace(GL_BACK);//剔除背面
//	glFrontFace(GL_CCW);//设置逆时针方向为正面
//	
//	glGenTextures(1, &cubeTexture);
//	glBindTexture(GL_TEXTURE_CUBE_MAP, cubeTexture);//创建立方体纹理对象
//
//													//设置立方体纹理过滤方式
//	glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
//	glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);
//	glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
//	glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
//	glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_WRAP_R, GL_CLAMP_TO_EDGE);
//	glPixelStorei(GL_UNPACK_ALIGNMENT, 1);
//
//	for (int i = 0; i < 6; i++)
//	{
//		tex = CTextureManager::getInstance()->addTexture(szCubeFaces[i]);
//		glTexImage2D(cube[i], 0, tex->getType(), tex->getWidth(), tex->getHeight(), 0, tex->getType(), GL_UNSIGNED_BYTE, tex->getImageData());
//	}
//	delete tex;
//	glGenerateMipmap(GL_TEXTURE_CUBE_MAP);//为立方体每个面生成多级纹理
//
//}
//
//void CSkyBox::draw()
//{
//	Vector3D temp = Camera::getInstance()->getPosition();
//	glTranslatef(temp.x, temp.y, temp.z);
//	glPushMatrix();
//
//	glDepthMask(GL_FALSE);
//	glEnable(GL_TEXTURE_CUBE_MAP);//激活立方体纹理
//	glBindTexture(GL_TEXTURE_CUBE_MAP, cubeTexture);//指定当前立方体纹理为活动纹理
//
//													//用立方体纹理绘制场景
//													//正
//	glNormal3f(0.0f, 0.0f, 1.0f);
//	glBegin(GL_TRIANGLE_STRIP);
//	glTexCoord3f(-1.0f, 1.0f, 1.0f);
//	glVertex3f(0.5, -0.5, 0.5);
//	glTexCoord3f(-1.0f, -1.0f, 1.0f);
//	glVertex3f(0.5, 0.5, 0.5);
//	glTexCoord3f(1.0f, 1.0f, 1.0f);
//	glVertex3f(-0.5, -0.5, 0.5);
//	glTexCoord3f(1.0f, -1.0f, 1.0f);
//	glVertex3f(-0.5, 0.5, 0.5);
//	glEnd();
//
//	// 左侧面
//	glNormal3f(-1.0f, 0.0f, 0.0f);
//	glBegin(GL_TRIANGLE_STRIP);
//	glTexCoord3f(-1.0f, 1.0f, -1.0f);
//	glVertex3f(-0.5, -0.5, 0.5);
//	glTexCoord3f(-1.0f, -1.0f, -1.0f);
//	glVertex3f(-0.5, 0.5, 0.5);
//	glTexCoord3f(-1.0f, 1.0f, 1.0f);
//	glVertex3f(-0.5, -0.5, -0.5);
//	glTexCoord3f(-1.0f, -1.0f, 1.0f);
//	glVertex3f(-0.5, 0.5, -0.5);
//	glEnd();
//
//
//
//	// 后侧面
//	glNormal3f(0.0f, 0.0f, -1.0f);					// 法线背向观察者
//	glBegin(GL_TRIANGLE_STRIP);
//	glTexCoord3f(1.0f, 1.0f, -1.0f);
//	glVertex3f(-0.5, -0.5, -0.5);
//	glTexCoord3f(1.0f, -1.0f, -1.0f);
//	glVertex3f(-0.5, 0.5, -0.5);
//	glTexCoord3f(-1.0f, 1.0f, -1.0f);
//	glVertex3f(0.5, -0.5, -0.5);
//	glTexCoord3f(-1.0f, -1.0f, -1.0f);
//	glVertex3f(0.5, 0.5, -0.5);
//	glEnd();
//
//	// 右侧面
//	// 法线朝右
//	glNormal3f(1.0f, 0.0f, 0.0f);
//	glBegin(GL_TRIANGLE_STRIP);
//	glTexCoord3f(1.0f, 1.0f, 1.0f);
//	glVertex3f(0.5, -0.5, -0.5);
//	glTexCoord3f(1.0f, -1.0f, 1.0f);
//	glVertex3f(0.5, 0.5, -0.5);
//	glTexCoord3f(1.0f, 1.0f, -1.0f);
//	glVertex3f(0.5, -0.5, 0.5);
//	glTexCoord3f(1.0f, -1.0f, -1.0f);
//	glVertex3f(0.5, 0.5, 0.5);
//	glEnd();
//
//
//	//上
//	glNormal3f(0.0f, 1.0f, 0.0f);					// 法线向上
//	glBegin(GL_TRIANGLE_STRIP);
//	glTexCoord3f(-1.0f, 1.0f, -1.0f);
//	glVertex3f(0.5, 0.5, 0.5);
//	glTexCoord3f(-1.0f, 1.0f, 1.0f);
//	glVertex3f(0.5, 0.5, -0.5);
//	glTexCoord3f(1.0f, 1.0f, -1.0f);
//	glVertex3f(-0.5, 0.5, 0.5);
//	glTexCoord3f(1.0f, 1.0f, 1.0f);
//	glVertex3f(-0.5, 0.5, -0.5);
//	glEnd();
//
//	//下
//	glNormal3f(0.0f, -1.0f, 0.0f);					// 法线朝下
//	glBegin(GL_TRIANGLE_STRIP);
//	glTexCoord3f(-1.0f, -1.0f, 1.0f);
//	glVertex3f(0.5, -0.5, -0.5);
//	glTexCoord3f(-1.0f, -1.0f, -1.0f);
//	glVertex3f(0.5, -0.5, 0.5);
//	glTexCoord3f(1.0f, -1.0f, 1.0f);
//	glVertex3f(-0.5, -0.5, -0.5);
//	glTexCoord3f(1.0f, -1.0f, -1.0f);
//	glVertex3f(-0.5, -0.5, 0.5);
//	glEnd();
//
//
//
//
//
//	glPopMatrix();
//glDisable(GL_TEXTURE_CUBE_MAP);
//glDepthMask(GL_TRUE);
//}
//
//CSkyBox::~CSkyBox()
//{
//	glDeleteTextures(1, &cubeTexture);
//}

}

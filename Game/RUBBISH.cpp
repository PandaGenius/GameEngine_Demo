#include "stdafx.h"



//画法线
/*int  he = (verty_nums - 1)*(vertx_nums - 1);
for (int z = 0; z < he; ++z)
{
Gizmo::drawLine3D(m_VerTexs[z].Position, m_VerTexs[z].Position + m_VerTexs[z].Normal * 10, sColor(1, 0, 0, 0));
}*/

//else if(_hits &&CPlayer::getInstance()->getHp()>1 && hp_enemy > 0)
//{
//	setstate(enemy_hitssx);
//}
//else  if (_hits&&CPlayer::getInstance()->getHp() > 0 && hp_enemy>0)        //-------打击
//{
//	setstate(enemy_attack);
//
//	static int h = 0;
//	h++;
//	static int g = 0;
//	g++;
//	if (h % 100 == 0)
//	{
//		//CPlayer::getInstance()->setHp(CPlayer::getInstance()->getHp() - (attack_enemy - CPlayer::getInstance()->define));
//	}
//
//	//----设置为0
//	if (CPlayer::getInstance()->getHp() <= 0)
//	{
//		CPlayer::getInstance()->setHp(0);
//	}
//}
//else  if (_hits&&CPlayer::getInstance()->getHp() <= 0 && hp_enemy>0)
//{
//	setstate(enemy_walk);
//	static float dirs = -1;
//	static int k = 0;
//	if (gai == false)
//	{
//		k++;
//	}
//	//----走过的距离
//	distance = getPosition() - keep;
//	//----敌人当前的方向向量
//	dis = getPosition().Normalize();
//	dis = dis*dirs;
//	float angley = atan2f(dis.x, dis.z)*180.0 / 3.14;
//	setAngleY(angley);

//	if (k > 500)
//	{
//		dirs = 1;
//		gai = true;
//	}

//	if (gai == true)
//	{
//		k--;
//	}
//	//----还原--
//	if (k <= 0)
//	{
//		dirs = -1;
//		gai = false;
//	}
//	setPosition(getPosition().x + dis.x, getPosition().y, getPosition().z + dis.z);
//}
//、、、、、、17.5.20老版的存图片方法/////////////////////////////////////////////////////////////////
//CCTexture*progressBar[2];//两个进度条1:底图---2:读条图
//CCTexture *hecheng[6];//合成的特效
//CCTexture *PickUpHint;//捡起来提示的背景图
//CCTexture *hintnoaxe;//提示没有斧头
//CCTexture *NpcDialogTex[4];
//CCTexture *hurt_regain[2];//受伤图和回血图片
//loadingResource
/*for (int i = 0;i < 2;++i)
{
if (i == 0)
progressBar[i] = CTextureManager::getInstance()->addTexture("res/特效/读条黑底.png");
else if (i == 1)
progressBar[i] = CTextureManager::getInstance()->addTexture("res/特效/读条橙条.png");
}
for (int i = 0;i < 6;++i)
{
char temp[128];
sprintf(temp, "res/特效/HCtexiao%d.png",i+1);
hecheng[i] = CTextureManager::getInstance()->addTexture(temp);
}
PickUpHint = CTextureManager::getInstance()->addTexture("res/特效/back.png");
hintnoaxe = CTextureManager::getInstance()->addTexture("res/特效/没斧头.png");
NpcDialogTex[0]= CTextureManager::getInstance()->addTexture("res/UI/blackDialog.png");
hurt_regain[0]= CTextureManager::getInstance()->addTexture("res/UI/掉血.png");
hurt_regain[1]= CTextureManager::getInstance()->addTexture("res/UI/恢复.png");*/
///////////////////////////////////////////////////////////////////////////////////////////////////



//////////错误的摄像机跟随逻辑/////////////////////////////////////////////////////////////////////////////////
//  			float nowAngleX,nowAngleY;
//  			float x,y, z;
//  			Vector3D nowLook= Camera::getInstance()->getLook();
//  			y = nowLook.y;
//  			z = nowLook.z;
//  			nowAngleX = -atan2(y,z)*180/GL_PI;
//  
//  			x = nowLook.x;
//  			z = nowLook.z;
//  			nowAngleY = atan2(x, z) * 180 / GL_PI;
//  
//  			axeHand->setAngleX(nowAngleX);
//  			axeHand->setAngleY(nowAngleY);
// 
//  			float l = 100 *sin(nowAngleX*GL_PI/180);
//  			//float xx = 50 / cos(nowAngleX*GL_PI/180);
// 			//Vector3D C = nowLook+l;
// 			Vector3D C = nowLook*l;

//axeHand->setPosition(C);





//2017.5.19////////老版本的移动函数//////////////////////////////////////////////////////////////////////////////////////
// 			if (where_ == 1)
// 			{
// 				if (walk_Front.x > 500 && walk_Front.z > 500 && walk_Front.x < 11788 && walk_Front.z < 11788)
// 					setPosition(walk_Front.x, U3D::CTerrain::getPixelHeight(walk_Front.x, walk_Front.z) + jump_high, walk_Front.z);
// 				else
// 					setPosition(getPosition().x, getPosition().y, getPosition().z);
// 			}
// 			else if (where_ == 2)
// 			{
// 				if (walk_Back.x > 500 && walk_Back.z > 500 && walk_Back.x < 11788 && walk_Back.z < 11788)
// 					setPosition(walk_Back.x, U3D::CTerrain::getPixelHeight(walk_Back.x, walk_Back.z) + jump_high, walk_Back.z);
// 				else
// 					setPosition(getPosition().x, getPosition().y, getPosition().z);
// 			}
// 			else if (where_ == 3)
// 			{
// 				if (walk_left.x > 500 && walk_left.z > 500 && walk_left.x < 11788 && walk_left.z < 11788)
// 					setPosition(walk_left.x, U3D::CTerrain::getPixelHeight(walk_left.x, walk_left.z) + jump_high, walk_left.z);
// 				else
// 					setPosition(getPosition().x, getPosition().y, getPosition().z);
// 			}
// 			else if (where_ == 4)
// 			{
// 				if (walk_right.x > 500 && walk_right.z > 500 && walk_right.x < 11788 && walk_right.z < 11788)
// 					setPosition(walk_right.x, U3D::CTerrain::getPixelHeight(walk_right.x, walk_right.z) + jump_high, walk_right.z);
// 				else
// 					setPosition(getPosition().x, getPosition().y, getPosition().z);
// 			}
// 			else if (where_ == 0)
// 				setPosition(getPosition().x, U3D::CTerrain::getPixelHeight(getPosition().x, getPosition().z) + jump_high, getPosition().z);

// 			Vector3D cameraDe=Vector3D(0,170,30);
// 			cameraDe += getPosition();






//2017.5.19让手永远再摄像机前面
//MouseData mouseData;
//if (Input::getMouse(MouseCode::LButton, &mouseData))
//{
//	Vector2 delta;
//	angleY = angleY + (-mouseData.delta.x)*0.25;
//	angleX = angleX + mouseData.delta.y*0.25;
//}

//	Camera::getInstance()->allVecInit();
//	Camera::getInstance()->rightRotate(angleX);
//	Camera::getInstance()->upRotate(-angleY + 180);
//	Camera::getInstance()->getViewMatrix();


// 		float angleY = getAngle().y + Camera::getInstance()->getMouseDelta().x;
// 		float angleX = getAngle().x + Camera::getInstance()->getMouseDelta().y;
// 		setAngleX(angleX);
// 		setAngleY(angleY);



//Vector3D AxisCenter = pos;/* { t._14,t._24,t._34 }*/;
//xAxis.Set(AxisCenter,Vector3D(AxisCenter.x + aabbHit.length, AxisCenter.y, AxisCenter.z));
//yAxis.Set(AxisCenter, Vector3D(AxisCenter.x, AxisCenter.y + aabbHit.height, AxisCenter.z));
//zAxis.Set(AxisCenter, Vector3D(AxisCenter.x , AxisCenter.y, AxisCenter.z + aabbHit.width));




//2017.4.22以前的纹理混合
//glPushMatrix();
//glMultMatrixf(world_matrix.mat);//把我们的世界矩阵变成openGL的矩阵

//glActiveTexture(GL_TEXTURE1);
//glEnable(GL_TEXTURE_2D);
//glBindTexture(GL_TEXTURE_2D, terrain_bw->getTextureID());
//glTexEnvi(GL_TEXTURE_ENV, GL_TEXTURE_ENV_MODE, GL_REPLACE);
// 
// if (GetAsyncKeyState('W')&0x8000)
// {
// 
// }

//glActiveTexture(GL_TEXTURE2);
//glEnable(GL_TEXTURE_2D);
//glBindTexture(GL_TEXTURE_2D, resultTexture->getTextureID());
//glTexEnvi(GL_TEXTURE_ENV, GL_TEXTURE_ENV_MODE, GL_REPLACE);


//glActiveTexture(GL_TEXTURE3);
//glEnable(GL_TEXTURE_2D);
//glBindTexture(GL_TEXTURE_2D, sandTexture->getTextureID());
//glTexEnvi(GL_TEXTURE_ENV, GL_TEXTURE_ENV_MODE, GL_COMBINE);
//glTexEnvi(GL_TEXTURE_ENV, GL_COMBINE_RGB, GL_INTERPOLATE);
////arg0
//glTexEnvi(GL_TEXTURE_ENV, GL_SOURCE0_RGB, GL_TEXTURE3);
////arg1
//glTexEnvi(GL_TEXTURE_ENV, GL_SOURCE1_RGB, GL_TEXTURE2);
////arg2
//glTexEnvi(GL_TEXTURE_ENV, GL_SOURCE2_RGB, GL_TEXTURE1);


//glActiveTexture(GL_TEXTURE4);
//glEnable(GL_TEXTURE_2D);
//glBindTexture(GL_TEXTURE_2D, sandTexture->getTextureID());
//glTexEnvi(GL_TEXTURE_ENV, GL_TEXTURE_ENV_MODE, GL_COMBINE);
//glTexEnvi(GL_TEXTURE_ENV, GL_COMBINE_RGB, GL_MODULATE);

//glTexEnvi(GL_TEXTURE_ENV, GL_SOURCE0_RGB, GL_PREVIOUS);
//glTexEnvi(GL_TEXTURE_ENV, GL_SOURCE0_RGB, GL_PRIMARY_COLOR);

//glBegin(GL_TRIANGLES);
//for (int i = 0;i < index;++i)
//{
//	glNormal3f(m_pNormals[i].x, m_pNormals[i].y, m_pNormals[i].z);
//	glMultiTexCoord2f(GL_TEXTURE1, m_pTexCoords[i].x, m_pTexCoords[i].y);
//	glMultiTexCoord2f(GL_TEXTURE2, m_pTexCoords[i].x, m_pTexCoords[i].y);
//	glMultiTexCoord2f(GL_TEXTURE3, m_pTexCoord_map[i].x, m_pTexCoord_map[i].y);
//	glTexCoord2f(m_pTexCoords[i].x, m_pTexCoords[i].y);
//	glVertex3f(m_pVertices[i].x, m_pVertices[i].y, m_pVertices[i].z);
//}
//glEnd();
//
//glActiveTexture(GL_TEXTURE4);
//glDisable(GL_TEXTURE_2D);
//glActiveTexture(GL_TEXTURE3);
//glDisable(GL_TEXTURE_2D);
//glActiveTexture(GL_TEXTURE2);
//glDisable(GL_TEXTURE_2D);
//glActiveTexture(GL_TEXTURE1);
//glDisable(GL_TEXTURE_2D);
//glActiveTexture(GL_TEXTURE0);
//glPopMatrix();


////定点缓存失败.............
//glPushMatrix();
//glMultMatrixf(world_matrix.mat);
//glColor4fv(world_color.color);
//glEnable(GL_TEXTURE_2D);
//glEnableClientState(GL_VERTEX_ARRAY); // 开启顶点数组
//glEnableClientState(GL_TEXTURE_COORD_ARRAY); // 开启纹理坐标数组
//
//// 如果支持VBO扩展	
//glBindTexture(GL_TEXTURE_2D, resultTexture->getTextureID());
//if (CPlateForm::getInstance()->getfVBOSupported())
//{
//	glBindBufferARB(GL_ARRAY_BUFFER_ARB, m_nVBOVertices);
//	glVertexPointer(3, GL_FLOAT, 0, (char *)NULL);		// 设置顶点数组的指针为顶点缓存		
//	glBindBufferARB(GL_ARRAY_BUFFER_ARB, m_nVBOTexCoords);
//	glTexCoordPointer(2, GL_FLOAT, 0, (char *)NULL);		// 设置顶点数组的指针为纹理坐标缓存
//}
//else//不支持VBO扩展
//{
//	glVertexPointer(3, GL_FLOAT, 0, m_pVertices);
//	glTexCoordPointer(2, GL_FLOAT, 0, m_pTexCoords);
//}
//
//
//glDrawArrays(GL_TRIANGLES, 0, nVertexCount);//应该是画出所有的顶点吧
//glDisableClientState(GL_TEXTURE_COORD_ARRAY);//关闭纹理坐标数组
//glDisableClientState(GL_VERTEX_ARRAY);		//关闭顶点数组
//glDisable(GL_TEXTURE_2D);
//glPopMatrix();

//glEnable(GL_TEXTURE_2D);
//glBindTexture(GL_TEXTURE_2D, terrain_tex);





///////////////////把地面上的三角形渲染成红色的///////////////////////////////////////////////////////
// 									glColor4f(1, 0, 0, 1);
// 									glBegin(GL_TRIANGLES);
// 									glVertex3f(temp[i].v0.x, temp[i].v0.y, temp[i].v0.z);
// 									glVertex3f(temp[i].v1.x, temp[i].v1.y, temp[i].v1.z);
// 									glVertex3f(temp[i].v2.x, temp[i].v2.y, temp[i].v2.z);
// 									glEnd();
// 									glColor4f(1, 1, 1, 1);



//2017.4.14在CMainScene添加的按钮回调函数
// 	CWater *water;
// CTerrain *m_Terrain;
// CSkyBox *skyBox;
// CPlant *tree;
// Button *button;
// Button *tree1;
// Button *tree2;
// Button *tree3;
// Button *h2oButton;
// Button *skyButton;
// Button *TerrainButton;
// Button*refreshButton;
// Button *transformButton;
// Button *zoomButton;
// Button *rotButton;
// void CMainScene::addTree1(CUI*ui)
// {
// 	tree = new CPlant("res/地形资源/tree1.png", 50, 100, 1);
// 	tree->setPosition(rand() % 1000, 100, rand() % 1000);
// 	tree->setFlag(1);
// 	tree->setSphere(100);
// 	tree->setAABBB3D(100, 100, 100);
// 	addObject("树1", tree);
// 
// 	m_totalObjects.clear();
// 	m_totalObjects = objectList;
// 	for (auto iter = m_totalObjects.begin(); iter != m_totalObjects.end(); iter++)
// 	{
// 		static int deleteNum = 0;
// 		if (strcmp((*iter)->getName(), "天空盒") == 0)
// 		{
// 			m_totalObjects.erase(iter++);
// 			++deleteNum;
// 		}
// 		if (strcmp((*iter)->getName(), "地形") == 0)
// 		{
// 			m_totalObjects.erase(iter++);
// 			++deleteNum;
// 		}
// 		if (strcmp((*iter)->getName(), "水") == 0)
// 		{
// 			m_totalObjects.erase(iter++);
// 			++deleteNum;
// 		}
// 		if (deleteNum == 3)
// 			break;
// 	}
// 
// 	for (auto iter = m_totalObjects.begin(); iter != m_totalObjects.end(); iter++)
// 	{
// 		Vector3D xx = (*iter)->getPosition();
// 		(*iter)->aabbHit.m_vcCenter = (*iter)->getPosition();
// 		(*iter)->aabbHit.Set((*iter)->aabbHit.length, (*iter)->aabbHit.width, (*iter)->aabbHit.height, (*iter)->aabbHit.m_vcCenter);
// 	}
// 	CobjectManage::m_TreeRoot->create(m_totalObjects, 3);
// 
// }
// 
// void CMainScene::addTree2(CUI*ui)
// {
// 	tree = new CPlant("res/地形资源/tree2.png", 50, 100, 1);
// 	tree->setPosition(rand() % 1000, 100, rand() % 1000);
// 	tree->setFlag(1);
// 	tree->setSphere(100);
// 	tree->setAABBB3D(100, 100, 100);
// 	addObject("树2", tree);
// 	m_totalObjects.clear();
// 	m_totalObjects = objectList;
// 	for (auto iter = m_totalObjects.begin(); iter != m_totalObjects.end(); iter++)
// 	{
// 		static int deleteNum = 0;
// 		if (strcmp((*iter)->getName(), "天空盒") == 0)
// 		{
// 			m_totalObjects.erase(iter++);
// 			++deleteNum;
// 		}
// 		if (strcmp((*iter)->getName(), "地形") == 0)
// 		{
// 			m_totalObjects.erase(iter++);
// 			++deleteNum;
// 		}
// 		if (strcmp((*iter)->getName(), "水") == 0)
// 		{
// 			m_totalObjects.erase(iter++);
// 			++deleteNum;
// 		}
// 		if (deleteNum == 3)
// 			break;
// 	}
// 
// 	for (auto iter = m_totalObjects.begin(); iter != m_totalObjects.end(); iter++)
// 	{
// 		Vector3D xx = (*iter)->getPosition();
// 		(*iter)->aabbHit.m_vcCenter = (*iter)->getPosition();
// 		(*iter)->aabbHit.Set((*iter)->aabbHit.length, (*iter)->aabbHit.width, (*iter)->aabbHit.height, (*iter)->aabbHit.m_vcCenter);
// 	}
// 	CobjectManage::m_TreeRoot->create(m_totalObjects, 3);
// }
// 
// void CMainScene::addTree3(CUI*ui)
// {
// 	tree = new CPlant("res/地形资源/tree3.png", 50, 100, 1);
// 	tree->setPosition(rand() % 1000, 100, rand() % 1000);
// 	tree->setFlag(1);
// 	tree->setSphere(100);
// 	tree->setAABBB3D(100, 100, 100);
// 	addObject("树3", tree);
// 	m_totalObjects.clear();
// 	m_totalObjects = objectList;
// 	for (auto iter = m_totalObjects.begin(); iter != m_totalObjects.end(); iter++)
// 	{
// 		static int deleteNum = 0;
// 		if (strcmp((*iter)->getName(), "天空盒") == 0)
// 		{
// 			m_totalObjects.erase(iter++);
// 			++deleteNum;
// 		}
// 		if (strcmp((*iter)->getName(), "地形") == 0)
// 		{
// 			m_totalObjects.erase(iter++);
// 			++deleteNum;
// 		}
// 		if (strcmp((*iter)->getName(), "水") == 0)
// 		{
// 			m_totalObjects.erase(iter++);
// 			++deleteNum;
// 		}
// 		if (deleteNum == 3)
// 			break;
// 	}
// 
// 	for (auto iter = m_totalObjects.begin(); iter != m_totalObjects.end(); iter++)
// 	{
// 		Vector3D xx = (*iter)->getPosition();
// 		(*iter)->aabbHit.m_vcCenter = (*iter)->getPosition();
// 		(*iter)->aabbHit.Set((*iter)->aabbHit.length, (*iter)->aabbHit.width, (*iter)->aabbHit.height, (*iter)->aabbHit.m_vcCenter);
// 	}
// 	CobjectManage::m_TreeRoot->create(m_totalObjects, 3);
// }
// 
// 
// 
// void CMainScene::saveEngineResource(CUI*ui)
// {
// 	EngineSave();
// }
// 
// void CMainScene::addSky(CUI*ui)
// {
// 	if (!isAddSky)
// 	{
// 		if (!findObjects("天空盒"))
// 		{
// 			skyBox = new CSkyBox;
// 			skyBox->create(3000);
// 			skyBox->setFlag(1);
// 			addObjectToFront("天空盒", skyBox);
// 			isAddSky = true;
// 		}
// 
// 	}
// }
// 
// void CMainScene::addH2O(CUI*ui)
// {
// 	if (!isAddH2O)
// 	{
// 		if (!findObjects("水"))
// 		{
// 			water = new CWater;
// 			water->setPosition(-100, 5, -100);
// 			water->create(7000, 2048, 128, 128, 0.5, 2.0f);
// 			water->setFlag(1);
// 			addObject("地形", "水", water);
// 			isAddH2O = true;
// 		}
// 	}
// }
// 
// 
// void CMainScene::addTerrain(CUI*ui)
// {
// 	if (!isAddTerrain)
// 	{
// 		if (!findObjects("地形"))
// 		{
// 			CCTexture texTile[4] = { "res/地形资源/lowTile.bmp","res/地形资源/lowestTile.bmp","res/地形资源/HighTile.bmp","res/地形资源/highestTile.bmp" };
// 			m_Terrain = new CTerrain("res/terrain111.bmp", 2048, 2048);
// 			m_Terrain->LoadTerrainTile(texTile, 4);
// 			m_Terrain->texGen();
// 			m_Terrain->setFlag(1);
// 			addObject("天空盒", "地形", m_Terrain);
// 			isAddTerrain = true;
// 		}
// 	}
// }
// 
// void CMainScene::Peng(Cobject*other)
// {
// 	other->setColor(255, 0, 0);
// 
// }
// 
// void CMainScene::Exit(Cobject*other)
// {
// 	other->setColor(255, 255, 255);
// }
// 
// 
// void CMainScene::refresh(CUI *ui)
// {
// 	m_totalObjects.clear();
// 	m_totalObjects = objectList;
// 	for (auto iter = m_totalObjects.begin(); iter != m_totalObjects.end(); iter++)
// 	{
// 		static int deleteNum = 0;
// 		if (strcmp((*iter)->getName(), "天空盒") == 0)
// 		{
// 			m_totalObjects.erase(iter++);
// 			++deleteNum;
// 		}
// 		if (strcmp((*iter)->getName(), "地形") == 0)
// 		{
// 			m_totalObjects.erase(iter++);
// 			++deleteNum;
// 		}
// 		if (strcmp((*iter)->getName(), "水") == 0)
// 		{
// 			m_totalObjects.erase(iter++);
// 			++deleteNum;
// 		}
// 		if (deleteNum == 3)
// 			break;
// 	}
// 
// 	for (auto iter = m_totalObjects.begin(); iter != m_totalObjects.end(); iter++)
// 	{
// 		Vector3D xx = (*iter)->getPosition();
// 		(*iter)->aabbHit.m_vcCenter = (*iter)->getPosition();
// 		(*iter)->aabbHit.Set((*iter)->aabbHit.length, (*iter)->aabbHit.width, (*iter)->aabbHit.height, (*iter)->aabbHit.m_vcCenter);
// 	}
// 	CobjectManage::m_TreeRoot->create(m_totalObjects, 3);
// 
// }
// 
// void CMainScene::setTransformButton(CUI*ui)
// {
// 
// }
// void CMainScene::setZoomButton(CUI*ui)
// {
// 
// }
// void CMainScene::setRotButton(CUI*ui)
// {
// 
// }

















/////读取记事本里的片面坐标和纹理坐标/////////////////////////////////////////
// void SetupWorld();
// void CPlateForm::SetupWorld()							// 设置我们的世界
// {
// 	FILE *file;							// 工作文件
// 	file = fopen(fileName, "rt");				// 打开文件
// 	readstr(file, oneline);						// 读入一行数据
// 	sscanf(oneline, "NUMPOLLIES %d\n", &numtriangles);			// 读入三角形数量
// 
// 	sector1.triangle = new TRIANGLE[numtriangles];				// 为numtriangles个三角形分配内存并设定指针
// 	sector1.numtriangles = numtriangles;					// 定义区段1中的三角形数量
// 															// 遍历区段中的每个三角形
// 	for (int triloop = 0; triloop < numtriangles; triloop++)		// 遍历所有的三角形
// 	{
// 		// 遍历三角形的每个顶点
// 		for (int vertloop = 0; vertloop < 3; vertloop++)		// 遍历所有的顶点
// 		{
// 			readstr(file, oneline);				// 读入一行数据
// 												// 读入各自的顶点数据
// 			sscanf(oneline, "%f %f %f %f %f", &x, &y, &z, &u, &v);
// 			// 将顶点数据存入各自的顶点
// 			sector1.triangle[triloop].vertex[vertloop].x = x;	// 区段 1,  第 triloop 个三角形, 第  vertloop 个顶点, 值 x =x
// 			sector1.triangle[triloop].vertex[vertloop].y = y - 1.4;	// 区段 1,  第 triloop 个三角形, 第  vertloop 个顶点, 值 y =y
// 			sector1.triangle[triloop].vertex[vertloop].z = z - 20;	// 区段 1,  第 triloop 个三角形, 第  vertloop 个顶点, 值  z =z
// 			sector1.triangle[triloop].vertex[vertloop].u = u;	// 区段 1,  第 triloop 个三角形, 第  vertloop 个顶点, 值  u =u
// 			sector1.triangle[triloop].vertex[vertloop].v = v;	// 区段 1,  第 triloop 个三角形, 第  vertloop 个顶点, 值  e=v
// 		}
// 	}
// 	fclose(file);							// 关闭文件
// 	return;								// 返回
// }




//2017.4.14
//摄像机剪裁的draw方法
//for (auto iter = objectList.begin(); iter != objectList.end(); iter++)
//	{
//		if (strcmp((*iter)->getName(), "天空盒") == 0 ||
//			strcmp((*iter)->getName(), "地形") == 0 ||
//			strcmp((*iter)->getName(), "水") == 0)
//		{
//			goto DRAW;
//		}

//		else
//		{
//				(*iter)->visible = false;
//				if (Collider::Intersects((*iter)->sphere, Camera::getInstance()->getFrustrum(), 6))
//				{
//					(*iter)->visible = true;
//					//return;
//				}
//				else
//				{
//					continue;
//				}
//		}



//		DRAW:
//		(*iter)->draw();
//	}






////////2017.4.11_V1.0射线和AABB的碰撞检测额算法
// 	float tmin = 0.0f;
// 	float tmax = FLT_MAX;
// 
// 	//The plane perpendicular to x-axie  
// 	if (abs(ray.m_vcDir.x) < 0.000001f) //If the ray parallel to the plane  
// 	{
// 		//If the ray is not within AABB box, then not intersecting  
// 		if (ray.m_vcOrig.x < aabb.m_vcMin.x || ray.m_vcOrig.x>aabb.m_vcMax.x)
// 			return false;
// 	}
// 	else
// 	{
// 		//Compute the distance of ray to the near plane and far plane  
// 		float ood = 1.0f / ray.m_vcDir.x;
// 		float t1 = (aabb.m_vcMin.x - ray.m_vcOrig.x) * ood;
// 		float t2 = (aabb.m_vcMax.x - ray.m_vcOrig.x) * ood;
// 
// 		//Make t1 be intersecting with the near plane, t2 with the far plane  
// 		if (t1 > t2)
// 		{
// 			float temp = t1;
// 			t1 = t2;
// 			t2 = temp;
// 		}
// 
// 		//Compute the intersection of slab intersection intervals  
// 		if (t1 > tmin) tmin = t1;
// 		if (t2 < tmax) tmax = t2;
// 
// 		//Exit with no collision as soon as slab intersection becomes empty  
// 		if (tmin > tmax) return false;
// 	}// end for perpendicular to x-axie  
// 
// 	 //The plane perpendicular to y-axie  
// 	if (abs(ray.m_vcDir.y) < 0.000001f) //If the ray parallel to the plane  
// 	{
// 		//If the ray is not within AABB box, then not intersecting  
// 		if (ray.m_vcOrig.y < aabb.m_vcMin.y || ray.m_vcOrig.y>aabb.m_vcMax.y)
// 			return false;
// 	}
// 	else
// 	{
// 		//Compute the distance of ray to the near plane and far plane  
// 		float ood = 1.0f / ray.m_vcDir.y;
// 		float t1 = (aabb.m_vcMin.y - ray.m_vcOrig.y) * ood;
// 		float t2 = (aabb.m_vcMax.y - ray.m_vcOrig.y) * ood;
// 
// 
// 		//Make t1 be intersecting with the near plane, t2 with the far plane  
// 		if (t1 > t2)
// 		{
// 			float temp = t1;
// 			t1 = t2;
// 			t2 = temp;
// 		}
// 
// 		//Compute the intersection of slab intersection intervals  
// 		if (t1 > tmin) tmin = t1;
// 		if (t2 < tmax) tmax = t2;
// 
// 		//Exit with no collision as soon as slab intersection becomes empty  
// 		if (tmin > tmax) return false;
// 	}// end for perpendicular to y-axie  
// 
// 	 //The plane perpendicular to z-axie  
// 
// 
// 	 //The plane perpendicular to y-axie  
// 	if (abs(ray.m_vcDir.z) < 0.000001f) //If the ray parallel to the plane  
// 	{
// 		//If the ray is not within AABB box, then not intersecting  
// 		if (ray.m_vcOrig.z < aabb.m_vcMin.z || ray.m_vcOrig.z>aabb.m_vcMax.z)
// 			return false;
// 	}
// 	else
// 	{
// 		//Compute the distance of ray to the near plane and far plane  
// 		float ood = 1.0f / ray.m_vcDir.z;
// 		float t1 = (aabb.m_vcMin.z - ray.m_vcOrig.z) * ood;
// 		float t2 = (aabb.m_vcMax.z - ray.m_vcOrig.z) * ood;
// 
// 
// 		//Make t1 be intersecting with the near plane, t2 with the far plane  
// 		if (t1 > t2)
// 		{
// 			float temp = t1;
// 			t1 = t2;
// 			t2 = temp;
// 		}
// 
// 		//Compute the intersection of slab intersection intervals  
// 		if (t1 > tmin) tmin = t1;
// 		if (t2 < tmax) tmax = t2;
// 
// 		//Exit with no collision as soon as slab intersection becomes empty  
// 		if (tmin > tmax) return false;
// 	}// end for perpendicular to y-axie  
// 
// 
// 	vcHit.x = ray.m_vcOrig.x + tmin * ray.m_vcDir.x;
// 	vcHit.y = ray.m_vcOrig.y + tmin * ray.m_vcDir.y;
// 	vcHit.z = ray.m_vcOrig.z + tmin * ray.m_vcDir.z;
// 	return true;



////////////////////2017.4.9___6个点存一个正方形///////////////////////////////////////////////////////
//for (int z = 0; z < verty_nums - 1; ++z)
//{
//	for (int x = 0; x < vertx_nums - 1; ++x)
//	{
//		float u = (float)x / (vertx_nums - 1);
//		float v = (float)z / (verty_nums - 1);
//		//左上;
//		m_pVertices[index].x = x*step_wid;
//		m_pVertices[index].y = getHeight((vertx_nums - 1) - x, z)*height_ratio;
//		m_pVertices[index].z = z*step_len;
//		m_pNormals[index].x = 0;
//		m_pNormals[index].y = 1;
//		m_pNormals[index].z = 0;
//		m_pTexCoords[index].x = 1 - u;
//		m_pTexCoords[index].y = v;
//		m_pTexCoord_map[index].x = (1 - u)*sw;
//		m_pTexCoord_map[index].y = v*sh;
//		index++;

//		//右下;
//		m_pVertices[index].x = (x + 1)*step_wid;
//		m_pVertices[index].y = getHeight((vertx_nums - 1) - x - 1, z + 1)*height_ratio;
//		m_pVertices[index].z = (z + 1)*step_len;
//		m_pNormals[index].x = 0;
//		m_pNormals[index].y = 1;
//		m_pNormals[index].z = 0;
//		m_pTexCoords[index].x = 1 - (u + unit_u);
//		m_pTexCoords[index].y = v + unit_v;


//		m_pTexCoord_map[index].x = (1 - (u + unit_u))*sw;
//		m_pTexCoord_map[index].y = (v + unit_v)*sh;
//		index++;

//		//右上;
//		m_pVertices[index].x = (x + 1)*step_wid;
//		m_pVertices[index].y = getHeight((vertx_nums - 1) - x - 1, z)*height_ratio;
//		m_pVertices[index].z = z*step_len;
//		m_pNormals[index].x = 0;
//		m_pNormals[index].y = 1;
//		m_pNormals[index].z = 0;
//		m_pTexCoords[index].x= 1 - (u + unit_u);
//		m_pTexCoords[index].y = v;

//		m_pTexCoord_map[index].x = (1 - (u + unit_u))*sw;
//		m_pTexCoord_map[index].y = v*sh;
//		index++;
//		////////////////////////////////////////////////////////////////////////////////////////////////////
//		//左上
//		m_pVertices[index].x = x*step_wid;
//		m_pVertices[index].y = getHeight((vertx_nums - 1) - x, z)*height_ratio;
//		m_pVertices[index].z = z*step_len;
//		m_pNormals[index].x = 0;
//		m_pNormals[index].y = 1;
//		m_pNormals[index].z = 0;
//		m_pTexCoords[index].x = 1 - u;
//		m_pTexCoords[index].y = v;

//		m_pTexCoord_map[index].x = (1 - u)*sw;
//		m_pTexCoord_map[index].y = v*sh;
//		index++;

//		//左下;
//		m_pVertices[index].x = x*step_wid;
//		m_pVertices[index].y = getHeight((vertx_nums - 1) - x, z + 1)*height_ratio;
//		m_pVertices[index].z = (z + 1)*step_len;
//		m_pNormals[index].x = 0;
//		m_pNormals[index].y = 1;
//		m_pNormals[index].z = 0;
//		m_pTexCoords[index].x = 1 - u;
//		m_pTexCoords[index].y = v + unit_v;

//		m_pTexCoord_map[index]. x = (1 - u)*sw;
//		m_pTexCoord_map[index].y = (v + unit_v)*sh;
//		index++;

//		//右下;
//		m_pVertices[index].x = (x + 1)*step_wid;
//		m_pVertices[index].y = getHeight((vertx_nums - 1) - x - 1, z + 1)*height_ratio;
//		m_pVertices[index].z = (z + 1)*step_len;
//		m_pNormals[index].x = 0;
//		m_pNormals[index].y = 1;
//		m_pNormals[index].z = 0;
//		m_pTexCoords[index].x = 1 - u - unit_u;
//		m_pTexCoords[index].y = v + unit_v;

//		m_pTexCoord_map[index].x = (1 - u - unit_u)*sw;
//		m_pTexCoord_map[index].y = (v + unit_v)*sh;
//		index++;
//	}
//}








///////刘天宇的简易版求平面方程算法////////////////////////////////////////
//p[0].Set(Vector3D(clip.mat[3] - clip.mat[0],
//	clip.mat[7] - clip.mat[4],
//	clip.mat[11] - clip.mat[8]),
//	clip.mat[15] - clip.mat[12]);

//p[1].Set(Vector3D(clip.mat[3] + clip.mat[0],
//	clip.mat[7] + clip.mat[4],
//	clip.mat[11] + clip.mat[8]),
//	clip.mat[15] + clip.mat[12]);


//p[2].Set(Vector3D(clip.mat[3] + clip.mat[1],
//	clip.mat[7] + clip.mat[5],
//	clip.mat[11] + clip.mat[9]),
//	clip.mat[15] + clip.mat[13]);

//p[3].Set(Vector3D(clip.mat[3] - clip.mat[1],
//	clip.mat[7] - clip.mat[5],
//	clip.mat[11] - clip.mat[9]),
//	clip.mat[15] - clip.mat[13]);

//p[4].Set(Vector3D(clip.mat[3] - clip.mat[2],
//	clip.mat[7] - clip.mat[6],
//	clip.mat[11] - clip.mat[10]),
//	clip.mat[15] - clip.mat[14]);

//p[5].Set(Vector3D(clip.mat[3] + clip.mat[2],
//	clip.mat[7] + clip.mat[6],
//	clip.mat[11] + clip.mat[10]),
//	clip.mat[15] + clip.mat[14]);
////////////////////////////////////////////////////////////////////////////////////




///////////2017.4.5孙康的平铺混合图算法////////////////////////////////////////
//void CTerrain::creatBresen()
//{
//	heightMap = CTextureManager::getInstance()->addTexture("23333.bmp");
//	vertx_nums = heightMap->getWidth();
//	verty_nums = heightMap->getHeight();
//	//高度图反了
//	char path[200];
//	sprintf(path, "%s.bmp", "out");
//	FILE *file = fopen(path, "r");
//	if (file == NULL)
//	{
//		grassTextrue = CTextureManager::getInstance()->addTexture("daMix", pixel_width, pixel_length, 24);
//		char *xxxx[4] = { "highestTile.bmp","HighTile.bmp" ,"lowTile.bmp","GrassHillAlbedo.bmp" };
//		loadTerrainBmp(xxxx);
//		tex_gen();
//		grassTextrue->saveBmp("out.bmp");
//	}
//	blendBresen = CTextureManager::getInstance()->addTexture("out.bmp");
//	fclose(file);
//
//	char path1[200];
//	sprintf(path1, "bresenham/%s.bmp", "brash0");
//	FILE *file1 = fopen(path1, "r");
//	if (file1 == NULL)
//	{
//		terrain_bresenham[0] = CTextureManager::getInstance()->addTexture("bresenham/brash0.bmp", pixel_width, pixel_length, 24);
//		terrain_bresenham[1] = CTextureManager::getInstance()->addTexture("bresenham/brash1.bmp", pixel_width, pixel_length, 24);
//		terrain_bresenham[2] = CTextureManager::getInstance()->addTexture("bresenham/brash2.bmp", pixel_width, pixel_length, 24);
//		terrain_bresenham[3] = CTextureManager::getInstance()->addTexture("bresenham/brash3.bmp", pixel_width, pixel_length, 24);
//		char *xxxx[4] = { "highestTile.bmp","HighTile.bmp" ,"lowTile.bmp","12333.jpg" };
//
//
//
//
//		//char *xxxx[4] = { "红.bmp","黄.bmp" ,"蓝.bmp","绿.bmp" };
//		for (int m = 0; m < 4; m++)
//		{
//			CCTexture *terrain_temp = CTextureManager::getInstance()->addTexture(xxxx[m]);
//			glBindTexture(GL_TEXTURE_2D, terrain_bresenham[m]->getTexture());
//
//
//
//			int daWid = terrain_bresenham[m]->getWidth() - 1;
//			int daHei = terrain_bresenham[m]->getHeight() - 1;
//
//			int tempWid = terrain_temp->getWidth() - 1;
//			int tempHei = terrain_temp->getWidth() - 1;
//
//			GLubyte *temp = new GLubyte[(daWid + 1) * (daHei + 1) * 3];
//
//			for (int y = 0; y <= daHei; y++)
//			{
//				for (int x = 0; x <= daWid; x++)
//				{
//					float fw = tempWid / (float)daWid;
//					float fh = tempHei / (float)daHei;
//
//					float x0 = x*fw * 10;
//					float y0 = y*fh * 10;
//
//					int x1 = int(x0) % tempWid;
//					int x2 = x1 + 1;
//
//					int y1 = int(y0) % tempHei;
//					int y2 = y1 + 1;
//
//					if (x2 > tempWid)
//						x2 = x1;
//					if (y2 > tempHei)
//						y2 = y1;
//					//图中4个点的坐标
//
//					float fx1 = int(x0) + 1 - x0;
//					float fx2 = 1 - fx1;
//
//					float fy1 = int(y0) + 1 - y0;
//					float fy2 = 1 - fy1;
//
//					float s1 = fx1*fy1;
//					float s2 = fx2*fy1;
//					float s3 = fx1*fy2;
//					float s4 = fx2*fy2;
//
//					temp[(y * daHei + x) * 3 + 0]
//						= terrain_temp->getImageData()[(y1*tempWid + x1) * 3 + 0] * s1
//						+ terrain_temp->getImageData()[(y1*tempWid + x2) * 3 + 0] * s2
//						+ terrain_temp->getImageData()[(y2*tempWid + x1) * 3 + 0] * s3
//						+ terrain_temp->getImageData()[(y2*tempWid + x2) * 3 + 0] * s4;
//					temp[(y * daHei + x) * 3 + 1]
//						= terrain_temp->getImageData()[(y1*tempWid + x1) * 3 + 1] * s1
//						+ terrain_temp->getImageData()[(y1*tempWid + x2) * 3 + 1] * s2
//						+ terrain_temp->getImageData()[(y2*tempWid + x1) * 3 + 1] * s3
//						+ terrain_temp->getImageData()[(y2*tempWid + x2) * 3 + 1] * s4;
//					temp[(y * daHei + x) * 3 + 2]
//						= terrain_temp->getImageData()[(y1*tempWid + x1) * 3 + 2] * s1
//						+ terrain_temp->getImageData()[(y1*tempWid + x2) * 3 + 2] * s2
//						+ terrain_temp->getImageData()[(y2*tempWid + x1) * 3 + 2] * s3
//						+ terrain_temp->getImageData()[(y2*tempWid + x2) * 3 + 2] * s4;
//
//				}
//			}
//
//			int i = 0;
//			int j = 0;
//			for (int a = 0; a < pixel_width * pixel_length; a++)
//			{
//				i++;
//				terrain_bresenham[m]->getImageData()[a * 3 + 0] = temp[(daWid * j + a%daWid) * 3 + 0];
//				terrain_bresenham[m]->getImageData()[a * 3 + 1] = temp[(daWid* j + a%daWid) * 3 + 1];
//				terrain_bresenham[m]->getImageData()[a * 3 + 2] = temp[(daWid * j + a%daWid) * 3 + 2];
//				if (i % pixel_width == 0)
//				{
//					j++;
//					j = j % daWid;
//				}
//			}
//			glTexSubImage2D(GL_TEXTURE_2D, 0, 0, 0, pixel_width, pixel_length, GL_RGB, GL_UNSIGNED_BYTE, terrain_bresenham[m]->getImageData());
//
//			terrain_bresenham[m]->saveBmp(terrain_bresenham[m]->getName());
//		}
//	}
//	if (file1 != NULL)
//	{
//		fclose(file1);
//	}
//	terrain_bresenham[0] = CTextureManager::getInstance()->addTexture("bresenham/brash0.bmp");
//	terrain_bresenham[1] = CTextureManager::getInstance()->addTexture("bresenham/brash1.bmp");
//	terrain_bresenham[2] = CTextureManager::getInstance()->addTexture("bresenham/brash2.bmp");
//	terrain_bresenham[3] = CTextureManager::getInstance()->addTexture("bresenham/brash3.bmp");
//
//
//}
////////////////////////////////////////////////////////////////////////////






////////////////伟哥仿函数插入法///////////////////////////////////////////////////
//auto iter = find_if(objectList.begin(), objectList.end(),
//	[&](Cobject *obj) {return strcmp(obj->getName(), front) == 0; });


//if (strcmp(front, "水") == 0 ||
//	strcmp(front, "地形") == 0 ||
//	strcmp(front, "天空盒") == 0&&
//	iter==objectList.end())
//{
//	 auto SkyIter = find_if(objectList.begin(), objectList.end(),
//		[this](Cobject *obj) {return strcmp(obj->getName(), "天空盒") == 0; });

//	 auto TerrIter = find_if(objectList.begin(), objectList.end(),
//		 [this](Cobject *obj) {return strcmp(obj->getName(), "地形") == 0; });

//	 auto WaterIter = find_if(objectList.begin(), objectList.end(),
//		 [this](Cobject *obj) {return strcmp(obj->getName(), "水") == 0; });

//

//	 if (SkyIter == objectList.end())
//	 {
//		 objectList.push_front(obj);
//	 }



//	 //没有地形
//	  if (TerrIter == objectList.end())
//	 {
//		 auto SkyIter = find_if(objectList.begin(), objectList.end(),
//			 [this](Cobject *obj) {return strcmp(obj->getName(), "天空盒") == 0; });

//		 if (SkyIter == objectList.end())
//		 {
//			 objectList.push_front(obj);
//			 return;
//		 }
//		 else
//		 {
//			 SkyIter++;
//			 objectList.insert(SkyIter, obj);
//			 return;
//		 }
//	 }


//	 //没有水
//	  if (WaterIter == objectList.end())
//	 {
//		 auto SkyIter = find_if(objectList.begin(), objectList.end(),
//			 [this](Cobject *obj) {return strcmp(obj->getName(), "天空盒") == 0; });

//		 auto TerrIter = find_if(objectList.begin(), objectList.end(),
//			 [this](Cobject *obj) {return strcmp(obj->getName(), "地形") == 0; });
//		 
//		 if (TerrIter != objectList.end())
//		 {
//			 TerrIter++;
//			 objectList.insert(TerrIter, obj);
//			 return;
//		 }
//		 else if(SkyIter!=objectList.end()&& TerrIter==objectList.end())
//		 {
//			 SkyIter++;
//			 objectList.insert(SkyIter, obj);
//			 return;
//		 }
//		 else if (SkyIter == objectList.end() && TerrIter == objectList.end())
//		 {
//			 objectList.push_front(obj);
//			 return;
//		 }

//	 }

//}
//else 
////////////////////////////////////////////////////////////////////////////////
//int flag;
//char name[50];
//int   visible;
//Vector3D pos;
//Vector3D scale;
//Vector3D angle;
//sColor local_color;

////可见,位置，缩放，角度，颜色
////0,{100,100,100} {1,1,1},{0,40,0},{255,255,0,255}
//int f = fscanf_s(Userfile, "%d %s %d {%f,%f,%f} {%f,%f,%f} {%f,%f,%f} {%f,%f,%f %f}\n",  //把记事本里的都写到对象里面去

//	&flag,
//	&name, 50,
//	&visible,
//	&pos.x, &pos.y, &pos.z,
//	&scale.x, &scale.y, &scale.z,
//	&angle.x, &angle.y, &angle.z,
//	&local_color.r, &local_color.g, &local_color.b, &local_color.a);

//if (f == -1)
//	break;

//if (strcmp(name, "树0") == 0)
//{
//	/*CPlayer*player = new CPlayer();
//	player->setPosition(500, 110, 800);

//	addObject("树0", player);*/
//}




//////////////////错误的滤波算法////////////////////////////////////
/*for (int i = 0; i <TileNum; i++)
{
int smallWid = m_TexTile[i].getWidth() - 1;
int smallHei = m_TexTile[i].getHeight() - 1;
int index = (smallHei*y / daHei + 0.5)*smallWid * 3 + (smallWid*x / daWid + 0.5) * 3;
ucRed[i] = m_TexTile[i].getImageData()[index + 0];
ucGreen[i] = m_TexTile[i].getImageData()[index + 1];
ucBlue[i] = m_TexTile[i].getImageData()[index + 2];
fTotalRed += ucRed[i] * fBlend[i];
fTotalGreen += ucGreen[i] * fBlend[i];
fTotalBlue += ucBlue[i] * fBlend[i];
}
//fTotalRed = 0;//全图的R
//fTotalGreen = 0;//全图的G
//fTotalBlue = 0;//全图的B
/**/
//////////////////////////////////////////////////////////////////////////




/************************************************************************/
/*						2017.3.21 自己的画地形算法				        */
/************************************************************************/
////左上顶点
//m_pVertices[index].x = x*step_wid;
//m_pVertices[index].y = getHeight(x, z);
//m_pVertices[index].z = z*step_len;
//m_pNormals[index].x = 0;
//m_pNormals[index].y = 1;
//m_pNormals[index].z = 0;
//m_pTexCoords[index].u = u;
//m_pTexCoords[index].v = 1 - v;
//m_pTexCoord_map[index].u = u *sw;;
//m_pTexCoord_map[index].v = (1 - v)*sh; ;
//index++;
//
//
////右下顶点
//m_pVertices[index].x = (x + 1)*step_wid;
//m_pVertices[index].y = getHeight(x + 1, z + 1);
//m_pVertices[index].z = (z + 1)*step_len;
//m_pNormals[index].x = 0;

//m_pNormals[index].y = 1;
//m_pNormals[index].z = 0;
//m_pTexCoords[index].u = u + unit_u;
//m_pTexCoords[index].v = 1 - v - unit_v;
//m_pTexCoord_map[index].u = (u + unit_u) * sw;
//m_pTexCoord_map[index].v = (1 - v - unit_v) * sh;
//index++;
//
////右上顶点
//m_pVertices[index].x = (x + 1)*step_wid;
//m_pVertices[index].y = getHeight(x + 1, z);
//m_pVertices[index].z = z*step_len;
//m_pNormals[index].x = 0;
//m_pNormals[index].y = 1;
//m_pNormals[index].z = 0;
//m_pTexCoords[index].u = u + unit_u;
//m_pTexCoords[index].v = 1 - v;
//m_pTexCoord_map[index].u = (u + unit_u) * sw;
//m_pTexCoord_map[index].v = (1 - v) * sh;
//index++;
//
////左下顶点
//m_pVertices[index].x = x*step_wid;
//m_pVertices[index].y = getHeight(x, z + 1);
//m_pVertices[index].z = (z + 1)*step_len;
//m_pNormals[index].x = 0;
//m_pNormals[index].y = 1;
//m_pNormals[index].z = 0;
//m_pTexCoords[index].u = u;
//m_pTexCoords[index].v = 1 - v - unit_v;
//m_pTexCoord_map[index].u = (u)* sw;
//m_pTexCoord_map[index].v = (1 - v - unit_v) * sh;
//index++;


//(沙地 * 半透明图) + (草地 * (1-半透明图))
////(Arg0 * Arg2) + (Arg1 * (1-Arg2))
//glActiveTexture(GL_TEXTURE0);
//glEnable(GL_TEXTURE_2D);
//glBindTexture(GL_TEXTURE_2D, terrain_bw->getTextureID());
//glTexEnvi(GL_TEXTURE_ENV, GL_TEXTURE_ENV_MODE, GL_REPLACE);

//glActiveTexture(GL_TEXTURE1);
//glEnable(GL_TEXTURE_2D);
//glBindTexture(GL_TEXTURE_2D, grassTextrue->getTextureID());
//glTexEnvi(GL_TEXTURE_ENV, GL_TEXTURE_ENV_MODE, GL_REPLACE);


//glActiveTexture(GL_TEXTURE2);
//glEnable(GL_TEXTURE_2D);
//glBindTexture(GL_TEXTURE_2D, sandTexture->getTextureID());
//glTexEnvi(GL_TEXTURE_ENV, GL_TEXTURE_ENV_MODE, GL_COMBINE);
//glTexEnvi(GL_TEXTURE_ENV, GL_COMBINE_RGB, GL_INTERPOLATE);
////arg0
//glTexEnvi(GL_TEXTURE_ENV, GL_SOURCE0_RGB, GL_TEXTURE1);
////arg1
//glTexEnvi(GL_TEXTURE_ENV, GL_SOURCE1_RGB, GL_TEXTURE2);
////arg2
//glTexEnvi(GL_TEXTURE_ENV, GL_SOURCE2_RGB, GL_TEXTURE0);

//int index = 0;
//for (int z = 0;z < verty_nums - 1;++z)
//{
//	for (int x = 0;x < vertx_nums - 1;++x)
//	{
//		//用数组里的点绘制地形
//		glBegin(GL_TRIANGLES);
//		glNormal3f(m_pNormals[index].x, m_pNormals[index].y, m_pNormals[index].z);
//		glMultiTexCoord2f(GL_TEXTURE0, m_pTexCoords[index].u, m_pTexCoords[index].v);
//		glMultiTexCoord2f(GL_TEXTURE1, m_pTexCoord_map[index].u, m_pTexCoord_map[index].v);
//		glMultiTexCoord2f(GL_TEXTURE2, m_pTexCoord_map[index].u, m_pTexCoord_map[index].v);
//		glVertex3f(m_pVertices[index].x, m_pVertices[index].y, m_pVertices[index].z);

//		glNormal3f(m_pNormals[index + 1].x, m_pNormals[index + 1].y, m_pNormals[index + 1].z);
//		glMultiTexCoord2f(GL_TEXTURE0, m_pTexCoords[index+1].u, m_pTexCoords[index+1].v);
//		glMultiTexCoord2f(GL_TEXTURE1, m_pTexCoord_map[index+1].u, m_pTexCoord_map[index+1].v);
//		glMultiTexCoord2f(GL_TEXTURE2, m_pTexCoord_map[index+1].u, m_pTexCoord_map[index+1].v);
//		glVertex3f(m_pVertices[index + 1].x, m_pVertices[index + 1].y, m_pVertices[index + 1].z);

//		glNormal3f(m_pNormals[index + 2].x, m_pNormals[index + 2].y, m_pNormals[index + 2].z);
//		glMultiTexCoord2f(GL_TEXTURE0, m_pTexCoords[index+2].u, m_pTexCoords[index+2].v);
//		glMultiTexCoord2f(GL_TEXTURE1, m_pTexCoord_map[index+2].u, m_pTexCoord_map[index + 2].v);
//		glMultiTexCoord2f(GL_TEXTURE2, m_pTexCoord_map[index + 2].u, m_pTexCoord_map[index + 2].v);
//		glVertex3f(m_pVertices[index + 2].x, m_pVertices[index + 2].y, m_pVertices[index + 2].z);

//		glNormal3f(m_pNormals[index].x, m_pNormals[index].y, m_pNormals[index].z);
//		glMultiTexCoord2f(GL_TEXTURE0, m_pTexCoords[index ].u, m_pTexCoords[index].v);
//		glMultiTexCoord2f(GL_TEXTURE1, m_pTexCoord_map[index].u, m_pTexCoord_map[index].v);
//		glMultiTexCoord2f(GL_TEXTURE2, m_pTexCoord_map[index].u, m_pTexCoord_map[index].v);
//		glVertex3f(m_pVertices[index].x, m_pVertices[index].y, m_pVertices[index].z);

//		glNormal3f(m_pNormals[index + 3].x, m_pNormals[index + 3].y, m_pNormals[index + 3].z);
//		glMultiTexCoord2f(GL_TEXTURE0, m_pTexCoords[index + 3].u, m_pTexCoords[index + 3].v);
//		glMultiTexCoord2f(GL_TEXTURE1, m_pTexCoord_map[index + 3].u, m_pTexCoord_map[index + 3].v);
//		glMultiTexCoord2f(GL_TEXTURE2, m_pTexCoord_map[index + 3].u, m_pTexCoord_map[index + 3].v);
//		glVertex3f(m_pVertices[index + 3].x, m_pVertices[index + 3].y, m_pVertices[index + 3].z);

//		glNormal3f(m_pNormals[index + 1].x, m_pNormals[index + 1].y, m_pNormals[index + 1].z);
//		glMultiTexCoord2f(GL_TEXTURE0, m_pTexCoords[index + 1].u, m_pTexCoords[index + 1].v);
//		glMultiTexCoord2f(GL_TEXTURE1, m_pTexCoord_map[index + 1].u, m_pTexCoord_map[index + 1].v);
//		glMultiTexCoord2f(GL_TEXTURE2, m_pTexCoord_map[index + 1].u, m_pTexCoord_map[index + 1].v);
//		glVertex3f(m_pVertices[index + 1].x, m_pVertices[index + 1].y, m_pVertices[index + 1].z);

//		glEnd();
//		index += 4;
//	}
//}
/************************************************************************/





//glDisable(GL_TEXTURE_2D);
//glActiveTexture(GL_TEXTURE2);
//glDisable(GL_TEXTURE_2D);
//glActiveTexture(GL_TEXTURE1);
//glDisable(GL_TEXTURE_2D);
//glActiveTexture(GL_TEXTURE0);
//glGenTextures(1, &texId);
//glBindTexture(GL_TEXTURE_2D, texId);
//glTexParameterf(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
//glTexParameterf(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
//m_MyTex = new unsigned char[3 * 512 * 512];
//glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB, 512, 512, 0, GL_RGB, GL_UNSIGNED_BYTE, m_MyTex);
//for (int a = 0; a < 512 * 512; ++a)
//{
//	m_MyTex[a * 3 + 0] = 0;
//	m_MyTex[a * 3 + 1] = 0;
//	m_MyTex[a * 3 + 2] = 0;
//}
// laji
//MouseData mousePos;
//if (Input::getMouse(MouseCode::LButton, &mousePos))
//{
//	Vector2 picPos;
//	picPos.x = (mousePos.mousePos.x - 512) * 512 / 512;//鼠标的位置先减去窗口的一半,zai*512(宽度像素)/600(窗口的高)
//	picPos.y = (760-mousePos.mousePos.y) *512/ 760;//鼠标的位置*总的像素/窗口的高  //算在图片里的位置
//	
//	Vector2 picPosH;
//	picPosH.x = (mousePos.mousePos.x-512) * 512 / 512;//鼠标的位置先减去窗口的一半,zai*512(宽度像素)/600(窗口的高)
//	picPosH.y = (mousePos.mousePos.y)*512/760;//鼠标的位置*总的像素/窗口的高  //算在图片里的位置

//	m_Terrain->Bresenham_CircleFill(m_MyTex, picPos.x, picPosH.y, 40);

/*for (int z = 0;z < (m_Terrain->verty_nums-1)*m_Terrain->grid_hei;z += m_Terrain->grid_hei)
{
for (int x = 0;x < (m_Terrain->vertx_nums-1)*m_Terrain->grid_wid;x += m_Terrain->grid_wid)
{				Ynum++;

if (Ynum > m_Terrain->verty_nums*m_Terrain->vertx_nums * 4)
{
MessageBox(CPlateForm::getInstance()->getHwnd(), L"下标越界", L"ERROR", NULL);
return;
}

if (picPosH.x > x&&picPosH.x<x + m_Terrain->grid_wid
&&picPosH.y >z&&picPosH.y < z + m_Terrain->grid_hei)
{
m_Terrain->TexData[Ynum] = *(m_Sand);
}
}
}*/




//改变图片RGB信息
//for (int i = picPos.x - 15; i < 32 + picPos.x - 15; i++)//为什么每次都要循环32*32次？
//{     //i=x-15;i<17+x;
//	for (int j = picPos.y - 15; j < 32 + picPos.y - 15; j++)
//	{	 //j=y-15;j<17+y;
//		int ii = i - (picPos.x - 15);//原来的i-x -15 Pix
//		int jj = j - (picPos.y - 15);//原来的j-y-15 Pix
//		m_MyTex[j * 512 * 3 + i * 3 + 0] = m_Sand->getImageData()[jj * 32 * 3 + ii * 3 + 0];
//		m_MyTex[j * 512 * 3 + i * 3 + 1] = m_Sand->getImageData()[jj * 32 * 3 + ii * 3 + 1];
//		m_MyTex[j * 512 * 3 + i * 3 + 2] = m_Sand->getImageData()[jj * 32 * 3 + ii * 3 + 2];
//	}
//}


//(沙地 * 半透明图) + (草地 * (1-半透明图))
//先创建一个我的空白图片，用来保存沙子和半透明的混合。
//先用沙子和半透明的效果图混合....混合出来应该是个圆形带一圈alpha通道的半透明沙子。
//在用沙子和相对应位置的草地图混合。
//




//鼠标绘制一个纹理()
//texture1 = CTextureManager::getInstance()->addTexture("res/blue.bmp");
//glGenTextures(1, &texId);
//glBindTexture(GL_TEXTURE_2D, texId);
//glTexParameterf(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
//glTexParameterf(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
//myTex = new char[3 * 512 * 512];
//glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB, 512, 512, 0, GL_RGB, GL_UNSIGNED_BYTE, myTex);
//
//for (int a = 0; a < 512 * 512; a++)
//{
//	myTex[a * 3 + 0] = 255;
//	myTex[a * 3 + 1] = 255;
//	myTex[a * 3 + 2] = 255;
//}

//MouseData mousePos;
//if (Input::getMouse(MouseCode::LButton, &mousePos))
//{
//	Vector2 picPos;
//	picPos.x = (mousePos.mousePos.x - 512) * 512 / 512;
//	picPos.y = (mousePos.mousePos.y) * 512 / 512;
//
//	for (int i = picPos.x - 15; i < 32 + picPos.x - 15; i++)
//	{
//		for (int j = picPos.y - 15; j < 32 + picPos.y - 15; j++)
//		{
//			int ii = i - (picPos.x - 15);
//			int jj = j - (picPos.y - 15);
//			myTex[j * 512 * 3 + i * 3 + 0] = texture1->getImageData()[jj * 32 * 3 + ii * 3 + 0];
//			myTex[j * 512 * 3 + i * 3 + 1] = texture1->getImageData()[jj * 32 * 3 + ii * 3 + 1];
//			myTex[j * 512 * 3 + i * 3 + 2] = texture1->getImageData()[jj * 32 * 3 + ii * 3 + 2];
//		}
//	}
//}


//yrot -= 3.0f; break;
// 			X -= sin(yrot*GL_PI / 180)*0.05;
// 			Z -= cos(yrot*GL_PI / 180)*0.05;
//yrot += 3.0f; break;
// 			X += sin(yrot*GL_PI / 180)*0.05;
// 			Z += cos(yrot*GL_PI / 180)*0.05;
//X += (float)sin(yrot*3.1415926 / 180) * 0.1f;			// 沿游戏者所在的X平面移动
//Z += (float)cos(yrot*3.1415926 / 180) * 0.1f;			// 沿游戏者所在的Z平面移动
//angle += 0.5;
//Y = (float)(sin(angle) - 1)*0.05; break;
//X -= (float)sin(yrot*3.1415926/180) * 0.1f;			// 沿游戏者所在的X平面移动
//Z -= (float)cos(yrot*3.1415926/180) * 0.1f;			// 沿游戏者所在的Z平面移动
//angle += 0.5;
//Y = (float)(sin(angle)-1)*0.05; 

/*2017.3.17绘制的世界盒子，剪裁平面：倒影效果*/
//glRotatef(-xrot, 1.0f, 0, 0);				// 上下旋转
//glRotatef(-yrot, 0, 1.0f, 0);					//左右旋转
//glTranslatef(-X, -Y, -Z);
//double eqr[] = { 0.0f,-2.0f, 0.0f, 0.0f };//设置剪切平面
//glEnable(GL_TEXTURE_2D);//世界后
//glBindTexture(GL_TEXTURE_2D, huanjing->getTexture());
//glBegin(GL_TRIANGLE_STRIP);
//glTexCoord2f(0, 0); glVertex3f(-50, -50, 50);
//glTexCoord2f(1, 0); glVertex3f(50, -50, 50);
//glTexCoord2f(0, 1); glVertex3f(-50, 50, 50);
//glTexCoord2f(1, 1); glVertex3f(50, 50, 50);
//glEnd();
//glDisable(GL_TEXTURE_2D);
//
//glEnable(GL_TEXTURE_2D);//世界前
//glBindTexture(GL_TEXTURE_2D, huanjing->getTexture());
//glBegin(GL_TRIANGLE_STRIP);
//glTexCoord2f(0, 0); glVertex3f(-50, -50, -50);
//glTexCoord2f(1, 0); glVertex3f(50, -50, -50);
//glTexCoord2f(0, 1); glVertex3f(-50, 50, -50);
//glTexCoord2f(1, 1); glVertex3f(50, 50, -50);
//glEnd();
//glDisable(GL_TEXTURE_2D);
//
//glEnable(GL_TEXTURE_2D);//左
//glBindTexture(GL_TEXTURE_2D, huanjing->getTexture());
//glBegin(GL_TRIANGLE_STRIP);
//glTexCoord2f(0, 0); glVertex3f(-50, -50, -50);
//glTexCoord2f(1, 0); glVertex3f(-50, -50, 50);
//glTexCoord2f(0, 1); glVertex3f(-50, 50, -50);
//glTexCoord2f(1, 1); glVertex3f(-50, 50, 50);
//glEnd();
//glDisable(GL_TEXTURE_2D);
//
//glEnable(GL_TEXTURE_2D);//世界右
//glBindTexture(GL_TEXTURE_2D, huanjing->getTexture());
//glBegin(GL_TRIANGLE_STRIP);
//glTexCoord2f(0, 0); glVertex3f(50, -50, -50);
//glTexCoord2f(1, 0); glVertex3f(50, -50, 50);
//glTexCoord2f(0, 1); glVertex3f(50, 50, -50);
//glTexCoord2f(1, 1); glVertex3f(50, 50, 50);
//glEnd();
//glDisable(GL_TEXTURE_2D);
//
//glEnable(GL_TEXTURE_2D);//世界上
//glBindTexture(GL_TEXTURE_2D, Sky->getTexture());
//glBegin(GL_TRIANGLE_STRIP);
//glTexCoord2f(0, 0); glVertex3f(-50, 50, -50);
//glTexCoord2f(1, 0); glVertex3f(50, 50, -50);
//glTexCoord2f(0, 1); glVertex3f(-50, 50, 50);
//glTexCoord2f(1, 1); glVertex3f(50, 50, 50);
//glEnd();
//glDisable(GL_TEXTURE_2D);
//
//
//
//glEnable(GL_TEXTURE_2D);//土地左
//glBindTexture(GL_TEXTURE_2D, Land->getTexture());
//glBegin(GL_TRIANGLE_STRIP);
//glTexCoord2f(0, 0); glVertex3f(-50, -1, 50);
//glTexCoord2f(20, 0); glVertex3f(-5, -1, 50);
//glTexCoord2f(0, 20); glVertex3f(-50, -1, -50);
//glTexCoord2f(20, 20); glVertex3f(-5, -1, -50);
//glEnd();
//glDisable(GL_TEXTURE_2D);
//
//
//glEnable(GL_TEXTURE_2D);//土地右边
//glBindTexture(GL_TEXTURE_2D, Land->getTexture());
//
//glBegin(GL_TRIANGLE_STRIP);
//glTexCoord2f(0, 0); glVertex3f(5, -1, 50);
//glTexCoord2f(10, 0); glVertex3f(50, -1, 50);
//glTexCoord2f(0, 10); glVertex3f(5, -1, -50);
//glTexCoord2f(10, 10); glVertex3f(50, -1, -50);
//glEnd();
//glDisable(GL_TEXTURE_2D);
//
//
//glEnable(GL_TEXTURE_2D);//土地上
//glBindTexture(GL_TEXTURE_2D, Land->getTexture());
//
//glBegin(GL_TRIANGLE_STRIP);
//glTexCoord2f(0, 0); glVertex3f(-5, -1, -35);
//glTexCoord2f(6, 0); glVertex3f(5, -1, -35);
//glTexCoord2f(0, 10); glVertex3f(-5, -1, -50);
//glTexCoord2f(6, 10); glVertex3f(5, -1, -50);
//glEnd();
//glDisable(GL_TEXTURE_2D);
//
//
//
//glEnable(GL_TEXTURE_2D);//土地下
//glBindTexture(GL_TEXTURE_2D, Land->getTexture());
//glBegin(GL_TRIANGLE_STRIP);
//glTexCoord2f(0, 0); glVertex3f(-5, -1, 50);
//glTexCoord2f(6, 0); glVertex3f(5, -1, 50);
//glTexCoord2f(0, 10); glVertex3f(-5, -1, 0);
//glTexCoord2f(6, 10); glVertex3f(5, -1, 0);
//glEnd();
//glDisable(GL_TEXTURE_2D);
//
//
//glEnable(GL_TEXTURE_2D);//河岸下
//glBindTexture(GL_TEXTURE_2D, blue->getTexture());
//glBegin(GL_TRIANGLE_STRIP);
//glTexCoord2f(0, 0); glVertex3f(-5, -4, 0);
//glTexCoord2f(1, 0); glVertex3f(5, -4, 0);
//glTexCoord2f(0, 1); glVertex3f(-5, -4, -30);
//glTexCoord2f(1, 1); glVertex3f(5, -4, -30);
//glEnd();
//glDisable(GL_TEXTURE_2D);
//
//
//
//glEnable(GL_TEXTURE_2D);//河岸左
//glBindTexture(GL_TEXTURE_2D, Land->getTexture());
//glBegin(GL_TRIANGLE_STRIP);
//glTexCoord2f(0, 0); glVertex3f(-5, -1, 0);
//glTexCoord2f(1, 0); glVertex3f(-5, -4, 0);
//glTexCoord2f(0, 1); glVertex3f(-5, -1, -30);
//glTexCoord2f(1, 1); glVertex3f(-5, -4, -30);
//glEnd();
//glDisable(GL_TEXTURE_2D);
//
//
//
//glEnable(GL_TEXTURE_2D);//河岸右
//glBindTexture(GL_TEXTURE_2D, Land->getTexture());
//glBegin(GL_TRIANGLE_STRIP);
//glTexCoord2f(0, 0); glVertex3f(5, -4, 0);
//glTexCoord2f(1, 0); glVertex3f(5, -1, 0);
//glTexCoord2f(0, 1); glVertex3f(5, -4, -30);
//glTexCoord2f(1, 1); glVertex3f(5, -1, -30);
//glEnd();
//glDisable(GL_TEXTURE_2D);
//
//
//glEnable(GL_TEXTURE_2D);//河岸后
//glBindTexture(GL_TEXTURE_2D, Land->getTexture());
//glBegin(GL_TRIANGLE_STRIP);
//glTexCoord2f(0, 0); glVertex3f(5, -4, 0);
//glTexCoord2f(1, 0); glVertex3f(-5, -4, 0);
//glTexCoord2f(0, 1); glVertex3f(5, -1, 0);
//glTexCoord2f(1, 1); glVertex3f(-5, -1, 0);
//glEnd();
//glDisable(GL_TEXTURE_2D);
//
//
//glEnable(GL_TEXTURE_2D);//河岸前面
//glBindTexture(GL_TEXTURE_2D, Land->getTexture());
//glBegin(GL_TRIANGLE_STRIP);
//glTexCoord2f(0, 0); glVertex3f(-5, -4, -30);
//glTexCoord2f(1, 0); glVertex3f(5, -4, -30);
//glTexCoord2f(0, 1); glVertex3f(-5, -1, -30);
//glTexCoord2f(1, 1); glVertex3f(5, -1, -30);
//glEnd();
//glDisable(GL_TEXTURE_2D);
//
//
//
//
////设置颜色掩码，不绘制颜色
//glColorMask(0, 0, 0, 0);
//glEnable(GL_STENCIL_TEST);
//glStencilFunc(GL_ALWAYS, 1, 1);
//glStencilOp(GL_KEEP, GL_KEEP, GL_REPLACE);
//glDisable(GL_DEPTH_TEST);
//
////用水作为蒙版
//glEnable(GL_TEXTURE_2D);//water
//glBindTexture(GL_TEXTURE_2D, Surface->getTexture());
//glBegin(GL_TRIANGLE_STRIP);
//glNormal3f(0, 2, 0);
//glTexCoord2f(0, 0); glVertex3f(-5, -1, 0);
//glTexCoord2f(1, 0); glVertex3f(5, -1, 0);
//glTexCoord2f(0, 1); glVertex3f(-5, -2, -30);
//glTexCoord2f(1, 1); glVertex3f(5, -2, -30);
//glEnd();
//glDisable(GL_TEXTURE_2D);
//
//
//glEnable(GL_DEPTH_TEST);//启用深度测试
//glColorMask(1, 1, 1, 1);// 可以绘制颜色
//glStencilFunc(GL_EQUAL, 1, 1);//下面的设置指定当我们绘制时，不改变蒙板缓存区的值
//glStencilOp(GL_KEEP, GL_KEEP, GL_KEEP);
//glEnable(GL_CLIP_PLANE0);		 // 使用剪切平面
//glClipPlane(GL_CLIP_PLANE0, eqr); // 设置剪切平面为地面，并设置它的法线为向下
//
//glPushMatrix();
//glTranslatef(0, -3, 0);
//glScalef(1.0f, -1.0f, 1.0f);
//
//glColor4f(1, 1, 1, 0.5f);
//glEnable(GL_BLEND);
//glEnable(GL_TEXTURE_2D);//tree1
//glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
//glBindTexture(GL_TEXTURE_2D, tree->getTexture());
//glBegin(GL_TRIANGLE_STRIP);
//glTexCoord2f(0, 0); glVertex3f(-1, -2, -29);
//glTexCoord2f(1, 0); glVertex3f(1, -2, -29);
//glTexCoord2f(0, 1); glVertex3f(-1, 1, -29);
//glTexCoord2f(1, 1); glVertex3f(1, 1, -29);
//glEnd();
//glDisable(GL_TEXTURE_2D);
//glDisable(GL_BLEND);
//
//glEnable(GL_BLEND);
//glColor4f(1, 1, 1, 0.5f);
//glEnable(GL_TEXTURE_2D);//tree2
//glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
//glBindTexture(GL_TEXTURE_2D, tree->getTexture());
//glBegin(GL_TRIANGLE_STRIP);
//glTexCoord2f(0, 0); glVertex3f(-3, -2, -29);
//glTexCoord2f(1, 0); glVertex3f(-1, -2, -29);
//glTexCoord2f(0, 1); glVertex3f(-3, 1, -29);
//glTexCoord2f(1, 1); glVertex3f(-1, 1, -29);
//glEnd();
//glDisable(GL_TEXTURE_2D);
//glDisable(GL_BLEND);
//
//glEnable(GL_BLEND);
//glColor4f(1, 1, 1, 0.5f);
//glEnable(GL_TEXTURE_2D);//tree3
//glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
//glBindTexture(GL_TEXTURE_2D, tree->getTexture());
//glBegin(GL_TRIANGLE_STRIP);
//glTexCoord2f(0, 0); glVertex3f(1, -2, -29);
//glTexCoord2f(1, 0); glVertex3f(3, -2, -29);
//glTexCoord2f(0, 1); glVertex3f(1, 1, -29);
//glTexCoord2f(1, 1); glVertex3f(3, 1, -29);
//glEnd();
//glDisable(GL_TEXTURE_2D);
//glDisable(GL_BLEND);
//glPopMatrix();
//glDisable(GL_CLIP_PLANE0);//禁用0号剪裁面
//glDisable(GL_STENCIL_TEST);// 关闭蒙板
//
//
//
//glEnable(GL_TEXTURE_2D);//grass
//glBindTexture(GL_TEXTURE_2D, grass->getTexture());
//glBegin(GL_TRIANGLE_STRIP);
//glNormal3f(0, 1, 0);
//glTexCoord2f(0, 0); glVertex3f(-5, -1, -30);
//glTexCoord2f(1, 0); glVertex3f(5, -1, -30);
//glTexCoord2f(0, 1); glVertex3f(-5, -1, -35);
//glTexCoord2f(1, 1); glVertex3f(5, -1, -35);
//glEnd();
//glDisable(GL_TEXTURE_2D);
//
//
//glActiveTexture(GL_TEXTURE1);
//glEnable(GL_TEXTURE_2D);
//glBindTexture(GL_TEXTURE_2D, Surface->getTexture());
//glTexEnvi(GL_TEXTURE_ENV, GL_COMBINE_RGB, GL_REPLACE);
//
//glActiveTexture(GL_TEXTURE2);
//glEnable(GL_TEXTURE_2D);
//glBindTexture(GL_TEXTURE_2D, Surface2->getTexture());
//glTexEnvi(GL_TEXTURE_ENV, GL_TEXTURE_ENV_MODE, GL_COMBINE);
//
//glTexEnvi(GL_TEXTURE_ENV, GL_COMBINE_RGB, GL_MODULATE);
//glTexEnvi(GL_TEXTURE_ENV, GL_SOURCE1_RGB, GL_TEXTURE1);
//glTexEnvi(GL_TEXTURE_ENV, GL_SOURCE2_RGB, GL_TEXTURE2);
//
//static int J = 0;
//
//if (J % 5 == 0)
//{
//	glEnable(GL_BLEND);
//	glColor4f(1.0, 1.0, 1.0, 0.8f);
//	glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
//	glEnable(GL_TEXTURE_2D);
//	glBegin(GL_TRIANGLE_STRIP);
//	glNormal3f(0, 1.5, 0);
//	glMultiTexCoord2f(GL_TEXTURE2, 0, 0); glMultiTexCoord2f(GL_TEXTURE1, 0, 0); glVertex3f(-5, -1, 0);
//	glMultiTexCoord2f(GL_TEXTURE2, 1, 0); glMultiTexCoord2f(GL_TEXTURE1, 1, 0); glVertex3f(5, -1, 0);
//	glMultiTexCoord2f(GL_TEXTURE2, 0, 1); glMultiTexCoord2f(GL_TEXTURE1, 0, 1);  glVertex3f(-5, -1, -30);
//	glMultiTexCoord2f(GL_TEXTURE2, 1, 1); glMultiTexCoord2f(GL_TEXTURE1, 1, 1); glVertex3f(5, -1, -30);
//	glEnd();
//	glDisable(GL_TEXTURE_2D);
//	glDisable(GL_BLEND);
//}
//else
//{
//	glEnable(GL_BLEND);
//	glColor4f(1.0, 1.0, 1.0, 0.8f);
//	glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
//	glEnable(GL_TEXTURE_2D);
//	glBegin(GL_TRIANGLE_STRIP);
//	glNormal3f(0, 1.5, 0);
//	glMultiTexCoord2f(GL_TEXTURE1, 0, 0); glVertex3f(-5, -1, 0);
//	glMultiTexCoord2f(GL_TEXTURE1, 1, 0); glVertex3f(5, -1, 0);
//	glMultiTexCoord2f(GL_TEXTURE1, 0, 1); glVertex3f(-5, -1, -30);
//	glMultiTexCoord2f(GL_TEXTURE1, 1, 1); glVertex3f(5, -1, -30);
//	glEnd();
//	glDisable(GL_TEXTURE_2D);
//	glDisable(GL_BLEND);
//}
//J++;
//glActiveTexture(GL_TEXTURE2); //关闭纹理单元2
//glDisable(GL_TEXTURE_2D);
//glActiveTexture(GL_TEXTURE1); //关闭纹理单元1
//glDisable(GL_TEXTURE_2D);
//
//glActiveTexture(GL_TEXTURE0);
//glDisable(GL_TEXTURE_2D);
///*********************************三棵树*************************************/
//glEnable(GL_BLEND);
//glColor4f(1.0, 1.0, 1.0, 1.0f);
//glEnable(GL_TEXTURE_2D);//tree
//glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
//glBindTexture(GL_TEXTURE_2D, tree->getTexture());
//glBegin(GL_TRIANGLE_STRIP);
//glTexCoord2f(0, 0); glVertex3f(-1, -1.5, -31);
//glTexCoord2f(1, 0); glVertex3f(1, -1.5, -31);
//glTexCoord2f(0, 1); glVertex3f(-1, 2.5, -31);
//glTexCoord2f(1, 1); glVertex3f(1, 2.5, -31);
//glEnd();
//glDisable(GL_TEXTURE_2D);
//glDisable(GL_BLEND);
//
//glEnable(GL_BLEND);
//glColor4f(1.0, 1.0, 1.0, 1.0f);
//glEnable(GL_TEXTURE_2D);//tree2
//glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
//glBindTexture(GL_TEXTURE_2D, tree->getTexture());
//glBegin(GL_TRIANGLE_STRIP);
//glTexCoord2f(0, 0); glVertex3f(-3, -1.5, -31);
//glTexCoord2f(1, 0); glVertex3f(-1, -1.5, -31);
//glTexCoord2f(0, 1); glVertex3f(-3, 2.5, -31);
//glTexCoord2f(1, 1); glVertex3f(-1, 2.5, -31);
//glEnd();
//glDisable(GL_TEXTURE_2D);
//glDisable(GL_BLEND);
//
//glEnable(GL_BLEND);
//glColor4f(1.0, 1.0, 1.0, 1.0f);
//glEnable(GL_TEXTURE_2D);//tree3
//glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
//glBindTexture(GL_TEXTURE_2D, tree->getTexture());
//glBegin(GL_TRIANGLE_STRIP);
//glTexCoord2f(0, 0); glVertex3f(1, -1.5, -31);
//glTexCoord2f(1, 0); glVertex3f(3, -1.5, -31);
//glTexCoord2f(0, 1); glVertex3f(1, 2.5, -31);
//glTexCoord2f(1, 1); glVertex3f(3, 2.5, -31);
//glEnd();
//glDisable(GL_TEXTURE_2D);
//glDisable(GL_BLEND);
/****************************************************************************/




//*************光照效果*************************//
//
//
//static float angle = 0;
//
//// 前侧面
//glEnable(GL_TEXTURE_2D);
//glBindTexture(GL_TEXTURE_2D, grassBlend->getTexture());
//glBegin(GL_QUADS);
//glNormal3f(0.0f, 0.0f, 1.0f);					// 法线指向观察者
//glTexCoord2f(0.0f, 0.0f); glVertex3f(-1.0f, -1.0f, -4.0f);
//glTexCoord2f(1.0f, 0.0f); glVertex3f(1.0f, -1.0f, -4.0f);
//glTexCoord2f(1.0f, 1.0f); glVertex3f(1.0f, 1.0f, -4.0f);
//glTexCoord2f(0.0f, 1.0f); glVertex3f(-1.0f, 1.0f, -4.0f);
//// 后侧面
//glNormal3f(0.0f, 0.0f, -1.0f);					// 法线背向观察者
//glTexCoord2f(1.0f, 0.0f); glVertex3f(-1.0f, -1.0f, -6.0f);
//glTexCoord2f(1.0f, 1.0f); glVertex3f(-1.0f, 1.0f, -6.0f);
//glTexCoord2f(0.0f, 1.0f); glVertex3f(1.0f, 1.0f, -6.0f);
//glTexCoord2f(0.0f, 0.0f); glVertex3f(1.0f, -1.0f, -6.0f);
//// 顶面
//glNormal3f(0.0f, 1.0f, 0.0f);					// 法线向上
//glTexCoord2f(0.0f, 1.0f); glVertex3f(-1.0f, 1.0f, -6.0f);
//glTexCoord2f(0.0f, 0.0f); glVertex3f(-1.0f, 1.0f, -4.0f);
//glTexCoord2f(1.0f, 0.0f); glVertex3f(1.0f, 1.0f, -4.0f);
//glTexCoord2f(1.0f, 1.0f); glVertex3f(1.0f, 1.0f, -6.0f);
//// 底面
//glNormal3f(0.0f, -1.0f, 0.0f);					// 法线朝下
//glTexCoord2f(1.0f, 1.0f); glVertex3f(-1.0f, -1.0f, -6.0f);
//glTexCoord2f(0.0f, 1.0f); glVertex3f(1.0f, -1.0f, -6.0f);
//glTexCoord2f(0.0f, 0.0f); glVertex3f(1.0f, -1.0f, -4.0f);
//glTexCoord2f(1.0f, 0.0f); glVertex3f(-1.0f, -1.0f, -4.0f);
//// 右侧面
//glNormal3f(1.0f, 0.0f, 0.0f);					// 法线朝右
//glTexCoord2f(1.0f, 0.0f); glVertex3f(1.0f, -1.0f, -6.0f);
//glTexCoord2f(1.0f, 1.0f); glVertex3f(1.0f, 1.0f, -6.0f);
//glTexCoord2f(0.0f, 1.0f); glVertex3f(1.0f, 1.0f, -4.0f);
//glTexCoord2f(0.0f, 0.0f); glVertex3f(1.0f, -1.0f, -4.0f);
//// 左侧面
//glNormal3f(-1.0f, 0.0f, 0.0f);					// 法线朝左
//glTexCoord2f(0.0f, 0.0f); glVertex3f(-1.0f, -1.0f, -6.0f);
//glTexCoord2f(1.0f, 0.0f); glVertex3f(-1.0f, -1.0f, -4.0f);
//glTexCoord2f(1.0f, 1.0f); glVertex3f(-1.0f, 1.0f, -4.0f);
//glTexCoord2f(0.0f, 1.0f); glVertex3f(-1.0f, 1.0f, -6.0f);
//
//glEnd();								// 四边形绘制结束
//glDisable(GL_TEXTURE_2D);
//
//
////面法线
//Gizmo::drawLine3D(Vector3D(0, 0, -4), Vector3D(0, 0, -3), sColor(0, 1, 0, 1));//前
//Gizmo::drawLine3D(Vector3D(0, 0, -6), Vector3D(0, 0, -7), sColor(0, 1, 0, 1));//后
//Gizmo::drawLine3D(Vector3D(-1, 0, -5), Vector3D(-2, 0, -5), sColor(0, 1, 0, 1));//左
//Gizmo::drawLine3D(Vector3D(1, 0, -5), Vector3D(2, 0, -5), sColor(0, 1, 0, 1));//右
//Gizmo::drawLine3D(Vector3D(0, 1, -5), Vector3D(0, 2, -5), sColor(0, 1, 0, 1));//上
//Gizmo::drawLine3D(Vector3D(0, -1, -5), Vector3D(0, -2, -5), sColor(0, 1, 0, 1));//下
//
//
//																				//顶点法线
//Gizmo::drawLine3D(Vector3D(-1, 1, -4), Vector3D(-2, 2, -3), sColor(1, 0, 0, 1));//左前上顶点
//Gizmo::drawLine3D(Vector3D(1, 1, -4), Vector3D(2, 2, -3), sColor(1, 0, 0, 1));//右前上顶点
//Gizmo::drawLine3D(Vector3D(-1, 1, -6), Vector3D(-2, 2, -7), sColor(1, 0, 0, 1));//左后上顶点
//Gizmo::drawLine3D(Vector3D(1, 1, -6), Vector3D(2, 2, -7), sColor(1, 0, 0, 1));//右后上顶点
//Gizmo::drawLine3D(Vector3D(-1, -1, -4), Vector3D(-2, -2, -3), sColor(1, 0, 0, 1));//左前下顶点
//Gizmo::drawLine3D(Vector3D(1, -1, -4), Vector3D(2, -2, -3), sColor(1, 0, 0, 1));//右前下顶点
//Gizmo::drawLine3D(Vector3D(-1, -1, -6), Vector3D(-2, -2, -7), sColor(1, 0, 0, 1));//左后下顶点
//Gizmo::drawLine3D(Vector3D(1, -1, -6), Vector3D(2, -2, -7), sColor(1, 0, 0, 1));//右后下顶点
//angle++;
//
//
//
//glEnable(GL_TEXTURE_2D);//grass
//glBindTexture(GL_TEXTURE_2D, grass->getTexture());
//glBegin(GL_TRIANGLE_STRIP);
//glNormal3f(0, 1.5, -15);
//glTexCoord2f(0, 0); glVertex3f(-5, -1, 0);
//glTexCoord2f(1, 0); glVertex3f(5, -1, 0);
//glTexCoord2f(0, 1); glVertex3f(-5, -2, -30);
//glTexCoord2f(1, 1); glVertex3f(5, -2, -30);
//glEnd();
//glDisable(GL_TEXTURE_2D);
//
//
//if (sta == 1)
//{
//	float ambient[] = { 0.3, 0.3,0.3, 1.0 };
//	glLightfv(GL_LIGHT1, GL_AMBIENT, ambient);
//	float ambientmtr[] = { 0.3,0.3, 0.3, 1.0 };
//	glMaterialfv(GL_FRONT_AND_BACK, GL_AMBIENT, ambientmtr);
//	GLfloat shine[] = { 10.0 };
//	glMaterialfv(GL_FRONT_AND_BACK, GL_SHININESS, shine);
//	glEnable(GL_COLOR_MATERIAL);
//	glColorMaterial(GL_FRONT_AND_BACK, GL_AMBIENT_AND_DIFFUSE);
//}
//
//if (sta == 2)
//{
//	float diffuse[] = { 0.4, 0.4, 0.4, 1.0 };
//	glLightfv(GL_LIGHT1, GL_DIFFUSE, diffuse);
//	float diffusemtr[] = { 0.4, 0.4, 0.4, 1.0 };
//	glMaterialfv(GL_FRONT_AND_BACK, GL_DIFFUSE, diffusemtr);
//}
//
//
//if (sta == 3)
//{
//	float specular[] = { 1, 1, 1, 1.0 };
//	glLightfv(GL_LIGHT1, GL_SPECULAR, specular);
//	float specularmtr[] = { 1, 1, 1, 1.0 };
//	glMaterialfv(GL_FRONT_AND_BACK, GL_SPECULAR, specularmtr);
//
//}
//
//if (sta == 5)
//glEnable(GL_LIGHT1);
//
//if (sta == 6)
//{
//	glEnable(GL_LIGHT2);
//
//	float ambient2[] = { 0.3, 0.3, 0.3, 1.0 };//环境光
//	float diffuse2[] = { 0.4,0.4, 0.4, 1.0 };//漫反射光
//	float specular2[] = { 0.3,0.3,0.3, 1.0 };	//高光
//	GLfloat lightPosition2[] = { 0,2,-1,1.0 };//光源位置
//	GLfloat lightDirection2[] = { 0,-1,0 };//光源方向
//	float ambientmtr2[] = { 0.3, 0.3, 0.3, 1.0 };//环境光材质
//	float diffusemtr2[] = { 0.4,0.4, 0.4, 1.0 };//漫反射光材质
//	float specularmtr2[] = { 0.3,0.3,0.3, 1.0 };//高光材质
//	float emission2[] = { 0.5, 0.5, 0.5, 1.0 };//自发光材质
//
//	glLightfv(GL_LIGHT2, GL_POSITION, lightPosition2);
//	glLightfv(GL_LIGHT2, GL_SPOT_DIRECTION, lightDirection2);
//	glLightf(GL_LIGHT2, GL_SPOT_CUTOFF, 10);
//
//	glLightfv(GL_LIGHT2, GL_AMBIENT, ambient2);
//	glLightfv(GL_LIGHT2, GL_DIFFUSE, diffuse2);
//	glLightfv(GL_LIGHT2, GL_SPECULAR, specular2);
//
//	glMaterialfv(GL_FRONT_AND_BACK, GL_AMBIENT, ambientmtr2);
//	glMaterialfv(GL_FRONT_AND_BACK, GL_DIFFUSE, diffusemtr2);
//	glMaterialfv(GL_FRONT_AND_BACK, GL_SPECULAR, specularmtr2);
//	glMaterialfv(GL_FRONT_AND_BACK, GL_EMISSION, emission2);
//	glMaterialf(GL_FRONT_AND_BACK, GL_SHININESS, 120.0f);
//
//	glEnable(GL_COLOR_MATERIAL);
//	glColorMaterial(GL_FRONT_AND_BACK, GL_AMBIENT_AND_DIFFUSE);
//}
//
//
//if (sta == -1)
//{
//	glDisable(GL_LIGHT1);
//	glDisable(GL_LIGHT2);
//}
//


//glPushMatrix();
//glLoadIdentity();//walk
//glTranslatef(0,1,-1);
//CUI_Label label("1,2,3键开灯","空格全关，5,6再次开启",24);
//label.draw();
//glPopMatrix();






//**************************************************//
//**********2017.3.15_alpha混合和透视效果************
//glPushMatrix();
//static int angle = 0;
/*Matrix3D Py;
Matrix3D Z;
Matrix3D Zpy;
Matrix3D Gz;
Matrix3D Esum;*/
/*Py.Translate(0, 2, -10);
Z.XRotate(angle);
Zpy.Translate(0, -4, 0);
Gz.YRotate(angle);
Esum = Gz*Zpy*Z*Py;
glMultMatrixf(Esum.mat);
glCallList(boxe);*/
//
//glLoadIdentity();//earth
//glTranslatef(0, 2, -10);
//glRotatef(angle, 1, 0, 0);
//glTranslatef(0, -4, 0);
//glRotatef(angle, 0, 1, 0);
//glCallList(boxe);
//
//glDepthMask(GL_FALSE);
//glEnable(GL_BLEND);//quad
//glEnable(GL_TEXTURE_2D);
//glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
//
//glLoadIdentity();
//glColor4f(1, 1, 1, 0.5);
//glTranslatef(0, 1, -10);
//glRotatef(angle, 1, 1, 1);
//glBindTexture(GL_TEXTURE_2D, grassBlend->getTexture());
//glBegin(GL_QUADS);
//
//glTexCoord2f(0.0f, 0.0f); glVertex3f(-1.0f, -1.0f, 1.0f);	// 纹理和四边形的左下
//glTexCoord2f(1.0f, 0.0f); glVertex3f(1.0f, -1.0f, 1.0f);	// 纹理和四边形的右下
//glTexCoord2f(1.0f, 1.0f); glVertex3f(1.0f, 1.0f, 1.0f);		// 纹理和四边形的右上
//glTexCoord2f(0.0f, 1.0f); glVertex3f(-1.0f, 1.0f, 1.0f);	// 纹理和四边形的左上
//															// 后面
//glTexCoord2f(1.0f, 0.0f); glVertex3f(-1.0f, -1.0f, -1.0f);	// 纹理和四边形的右下
//glTexCoord2f(1.0f, 1.0f); glVertex3f(-1.0f, 1.0f, -1.0f);	// 纹理和四边形的右上
//glTexCoord2f(0.0f, 1.0f); glVertex3f(1.0f, 1.0f, -1.0f);	// 纹理和四边形的左上
//glTexCoord2f(0.0f, 0.0f); glVertex3f(1.0f, -1.0f, -1.0f);	// 纹理和四边形的左下
//															// 顶面
//glTexCoord2f(0.0f, 1.0f); glVertex3f(-1.0f, 1.0f, -1.0f);	// 纹理和四边形的左上
//glTexCoord2f(0.0f, 0.0f); glVertex3f(-1.0f, 1.0f, 1.0f);	// 纹理和四边形的左下
//glTexCoord2f(1.0f, 0.0f); glVertex3f(1.0f, 1.0f, 1.0f);		// 纹理和四边形的右下
//glTexCoord2f(1.0f, 1.0f); glVertex3f(1.0f, 1.0f, -1.0f);	// 纹理和四边形的右上
//															// 底面
//glTexCoord2f(1.0f, 1.0f); glVertex3f(-1.0f, -1.0f, -1.0f);	// 纹理和四边形的右上
//glTexCoord2f(0.0f, 1.0f); glVertex3f(1.0f, -1.0f, -1.0f);	// 纹理和四边形的左上
//glTexCoord2f(0.0f, 0.0f); glVertex3f(1.0f, -1.0f, 1.0f);	// 纹理和四边形的左下
//glTexCoord2f(1.0f, 0.0f); glVertex3f(-1.0f, -1.0f, 1.0f);	// 纹理和四边形的右下
//															// 右面
//glTexCoord2f(1.0f, 0.0f); glVertex3f(1.0f, -1.0f, -1.0f);	// 纹理和四边形的右下
//glTexCoord2f(1.0f, 1.0f); glVertex3f(1.0f, 1.0f, -1.0f);	// 纹理和四边形的右上
//glTexCoord2f(0.0f, 1.0f); glVertex3f(1.0f, 1.0f, 1.0f);		// 纹理和四边形的左上
//glTexCoord2f(0.0f, 0.0f); glVertex3f(1.0f, -1.0f, 1.0f);	// 纹理和四边形的左下
//															// 左面
//glTexCoord2f(0.0f, 0.0f); glVertex3f(-1.0f, -1.0f, -1.0f);	// 纹理和四边形的左下
//glTexCoord2f(1.0f, 0.0f); glVertex3f(-1.0f, -1.0f, 1.0f);	// 纹理和四边形的右下
//glTexCoord2f(1.0f, 1.0f); glVertex3f(-1.0f, 1.0f, 1.0f);	// 纹理和四边形的右上
//glTexCoord2f(0.0f, 1.0f); glVertex3f(-1.0f, 1.0f, -1.0f);	// 纹理和四边形的左上
//glEnd();
//
//glDisable(GL_TEXTURE);
//glDisable(GL_BLEND);
//glDepthMask(GL_TRUE);
//
//glLoadIdentity();
//glTranslatef(-4, 0, -10);
//glBindTexture(GL_TEXTURE_2D, home->getTexture());
//glBegin(GL_TRIANGLE_STRIP);
//glTexCoord2f(1, 0); glVertex3f(1, -1, 0);
//glTexCoord2f(1, 1);	glVertex3f(1, 1, 0);
//glTexCoord2f(0, 0);	glVertex3f(-1, -1, 0);
//glTexCoord2f(0, 1); glVertex3f(-1, 1, 0);
//glEnd();
//
//glDepthMask(GL_FALSE);
//static float m_alpha = 1.0f;
//static float up = -1;//慢慢升起的字
//glColor4f(1, 1, 1, m_alpha);
//glLoadIdentity();
//glTranslatef(-4, up, -10);
//glEnable(GL_TEXTURE_2D);
//glEnable(GL_BLEND);
//glEnable(GL_SCISSOR_TEST);
//glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
//glScissor(20, 100, 300, 360);
//glBindTexture(GL_TEXTURE_2D, 字->getTexture());
//glBegin(GL_TRIANGLE_STRIP);
//glTexCoord2f(1, 0); glVertex3f(1, -1, 0);
//glTexCoord2f(1, 1);	glVertex3f(1, 1, 0);
//glTexCoord2f(0, 0);	glVertex3f(-1, -1, 0);
//glTexCoord2f(0, 1); glVertex3f(-1, 1, 0);
//glEnd();
//glDisable(GL_TEXTURE_2D);
//glDisable(GL_BLEND);
//glDisable(GL_SCISSOR_TEST);
//up += 0.005;
//angle++;
//if (up >= 0)
//m_alpha -= 0.005;
//if (m_alpha < -50)
//	m_alpha = 1;
//
//glDepthMask(GL_TRUE);
//
//glPopMatrix();
//树
//glDepthMask(GL_FALSE);
//glEnable(GL_BLEND);//tree
//glBlendFunc(GL_ONE, GL_ONE);
//glEnable(GL_TEXTURE_2D);
//glBindTexture(GL_TEXTURE_2D, tree->getTexture());
//glBegin(GL_TRIANGLE_STRIP);
//glTexCoord2f(1, 0); glVertex3f(1, -1, -10);
//glTexCoord2f(1, 1);	glVertex3f(1, 1 , -10);
//glTexCoord2f(0, 0);	glVertex3f(-1,-1, -10);
//glTexCoord2f(0, 1); glVertex3f(-1, 1, -10);
//glEnd();
//glDisable(GL_TEXTURE_2D);
//glDepthMask(GL_TRUE);
//glDisable(GL_BLEND);




//2017.3.14在3D空间里漫游&&颜色混合&&单击鼠标左键有贴花的效果

//glActiveTexture(GL_TEXTURE1); //启动纹理单元1
//glEnable(GL_TEXTURE_2D);
//glBindTexture(GL_TEXTURE_2D, grass->getTexture());
//glTexEnvi(GL_TEXTURE_ENV, GL_COMBINE_RGB, GL_REPLACE);
//
//glActiveTexture(GL_TEXTURE2); //启动纹理单元2
//glEnable(GL_TEXTURE_2D);
//glBindTexture(GL_TEXTURE_2D, grassBlend->getTexture());
//glTexEnvi(GL_TEXTURE_ENV, GL_TEXTURE_ENV_MODE, GL_COMBINE);
//
//glTexEnvi(GL_TEXTURE_ENV, GL_COMBINE_RGB, GL_MODULATE);
//glTexEnvi(GL_TEXTURE_ENV, GL_SOURCE1_RGB, GL_TEXTURE1);
//glTexEnvi(GL_TEXTURE_ENV, GL_SOURCE2_RGB, GL_TEXTURE2);
//
//glEnable(GL_TEXTURE_2D);
////下面
//glBegin(GL_TRIANGLE_STRIP);
//glMultiTexCoord2f(GL_TEXTURE1, 0, 0); glMultiTexCoord2f(GL_TEXTURE2, 0, 0); glVertex3f(-5, -1, 0);
//glMultiTexCoord2f(GL_TEXTURE1, 1, 0); glMultiTexCoord2f(GL_TEXTURE2, 1, 0);  glVertex3f(5, -1, 0);
//glMultiTexCoord2f(GL_TEXTURE1, 0, 1); glMultiTexCoord2f(GL_TEXTURE2, 0, 1); glVertex3f(-5, -2, -30);
//glMultiTexCoord2f(GL_TEXTURE1, 1, 1); glMultiTexCoord2f(GL_TEXTURE2, 1, 1); glVertex3f(5, -2, -30);
//glEnd();
//glActiveTexture(GL_TEXTURE2); //关闭纹理单元2
//glDisable(GL_TEXTURE_2D);
//glActiveTexture(GL_TEXTURE1); //关闭纹理单元1
//glDisable(GL_TEXTURE_2D);
//
//glActiveTexture(GL_TEXTURE0);
//glEnable(GL_TEXTURE_2D);
//glBindTexture(GL_TEXTURE_2D, tree->getTexture());
//glBegin(GL_TRIANGLE_STRIP);
//glTexCoord2f(1, 0); glVertex3f(1.5, 0, -10);
//glTexCoord2f(1, 1);	glVertex3f(1.5, 3, -10);
//glTexCoord2f(0, 0);	glVertex3f(-3, 0, -10);
//glTexCoord2f(0, 1); glVertex3f(-3, 3, -10);
//glEnd();
//glDisable(GL_TEXTURE_2D);
//
//
//
//glActiveTexture(GL_TEXTURE0); //启动纹理单元3
//glEnable(GL_TEXTURE_2D);
//glBindTexture(GL_TEXTURE_2D, home->getTexture());
//glTexEnvi(GL_TEXTURE_ENV, GL_TEXTURE_ENV_MODE, GL_REPLACE);
//
//glActiveTexture(GL_TEXTURE1); //启动纹理单元4
//glEnable(GL_TEXTURE_2D);
//glBindTexture(GL_TEXTURE_2D, dankong->getTexture());
//glTexEnvi(GL_TEXTURE_ENV, GL_TEXTURE_ENV_MODE, GL_DECAL);
//
//
//GLfloat x_m, y_m, z_m, u_m, v_m;				// 顶点的临时 X, Y, Z, U 和 V 的数值
//numtriangles = sector1.numtriangles;				// 取得Sector1的三角形数量
//if (M_Ldown)
//{
//	for (int loop_m = 0; loop_m < numtriangles; loop_m++)	// 逐个处理三角形	// 遍历所有的三角形
//	{
//		glBegin(GL_TRIANGLES);					// 开始绘制三角形
//		glNormal3f(0.0f, 0.0f, 1.0f);			// 指向前面的法线
//		x_m = sector1.triangle[loop_m].vertex[0].x;	// 第一点的 X 分量
//		y_m = sector1.triangle[loop_m].vertex[0].y;	// 第一点的 Y 分量
//		z_m = sector1.triangle[loop_m].vertex[0].z;	// 第一点的 Z 分量
//		u_m = sector1.triangle[loop_m].vertex[0].u;	// 第一点的 U  纹理坐标
//		v_m = sector1.triangle[loop_m].vertex[0].v;	// 第一点的 V  纹理坐标
//		glMultiTexCoord2f(GL_TEXTURE0, u_m, v_m); glMultiTexCoord2f(GL_TEXTURE1, u_m, v_m);
//		glVertex3f(x_m, y_m, z_m);	// 设置纹理坐标和顶点
//
//		x_m = sector1.triangle[loop_m].vertex[1].x;	// 第二点的 X 分量
//		y_m = sector1.triangle[loop_m].vertex[1].y;	// 第二点的 Y 分量
//		z_m = sector1.triangle[loop_m].vertex[1].z;	// 第二点的 Z 分量
//		u_m = sector1.triangle[loop_m].vertex[1].u;	// 第二点的 U  纹理坐标
//		v_m = sector1.triangle[loop_m].vertex[1].v;	// 第二点的 V  纹理坐标
//		glMultiTexCoord2f(GL_TEXTURE0, u_m, v_m); glMultiTexCoord2f(GL_TEXTURE1, u_m, v_m);
//		glVertex3f(x_m, y_m, z_m);	// 设置纹理坐标和顶点
//
//		x_m = sector1.triangle[loop_m].vertex[2].x;	// 第三点的 X 分量
//		y_m = sector1.triangle[loop_m].vertex[2].y;	// 第三点的 Y 分量
//		z_m = sector1.triangle[loop_m].vertex[2].z;	// 第三点的 Z 分量
//		u_m = sector1.triangle[loop_m].vertex[2].u;	// 第二点的 U  纹理坐标
//		v_m = sector1.triangle[loop_m].vertex[2].v;	// 第二点的 V  纹理坐标
//		glMultiTexCoord2f(GL_TEXTURE0, u_m, v_m); glMultiTexCoord2f(GL_TEXTURE1, u_m, v_m);
//		glVertex3f(x_m, y_m, z_m);	// 设置纹理坐标和顶点
//		glEnd();						// 三角形绘制结束
//
//	}
//}
//else
//{
//	for (int loop_m = 0; loop_m < numtriangles; loop_m++)	// 逐个处理三角形	// 遍历所有的三角形
//	{
//		glBegin(GL_TRIANGLES);					// 开始绘制三角形
//		glNormal3f(0.0f, 0.0f, 1.0f);			// 指向前面的法线
//		x_m = sector1.triangle[loop_m].vertex[0].x;	// 第一点的 X 分量
//		y_m = sector1.triangle[loop_m].vertex[0].y;	// 第一点的 Y 分量
//		z_m = sector1.triangle[loop_m].vertex[0].z;	// 第一点的 Z 分量
//		u_m = sector1.triangle[loop_m].vertex[0].u;	// 第一点的 U  纹理坐标
//		v_m = sector1.triangle[loop_m].vertex[0].v;	// 第一点的 V  纹理坐标
//		glMultiTexCoord2f(GL_TEXTURE0, u_m, v_m); glVertex3f(x_m, y_m, z_m);	// 设置纹理坐标和顶点
//
//		x_m = sector1.triangle[loop_m].vertex[1].x;	// 第二点的 X 分量
//		y_m = sector1.triangle[loop_m].vertex[1].y;	// 第二点的 Y 分量
//		z_m = sector1.triangle[loop_m].vertex[1].z;	// 第二点的 Z 分量
//		u_m = sector1.triangle[loop_m].vertex[1].u;	// 第二点的 U  纹理坐标
//		v_m = sector1.triangle[loop_m].vertex[1].v;	// 第二点的 V  纹理坐标
//		glMultiTexCoord2f(GL_TEXTURE0, u_m, v_m); glVertex3f(x_m, y_m, z_m);	// 设置纹理坐标和顶点
//
//		x_m = sector1.triangle[loop_m].vertex[2].x;	// 第三点的 X 分量
//		y_m = sector1.triangle[loop_m].vertex[2].y;	// 第三点的 Y 分量
//		z_m = sector1.triangle[loop_m].vertex[2].z;	// 第三点的 Z 分量
//		u_m = sector1.triangle[loop_m].vertex[2].u;	// 第二点的 U  纹理坐标
//		v_m = sector1.triangle[loop_m].vertex[2].v;	// 第二点的 V  纹理坐标
//		glMultiTexCoord2f(GL_TEXTURE0, u_m, v_m); glVertex3f(x_m, y_m, z_m);	// 设置纹理坐标和顶点
//		glEnd();						// 三角形绘制结束
//	}
//}
//glActiveTexture(GL_TEXTURE1); //关闭纹理单元2
//glDisable(GL_TEXTURE_2D);
//glActiveTexture(GL_TEXTURE0); //关闭纹理单元1
//glDisable(GL_TEXTURE_2D);









//2017.3.11存入
//四个片面组成的房间
//上面
/*glBindTexture(GL_TEXTURE_2D, diban->getTexture());
glBegin(GL_TRIANGLE_STRIP);
glTexCoord2f(0, 0);  glVertex3f(1,1,0);
glTexCoord2f(1, 0);  glVertex3f(-1,1,0);
glTexCoord2f(0, 1);  glVertex3f(1,2,-20);
glTexCoord2f(1, 1);  glVertex3f(-1,2,-20);
glEnd();*/
//下面
//glBindTexture(GL_TEXTURE_2D, diban->getTexture());
//glBegin(GL_TRIANGLE_STRIP);
//glTexCoord2f(0, 0);  glVertex3f(-1, -1, 0);
//glTexCoord2f(1, 0);  glVertex3f(1, -1, 0);
//glTexCoord2f(0, 1);  glVertex3f(-1, -2, -20);
//glTexCoord2f(1, 1);  glVertex3f(1, -2, -20);
//glEnd();
//左边
//glBindTexture(GL_TEXTURE_2D,tree->getTexture());
//glBegin(GL_TRIANGLE_STRIP);
//glTexCoord2f(0, 1);  glVertex3f(-1,1,0);
//glTexCoord2f(0, 0);  glVertex3f(-1,-1,0);
//glTexCoord2f(1,1);  glVertex3f(-1,2,-20);
//glTexCoord2f(1, 0);  glVertex3f(-1,-2,-20);
//glEnd();

////右边
//glBindTexture(GL_TEXTURE_2D, tree->getTexture());
//glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
//glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
//glBegin(GL_TRIANGLE_STRIP);
//glTexCoord2f(1, 0);  glVertex3f(1, -1, 0);
//glTexCoord2f(0, 0);  glVertex3f(1, 1, 0);
//glTexCoord2f(1, 1);  glVertex3f(1, -2, -20);
//glTexCoord2f(0, 1);  glVertex3f(1, 2, -20);
//glEnd();


//glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
//glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);

/*for (int i = 0; i <width*height;i++)黑白效果
{
GLubyte blend = (int)(imageData[0 + i * bytesPerPixel] * 0.5 +
imageData[1 + i * bytesPerPixel] * 0.6 +
imageData[2 + i * bytesPerPixel] * 0.5);
imageData[0 + i *bytesPerPixel] = imageData[1 + i * bytesPerPixel] = imageData[2 + i * bytesPerPixel] = blend;
}*/



//************把图片内的像素信息更改为随机色**********
//glEnable(GL_TEXTURE_2D);
//for (int i = 0; i < last->getWidth()*last->getHeight();i++)
//{
//	last->getImageData()[0 + i * 3] = rand() % 255;
//	last->getImageData()[1 + i * 3] = rand() % 255;
//	last->getImageData()[2 + i * 3] = rand() % 255;
//}
//glBindTexture(GL_TEXTURE_2D, last->getTexture());
//glTexSubImage2D(GL_TEXTURE_2D, 0, 0, 0, last->getWidth(), last->getHeight(),
//	GL_RGB, GL_UNSIGNED_BYTE, last->getImageData());
//
//glBegin(GL_TRIANGLE_STRIP);
//glTexCoord2f(1, 0);	glVertex3f(1, -2, -20);
//glTexCoord2f(1, 1); glVertex3f(1, 2, -20);
//glTexCoord2f(0, 0); glVertex3f(-1, -2, -20);
//glTexCoord2f(0, 1); glVertex3f(-1, 2, -20);
//glEnd();
//glColor3f(1, 1, 1);






//3.9号存入__地球公转自转和拖动金字塔.


//呼叫链表与画金字塔的算法
//box = glGenLists(1);
//glNewList(box, GL_COMPILE);
////glEnable(GL_TEXTURE_2D);
////glBindTexture(GL_TEXTURE_2D, texture);

//glBegin(GL_QUADS);
//const static int N=6;
//for (int y = 0;y < N;y++)//y
//{
//	for (int x = 0; x <N - y; x++)//x
//	{
//		for (int z = 0; z <N - y; z++)//z
//		{
//			if ((x+z)%2 == 0)
//				glColor3f(1, 1,1);
//			else
//				glColor3f(0,0,0);
//		
//			glBegin(GL_TRIANGLE_STRIP);
//			glVertex3f(-0.1 + x*0.2 + y*0.1, 0.1 + z*0.2 + y*0.1, 0.1f + y*0.2);
//			glVertex3f(-0.1 + x*0.2 + y*0.1, -0.1 + z*0.2 + y*0.1, 0.1f + y*0.2);
//			glVertex3f(0.1 + x*0.2 + y*0.1, 0.1 + z*0.2 + y*0.1, 0.1f + y*0.2);
//			glVertex3f(0.1 + x*0.2 + y*0.1, -0.1 + z*0.2 + y*0.1, 0.1f + y*0.2);
//			glVertex3f(0.1 + x*0.2 + y*0.1, 0.1 + z*0.2 + y*0.1, -0.1f + y*0.2);
//			glVertex3f(0.1 + x*0.2 + y*0.1, -0.1 + z*0.2 + y*0.1, -0.1f + y*0.2);
//			glVertex3f(-0.1 + x*0.2 + y*0.1, 0.1 + z*0.2 + y*0.1, -0.1f + y*0.2);
//			glVertex3f(-0.1 + x*0.2 + y*0.1, -0.1 + z*0.2 + y*0.1, -0.1f + y*0.2);
//			glVertex3f(-0.1 + x*0.2 + y*0.1, 0.1 + z*0.2 + y*0.1, 0.1f + y*0.2);
//			glVertex3f(-0.1 + x*0.2 + y*0.1, -0.1 + z*0.2 + y*0.1, 0.1f + y*0.2);
//			glEnd();
//			glBegin(GL_TRIANGLE_STRIP);
//			glVertex3f(-0.1 + x*0.2 + y*0.1, 0.1 + z*0.2 + y*0.1, -0.1f + y*0.2);
//			glVertex3f(-0.1 + x*0.2 + y*0.1, 0.1 + z*0.2 + y*0.1, 0.1f + y*0.2);
//			glVertex3f(0.1 + x*0.2 + y*0.1, 0.1 + z*0.2 + y*0.1, -0.1f + y*0.2);
//			glVertex3f(0.1 + x*0.2 + y*0.1, 0.1 + z*0.2 + y*0.1, 0.1f + y*0.2);
//			glEnd();
//			glBegin(GL_TRIANGLE_STRIP);
//			glVertex3f(0.1 + x*0.2 + y*0.1, -0.1 + z*0.2 + y*0.1, -0.1f + y*0.2);
//			glVertex3f(0.1 + x*0.2 + y*0.1, -0.1 + z*0.2 + y*0.1, 0.1f + y*0.2);
//			glVertex3f(-0.1 + x*0.2 + y*0.1, -0.1 + z*0.2 + y*0.1, -0.1f + y*0.2);
//			glVertex3f(-0.1 + x*0.2 + y*0.1, -0.1 + z*0.2 + y*0.1, 0.1f + y*0.2);
//			glEnd();
//		}
//	}
//}
////glDisable(GL_TEXTURE_2D);
//glEndList();
//box2 = glGenLists(1);
//glNewList(box2, GL_COMPILE);
//float z = -30.0f;//z的初始深度
//for (int l = 0; l < 20; l++)//金字塔的层数
//{
//	for (int x = 0;x < l;x++)//
//	{
//		for (int y = 0; y < l;y++)
//		{
//			glLoadIdentity();
//			glTranslatef(x, y, z);
//			glCallList(box);

//			glLoadIdentity();
//			glTranslatef(-x, y, z);
//			glCallList(box);

//			glLoadIdentity();
//			glTranslatef(-x, -y, z);
//			glCallList(box);

//			glLoadIdentity();
//			glTranslatef(x, -y, z);
//			glCallList(box);
//		}
//	}
//	z -= 2.0f;
//}
//glEndList();
////太阳呼叫列表
//boxs = glGenLists(1);
//glNewList(boxs, GL_COMPILE);
//glEnable(GL_TEXTURE_2D);
//glBindTexture(GL_TEXTURE_2D, sunP->getTexture());
//gluSphere(quadratic, 0.8f, 32, 32);
//glDisable(GL_TEXTURE_2D);
//glEndList();
//
////地球呼叫列表
//boxe = glGenLists(1);
//glNewList(boxe, GL_COMPILE);
//glEnable(GL_TEXTURE_2D);
//glBindTexture(GL_TEXTURE_2D, earthP->getTexture());
//gluSphere(quadratic, 0.4f, 32, 32);
//glDisable(GL_TEXTURE_2D);
//glEndList();
//
////月亮呼叫列表
//boxm = glGenLists(1);
//glNewList(boxm, GL_COMPILE);
//glEnable(GL_TEXTURE_2D);
//glBindTexture(GL_TEXTURE_2D, moonP->getTexture());
//gluSphere(quadratic, 0.3f, 32, 32);
//glDisable(GL_TEXTURE_2D);
//glEndList();

//glLoadIdentity();
//SaveMult = CMouseTrack::getnewMat()*CMouseTrack::getoldMat();
//glMultMatrixf(SaveMult.mat);
//
//static float Angle = 0;
//glLoadIdentity();
//glTranslatef(0, -1, -5);
//Matrix3D sunZ;
//Matrix3D sunPy;
//Matrix3D sun;
//sunZ.XRotate(Angle);
//sunPy.Translate(0, 0, -1);
//sun = sunZ*sunPy;
//glMultMatrixf(sun.mat);
//glCallList(boxs);


//glLoadIdentity();
//Matrix3D earthZ;
//Matrix3D earthPy;
//Matrix3D earthGz;
//Matrix3D earth;
//glTranslatef(0, -1, -5);
////gluLookAt(5.0, 5.0, 5.0, 0.0, 0.0, 0. - 6, -1, 1,0);
//earthZ.XRotate(Angle);
//earthPy.Translate(2, 0, -1);
//earthGz.YRotate(Angle);
//earth = earthZ*earthPy*earthGz;
//glMultMatrixf(earth.mat);
//glCallList(boxe);

//glLoadIdentity();
//Matrix3D moonZ;
//Matrix3D moonPy;
//Matrix3D moonGz;
//Matrix3D moon1;
//Matrix3D moon;
//glTranslatef(0, -1, -5);
//moonPy.Translate(2, 0, 0);
//moonZ.YRotate(Angle);
//moon1 = earthPy*earthGz;
//moon = moonZ*moonPy*moonZ*moon1;
//glMultMatrixf(moon.mat);
//glCallList(boxm);
//Angle++;

//float dtor = 3.14 / 180.0;
//Vector3D dsum;
//glPushMatrix();
//glLoadIdentity();
//glLineWidth(2.0f);
//glColor3f(0, 1, 0);

//dsum = Vector3D(0, -1, 0);
//glTranslatef(0, 0, -5.0);
//glBegin(GL_LINE_LOOP);
//for (int theta = 0;theta <= 360;theta += 2)
//	glVertex3f(2 * cosf(theta*dtor) + dsum.x, dsum.y, 2 * sinf(theta*dtor) + dsum.z);
//glEnd();
//glPopMatrix();


//Matrix3D moonPingY;


//Vector3D dear;
//glPushMatrix();
//glLoadIdentity();
//glLineWidth(2.0f);
//glColor3f(1, 0, 0);
//dear = earth*Vector3D(0, 0,0);
//glTranslatef(0, -1, -5);


//glBegin(GL_LINE_LOOP);
//for (int theta = 0;theta <= 360;theta += 2)
//	glVertex3f(2 * cosf(theta*dtor) + dear.x, dear.y, 2 * sinf(theta*dtor) + dear.z);;
//glEnd();
//glPopMatrix();
//glColor3f(1, 1, 1);




/*glColor3f(1, 1, 0);
glLoadIdentity();
glTranslatef(0, 0, -7);
Matrix3 temp;
temp.Translate(-0.5, -0.5,-0.4);
SaveMult = temp*(newMat*oldMat);
glMultMatrixf(SaveMult.mat);
glCallList(box);*/

/*if (isPause)
CSceneManage::getInstance()->pause();
else
CSceneManage::getInstance()->run();*/



//glColor3f(1, 1, 0);  glVertex3f(-1.0f, -1.0f, 1.0f);	// 纹理和四边形的左下
//glColor3f(1, 1, 0);  glVertex3f(1.0f, -1.0f, 1.0f);	// 纹理和四边形的右下
//glColor3f(1, 0, 0);  glVertex3f(1.0f, 1.0f, 1.0f);		// 纹理和四边形的右上
//glColor3f(0, 0, 1);  glVertex3f(-1.0f, 1.0f, 1.0f);	// 纹理和四边形的左上
//													// 后面
//glColor3f(0, 1, 0);  glVertex3f(-1.0f, -1.0f, -1.0f);	// 纹理和四边形的右下
//glColor3f(1, 0, 0);  glVertex3f(-1.0f, 1.0f, -1.0f);	// 纹理和四边形的右上
//glColor3f(0, 1, 0);  glVertex3f(1.0f, 1.0f, -1.0f);	// 纹理和四边形的左上
//glColor3f(0, 1, 1);  glVertex3f(1.0f, -1.0f, -1.0f);	// 纹理和四边形的左下
//														// 顶面
//glColor3f(0, 0, 1); glVertex3f(-1.0f, 1.0f, -1.0f);	// 纹理和四边形的左上
//glColor3f(1, 0, 0);  glVertex3f(-1.0f, 1.0f, 1.0f);	// 纹理和四边形的左下
//glColor3f(0, 1, 1); glVertex3f(1.0f, 1.0f, 1.0f);		// 纹理和四边形的右下
//glColor3f(1, 1, 0); glVertex3f(1.0f, 1.0f, -1.0f);	// 纹理和四边形的右上
//													// 底面
//glColor3f(0, 0, 1); glVertex3f(-1.0f, -1.0f, -1.0f);	// 纹理和四边形的右上
//glColor3f(1, 0, 0); glVertex3f(1.0f, -1.0f, -1.0f);	// 纹理和四边形的左上
//glColor3f(0, 1, 1); glVertex3f(1.0f, -1.0f, 1.0f);	// 纹理和四边形的左下
//glColor3f(1, 1, 0); glVertex3f(-1.0f, -1.0f, 1.0f);	// 纹理和四边形的右下
//													// 右面
//glColor3f(0, 0, 1); glVertex3f(1.0f, -1.0f, -1.0f);	// 纹理和四边形的右下
//glColor3f(1, 0, 0); glVertex3f(1.0f, 1.0f, -1.0f);	// 纹理和四边形的右上
//glColor3f(0, 1, 1); glVertex3f(1.0f, 1.0f, 1.0f);		// 纹理和四边形的左上
//glColor3f(1, 1, 0); glVertex3f(1.0f, -1.0f, 1.0f);	// 纹理和四边形的左下
//													// 左面
//glColor3f(0, 0, 1); glVertex3f(-1.0f, -1.0f, -1.0f);	// 纹理和四边形的左下
//glColor3f(1, 0, 0); glVertex3f(-1.0f, -1.0f, 1.0f);	// 纹理和四边形的右下
//glColor3f(0, 1, 1); glVertex3f(-1.0f, 1.0f, 1.0f);	// 纹理和四边形的右上
//glColor3f(1, 1, 0); glVertex3f(-1.0f, 1.0f, -1.0f);	// 纹理和四边形的左上
//


//3.7号放入，一维数组矩阵算法
//Vector2 operator * (Vector2 &vec)//矩阵乘向量//*列向量
//{
//	Vector2 temp;
//	temp.x = mat[0] * vec.x + mat[1] * vec.y + mat[12];
//	temp.y = mat[4] * vec.x + mat[5] * vec.y + mat[13];
//	return temp;
//}

//friend Vector2 operator * (Vector2 &vec, Matrix3 &mat)//向量乘矩阵//*行向量
//{
//	Vector2 temp;
//	temp.x = vec.x*mat.mat[0] +vec.y*mat.mat[4]+mat.mat[12];
//	temp.y = vec.x*mat.mat[1] +vec.y*mat.mat[5]+mat.mat[13];
//	return temp;
//}


//Matrix3 operator * (Matrix3& mat)//矩阵相乘
//{
//	Matrix3 temp;
//	for (int i = 0; i < 4; i++)
//	{
//		for (int j = 0; j < 4; j++)
//		{
//			temp.mat[i * 4 + j] = 0;
//			for (int k = 0; k < 4; k++)
//			{
//				temp.mat[i * 4 + j] += mat[i * 4 + k] * mat.mat[k * 4 + j];
//			}
//		}
//	}
//	return temp;
//}


//Matrix3& operator *=(Matrix3& mat)
//{
//	Matrix3 n;
//	for (int i = 0; i < 4; i++)
//	{
//		for (int j = 0; j < 4; j++)
//		{
//			n.mat[i * 4 + j] = 0;
//			for (int k = 0; k < 4; k++)
//			{
//				n.mat[i * 4 + j] += mat[i * 4 + k] * mat.mat[k * 4 + j];
//			}
//		}
//	}
//	for (int i = 0; i < 16; i++)
//	{
//		this->mat[i] = n.mat[i];
//	}
//	return *this;
//}



//static Matrix3 Mul(Matrix3 &mat1, Matrix3 &mat2)
//{
//	Matrix3 temp;
//	for (int i = 0; i < 4; i++)
//	{
//		for (int j = 0; j < 4; j++)
//		{
//			temp.mat[i * 4 + j] = 0;
//			for (int k = 0; k < 4; k++)
//			{
//				temp.mat[i * 4 + j] += mat1.mat[i * 4 + k] * mat2.mat[k * 4 + j];
//			}
//		}
//	}
//	return temp;
//}


//static void Rotate(Matrix3 &mat, float angle)
//{
//	float GL_angle = angle*PI/180;
//	mat.mat[0] = cos(GL_angle); mat.mat[1] = sin(GL_angle); mat.mat[2];
//	mat.mat[4] = -sin(GL_angle); mat.mat[5] =cos(GL_angle); mat.mat[6];
//	mat.mat[12] ; mat.mat[13] ; mat.mat[14];
//}

//void Rotate(float angle)
//{
//	float GL_angle = angle*PI / 180;
//	mat[0] = cos(GL_angle); mat[1] = sin(GL_angle);mat[2];
//	mat[4] = -sin(GL_angle);mat[5] = cos(GL_angle);mat[6];
//	mat[12]; mat[13];mat[14];
//}

//static void Translate(Matrix3 &mat, float x, float y)
//{
//	mat.mat[12] = x; mat.mat[13] = y; mat.mat[14]; mat.mat[15] =1;
//}
//void Translate(float x, float y)
//{
//	mat[12] = x;mat[13] = y; mat[14]; mat[15] = 1;
//}


//static void X_HorizontalFlip(Matrix3& mat)
//{
//	mat.mat[0] *= -1;
//}

//static void Y_HorizintalFlip(Matrix3 &mat)//水平翻转矩阵
//{
//	mat.mat[5] *= -1;
//}
//
////对角线翻转矩阵
//static void DiagonalFlip(Matrix3 &mat)
//{
//	mat.mat[0] *= -1;
//	mat.mat[5] *= -1;
//}

//static void Scale(Matrix3 &mat, float sx, float sy, float sz)
//{
//	mat.mat[0] *=sx; 
//	mat.mat[5] *=sy;
//	mat.mat[10]*=sz;
//}

//void  Scale(float sx, float sy, float sz)
//{
//	mat[0] *= sx;
//	mat[5] *= sy;
//	mat[10]*= sz;
//}
//{
//	/*mat[0] = 1; mat[1] = 0; mat[2] = 0; mat[3] = 0;
//	mat[4] = 0; mat[5] = 1; mat[6] = 0; mat[7] = 0;
//	mat[8] = 0; mat[9] = 0; mat[10] = 1; mat[11] = 0;
//	mat[12] = 0;mat[13] = 0;mat[14] = 0; mat[15] = 1;*/
//}



//****************2.28放入****************************************
//titlescene->_draw();
//titlescene->_update();

//射箭的
//Vector2 start(0, 0);
//Vector2 end(0, 0);

//static const float k = 0.1f;			//弹簧的劲度系数
//static const float m =1.0f;				//箭的质量
//static const float g = 9.8f;			//重力加速度
//static float xx;
//static float score = 0;
//float offsetTime = updateTime();
//static float time =0;
//time += offsetTime;
//static float Angle =0.1;
//static float tempAngle;
//back->draw();
//glLoadIdentity();

// if (Mouse_down)
// {
//	 Gizmo::drawLine(lineStart, lineEnd, sColor(1, 0, 0, 1));
// }

// if(!Mouse_down)
// {
//	 if (mousePos.y - oldMousePos.y > 0)
//	 {
//		 Angle--;
//	 }
//	 else if (mousePos.y - oldMousePos.y <0)
//	 {
//		 Angle++;
//	 }
//	 oldMousePos = mousePos;
// }

// if (Angle>= 45)
//	 Angle = 45;
// if (Angle <= -45)
//	 Angle = -45;

// 
// nowState = false;
// if (Mouse_down)//按下
// {
//	 nowState = true;
//	 start=mousePos;
// }
//
// if (nowState == false && preState == true)//弹起
// {
//	// 弹力:F=k*x
//	// 弹力做功：w = 1/2 * k * x * x
//	// 能量守恒：v = sqrt(k*x*x/m)
//	 
//	 tempAngle = Angle;
//	 end=mousePos;
//	 float veclong = (end - start).length();
//	 xx = veclong;
//	 arrow_list.push_back(*arrow);
//	 arrow_v.push_back(sqrt(k*veclong*veclong/m));
//	 //arrow_v.push_back(k*veclong);
//	 arrow_vx.push_back(arrow_v.back()*cos(Angle*GL_PI / 180));
//	 arrow_vy.push_back(arrow_v.back()*sin(Angle*GL_PI / 180));
//	 _t.push_back(0.0);
//	 arrow_isOK.push_back(true);
// }
// preState = nowState;
// 
//	 for (size_t i = 0; i < arrow_list.size();i++)
//	 {
//		 if (arrow_isOK[i])
//		 {
//			 _t[i] += offsetTime;
//			 
//			 float dirX =arrow_vx[i] * _t[i] + 300;
//			 float dirY =arrow_vy[i] * _t[i] - 0.5*g* _t[i] * _t[i] + 300;

//			 arrow_list[i].setPosition(dirX,dirY);
//			
//			 float vy1 = abs(arrow_vy[i]-g*_t[i]);			//v0=vt-g*t;
//			 float angle =tempAngle +atan(vy1/arrow_vx[i])*180/GL_PI;

//			 arrow_list[i].setAngle(angle);
//			 arrow_list[i].draw();


//			 if (arrow_list[i].getRect().right+arrow_list[i].getPosition().x > target->getRect().left+target->getPosition().x &&
//				arrow_list[i].getRect().left + arrow_list[i].getPosition().x<target->getRect().right + target->getPosition().x&&
//				 arrow_list[i].getRect().bottom+arrow_list[i].getPosition().y>target->getRect().top + target->getPosition().y&&
//				 arrow_list[i].getRect().top + arrow_list[i].getPosition().y < target->getRect().bottom + target->getPosition().y)
//			 {target->setColor(255, 0, 0);
//			 score++;
//			// arrow_list[i].erase(arrow_list.begin() + i);
//			 }

//		 }

//		 /* if (arrow_list[i].getX() < 100 || arrow_list[i].getX() > 500)
//		  {
//			  arrow_list.erase(arrow_list.begin()+i);
//		  }*/
//	 }
// 
//	 bow->setAngle(Angle);
//	 arrow->setAngle(bow->getAngle());
//	 arrow->draw();
//	 bow->draw();
//	 target->draw();


// stringstream strin;
// strin << time;
// glColor3f(1.0f, 0.0f, 0.0f);
// glRasterPos2f(10.0f, 20.0f);
// drawString(strin.str().c_str());


// glRasterPos2f(600.0f, 200.0f);
// drawString("score:");

// stringstream sc;
// sc << score;
// glRasterPos2f(650.0f,200.0f);
// drawString(sc.str().c_str());



/*static float time =0;
time+= updateTime()*2;
float ManS = 10 * time;
float V0=(600-10*10)/10;
float ArrowS=V0*time;
float F =0.5 *10* time*time;
float duibian = 650 - ManS;
float lingbian =20+F;
float Angle = atan(time*10/ V0)*180/GL_PI;*/
/*if (Mouse_down)
{ boo = true;}
if (boo == true)
{} arrow->setAngle(Angle);*/
// Man->draw();

/*if (!Mouse_down)
{
Gizmo::drawPoint(Vector2(mousePos.x,mousePos.y), sColor(1, 1, 1, 1));
Gizmo::drawPoint(Vector2(0, windows_height), sColor(1, 1, 1, 1));
time = updateTime();
}
if (Mouse_down)
{
F = 0.5 *g* time*time + mousePos.y;
float v = mousePos.x / sqrt(2 * (500 - mousePos.y) / g);
float y = windows_height;
aabb3[0].Set(100, 100,Vector2(mousePos.x, F));
aabb3[1].Set(50, 50, Vector2(v*time, windows_height - 50));

Gizmo::drawAABB(aabb3[0], sColor(1, 1, 1, 1));
Gizmo::drawAABB(aabb3[1], sColor(1, 1, 1, 1));

if (Collider::Intersects(aabb3[0], aabb3[1]))
{
Mouse_down = false;
return;
}
}*/


//float F = -0.5 *g* time*time + mousePos.y;
//GLLine di;

//di.Set(Vector2(0, windows_height - 50), Vector2(windows_width, windows_height - 50));
//Gizmo::drawArrowLine(di,sColor(0,1,0,1));
//if (!Mouse_down)
//{
//	Gizmo::drawPoint(Vector2(mousePos.x, mousePos.y), sColor(1, 1, 1, 1));
//	Gizmo::drawPoint(Vector2(0, windows_height), sColor(1, 1, 1, 1));
//	time = updateTime();
//}

//if (Mouse_down)
//{
//	float y = 100;
//	float v = mousePos.x/sqrt(2 * (mousePos.y-g) /g);
//	aabb3[0].Set(100, 100, Vector2(v*time, y));
//	aabb3[1].Set(50, 50, Vector2(mousePos.x, F));

//	Gizmo::drawAABB(aabb3[0], sColor(1, 1, 1, 1));
//	Gizmo::drawAABB(aabb3[1], sColor(1, 1, 1, 1));

//	if (Collider::Intersects(aabb3[0], aabb3[1]))
//	{
//		Mouse_down = false;
//		return;
//	}
//}





//射线旋转加AABB碰撞
/*GLRay ray;
static Vector2 polyPoint[999];
GLPolygon polyGon;
static int pointNum = 0;
static float angle = 0;
static Vector2 origin(windows_width / 2, windows_height / 2);
static Vector2 dir(2.0, 1.5);
ray.Set(origin, dir);
Gizmo::drawRay(ray, sColor(1, 1, 1, 1));

for (int i = 0; i < 3; i++)
{
if (Collider::Intersects(ray, aabb3[i], HitPoint))
{
Gizmo::drawAABB(aabb3[i], sColor(1, 0, 0, 0));
}
else {}
}

angle += 1;
dir.x = origin.x * cos(angle*GL_PI/180) - origin.y*sin(angle*GL_PI / 180);
dir.y = origin.x *sin(angle*GL_PI / 180) + origin.y*cos(angle*GL_PI / 180);
*/



//加载图片用矩阵旋转
//static float  sunA = 0;
//static float  earthA = 0;
//static float  moonA = 0;

//Matrix3 sunRotate;
//Matrix3::Rotate(sunRotate, sunA);
//Matrix3 sunTrans;
//Matrix3::Translate(sunTrans, 400, 300);		//matrix相乘命名规则:物_翻转和缩放和旋转和平移
//Matrix3 S_RAT = sunRotate*sunTrans;			//A:and   中文可用英文单词的首字母缩写 
//glLoadMatrixf(S_RAT.m);						//例如 太阳_旋转和平移：可以写成S_RAT
//Sun->DrawPicture(Vector2(0, 0));
//glRasterPos2f(0.0f, 0.0f);
//drawString("Sun");

//Matrix3 earthScale;
//Matrix3::Scale(earthScale, 0.6, 0.6, 0);
//Matrix3 earthRotate;
//Matrix3::Rotate(earthRotate, earthA);
//Matrix3 earthTrans;
//Matrix3::Translate(earthTrans, 150, 150);
//Matrix3 E_SARAT = earthScale*earthRotate;
//E_SARAT *= earthTrans;
//E_SARAT *= S_RAT;
//glLoadMatrixf(E_SARAT.m);
//earth->DrawPicture(Vector2(0, 0));

//glRasterPos2f(0.0f, 0.0f);
//drawString("Earth");

//Matrix3 moonScale;
//Matrix3::Scale(moonScale, 0.4, 0.4, 0);
//Matrix3 moonRotate;
//Matrix3::Rotate(moonRotate, moonA);
//Matrix3 moonTrans;
//Matrix3::Translate(moonTrans, 100, 100);
//Matrix3 M_SARAT = moonScale*moonRotate;
//M_SARAT *= moonTrans;
//M_SARAT *= E_SARAT;
//glLoadMatrixf(M_SARAT.m);
//moon->DrawPicture(Vector2(0, 0));
//drawString("Moon");
//sunA++;
//moonA++;
//earthA++;


//Matrix3 mat1;
//Matrix3 mat2;
//static Vector2 pos(0, 0);
//Matrix3::Rotate(mat1, sunA);			/*先旋转后平移*/

//Matrix3::Translate(mat2, 400, 300);
//Matrix3 mat3 =mat1*mat2;				//旋转矩阵*平移矩阵=得到了旋转和平移后的矩阵
//Vector2 newPos =mat3*pos;				//改变了两个点   （11 起点发生循转    2 中心点改变了
//sunA++;

//Gizmo::drawPoint(newPos, sColor(0, 1, 1, 1));
//Gizmo::drawLine(Vector2(400, 300), newPos, sColor(1, 1, 1, 1));

//glLoadMatrixf(mat3.m);                                                             
//moon->DrawPicture(Vector2(200,200));
//Sun->DrawPicture(Vector2(300,300));
/*
Matrix3 moon1;
Matrix3::Scale(moon1, 0.4, 0.4);
Matrix3 moon;
Matrix3::Rotate(moon, moonangle);
Matrix3 moonm;
Matrix3::Translate(moonm, 150, 150);
Matrix3 moon_mat = moon1*moon;
moon_mat *= moonm;
moon_mat *= earth_mat;
glLoadMatrixf(moon_mat.m);
pic3->draw(Vector2(0, 0));**/


/*======================画多边形所需=============================
//vector<Vector2> polygon; //多边形点的数组
//vector<shared_ptr<GLPolygon>>ps; //多边形数组
//vector<shared_ptr<Vector2>> ps_dir; //多边形dir
//vector<bool> ps_isIntersects; //多边形是否发生碰撞
//static bool isMouseDown = false; //鼠标是否按下
//static bool isOK = false; //图形创建是否成功
==============================================================*/
//画出多边形并且弹跳
//if (isMouseDown && !isOK)
//{
//	if (polygon.size() == 0 || polygon.back().x != Vector2(mousePos.x, mousePos.y).x
//		|| polygon.back().y != Vector2(mousePos.x, mousePos.y).y)
//	{
//		if (!(polygon.size() > 1 && mousePos.x >= polygon.front().x - 10 && mousePos.x <= polygon.front().x + 10 &&
//			mousePos.y >= polygon.front().y - 10 && mousePos.y <= polygon.front().y + 10))
//		{
//			polygon.push_back(Vector2(mousePos.x, mousePos.y));
//		}
//		else
//		{
//			添加这个点仅仅只是为了显示
//			polygon.push_back(polygon.front());

//			isOK = true; //当前多边形构造成功

//			Vector2 *vs = new Vector2[polygon.size() - 1]; //最后一个点不要

//														   注意下标。最后一个不包含
//			copy(polygon.begin(), polygon.begin() + polygon.size() - 1, vs); //拷贝

//																			 添加多边形到vector容器
//			ps.push_back(make_shared<GLPolygon>(vs, polygon.size() - 1)); //智能指针

//																		  创建多边形dir
//			int angle = rand() % 360;
//			int speed = rand() % 5 + 1;
//			ps_dir.push_back(make_shared<Vector2>(static_cast<float>(cos(3.141592654 / 180 * angle)*speed),
//				static_cast<float>(sin(3.141592654 / 180 * angle)*speed)));

//			设置是否发生了碰撞
//			ps_isIntersects.push_back(false);

//			delete[] vs; //释放

//			polygon.clear(); //多变形创建好，则清空该多变形的点数组
//		}
//	}
//}

//检查并设置多边形碰撞状态的标记
//for (size_t i = 0; i < ps.size(); ++i)
//{
//	for (size_t j = i + 1; j < ps.size(); ++j)
//	{
//		if (Collider::Intersects(*ps[i], *ps[j]))
//		{
//			ps_isIntersects[i] = true;
//			ps_isIntersects[j] = true;
//		}
//	}
//}

//显示多边形S
//for (size_t i = 0; i < ps.size(); ++i)
//{
//	if (ps_isIntersects[i])
//		Gizmo::drawGLPolygon(*ps[i], sColor(1, 0, 0, 1)); //发生了碰撞
//	else
//		Gizmo::drawGLPolygon(*ps[i], sColor(1, 1, 1, 1)); //未发生碰撞
//}

//恢复多边形碰撞标记
//for (size_t i = 0; i < ps_isIntersects.size(); ++i)
//	ps_isIntersects[i] = false;

//移动
//for (size_t i = 0; i < ps.size(); ++i)
//{
//	auto &the_polygon = *ps[i];
//	for (int j = 0; j < the_polygon.m_lineNum; ++j)
//	{
//		the_polygon.m_line[j].Set(the_polygon.m_line[j].m_vcOrig + *(ps_dir[i]),
//			the_polygon.m_line[j].getEnd() + *(ps_dir[i]));
//	}

//	虚拟的两个角
//	the_polygon.m_vcMin += *(ps_dir[i]);
//	the_polygon.m_vcMax += *(ps_dir[i]);

//	多边形与边界碰撞
//	if (the_polygon.m_vcMin.x < 0)
//		(ps_dir[i])->x *= -1;

//	if (the_polygon.m_vcMax.x > 800)
//		(ps_dir[i])->x *= -1;

//	if (the_polygon.m_vcMin.y < 0)
//		(ps_dir[i])->y *= -1;

//	if (the_polygon.m_vcMax.y > 600)
//		(ps_dir[i])->y *= -1;
//}

//显示画多边形的过程
//for (size_t i = 0; i < polygon.size(); ++i)
//{
//	if (polygon.size() == 1)
//		Gizmo::drawPoint(polygon[i], sColor(1, 1, 1, 1));
//	else if (i != polygon.size() - 1)
//		Gizmo::drawLine(GLLine(polygon[i], polygon[(i + 1) % polygon.size()]), sColor(1, 1, 1, 1));

//	Gizmo::drawLine(GLLine(polygon.back(), Vector2(mousePos.x, mousePos.y)), sColor(1, 1, 1, 1));
//}

//画图形时，最后一个点显示红色
//if (polygon.size() > 1 && mousePos.x >= polygon.front().x - 10 && mousePos.x <= polygon.front().x + 10 &&
//	mousePos.y >= polygon.front().y - 10 && mousePos.y <= polygon.front().y + 10)
//{
//	Gizmo::drawPoint(polygon.front(), sColor(1, 0, 0, 1));
//}

//调试
//glColor3f(1.0f, 1.0f, 1.0f);
//glRasterPos2f(0.0f, 10.0f);

//stringstream ss;
//ss << polygon.size();
//drawString(("current polygon point size:" + ss.str()).c_str());


//glColor3f(1.0f, 1.0f, 1.0f);
//glRasterPos2f(0.0f, 30.0f);

//stringstream sss;
//sss << ps.size();
//drawString(("current polygon size:" + sss.str()).c_str());







//用鼠标点画多边形错误代码
////if (Mouse_down&&!Mouse_up)
////{
////	Mouse_down = false;
////	pointNum++;
////	poly_Point.push_back(new Vector2(mousePos.x, mousePos.y));
////	polyPoint[pointNum] =(mousePos);
////}

////if (paint_over)
////{
////	Vector2 *temp = new Vector2[pointNum];
////	/*for (auto iter = poly_Point.begin(); iter != poly_Point.end(); iter++)
////	{
////		static Vector2*temp = new Vector2[pointNum];
////		temp[]
////		polyGon.Set(temp, pointNum);
////		pointNum = 0;
////	}*/
////	for (int i = 0; i < pointNum; i++)
////	{
////		temp[i] = polyPoint[i];	
////		//temp[pointNum] = polyPoint[0];
////	}
////	polyGon.Set(temp, pointNum);
////}
////Gizmo::drawGLPolygon(polyGon, sColor(1, 1, 1, 1));




//******************************************************************************************
//2017.2.10号存入
/*
static bool isMeet = false;
static int add=0;
Vector2 box[4] =
{
Vector2(50,100),
Vector2(50,450),
Vector2(600,450),
Vector2(600,100)
};

static float dir=5;
GLPolygon poly;
poly.Set(box, 4);
Gizmo::drawGLPolygon(poly, sColor(1, 1, 1, 1));
if (++add % 20 == 0)//压入圆
{
Circle_list.push_back(new GLCircle(Vector2(rand() % windows_width, 0), 50));
speed.push_back(dir);

}
//用叉乘计算当前圆心点的是否在某一条线的上面或下面
for (auto iter = Circle_list.begin(); iter != Circle_list.end(); iter++)
{
if (!isMeet)
{
Vector2 UP = Vector2((**iter).center.x, (**iter).center.y) - Vector2(box[2].x, box[2].y);
Vector2 EUP = Vector2(box[3].x, box[3].y) - Vector2(box[2].x, box[2].y);
if (UP.Cross(EUP) > 0)
{
(*iter)->center.y += 5;
Gizmo::drawCirle((**iter), sColor(1, 1, 1, 1));
}
else
{
(*iter)->center.y += 1;
Gizmo::drawCirle((**iter), sColor(1, 1, 1, 1));
}
}

if (isMeet)
{
Vector2 UP = Vector2((**iter).center.x, (**iter).center.y) - Vector2(box[2].x, box[2].y);
Vector2 EUP = Vector2(box[3].x, box[3].y) - Vector2(box[0].x, box[0].y);
if (UP.Cross(EUP) < 0)
{
(*iter)->center.y += 5;
Gizmo::drawCirle((**iter), sColor(1, 1, 1, 1));
}
else
{
(*iter)->center.y += 1;
Gizmo::drawCirle((**iter), sColor(1, 1, 1, 1));
}
}
if ((*iter)->center.y >= 600)
{
Circle_list.erase(iter++);
}
}




//static float angle = 0;
//static GLLine arrowline;
////向量的碰撞和反弹效果
////向量的偏移计算
//if (Mouse_down)
//{
//	if (Collider::Intersects(mousePos, lines, 6) == true)
//	{
//		for (int i = 0;i < 6;i++)
//		{
//			lines[i].m_vcOrig += mousePos-oldMousePos;
//		}
//		oldMousePos = mousePos;
//	}

//	else { arrowline.m_vcOrig += arrowline.m_vcDir * 2; }//让这个线段的起点进行偏移

//	for (int i = 0; i < 6; i++)
//	{
//		if (Collider::Intersects(arrowline, lines[i], HitPoint) == false)
//		{
//			Gizmo::drawArrowLine(lines[i], sColor(1, 0.5, 0.3, 1));
//		}

//		else
//		{
//			isZhuan = true;
//			Gizmo::drawArrowLine(lines[i], sColor(0, 1, 0, 1));
//			Gizmo::drawArrowLine(arrowline, sColor(0, 1, 0, 1));
//			Gizmo::drawPoint(HitPoint, sColor(1, 0, 0, 1));
//			if (isZhuan)
//			{
//				Vector2 vec1 = (arrowline.m_vcDir*arrowline.m_len).projection(lines[i].m_vcDir.ortho());
//				Vector2 vec2 = (arrowline.m_vcDir*arrowline.m_len - vec1) * 2 - arrowline.m_vcDir*arrowline.m_len;
//				arrowline.m_vcDir = vec2.Normalize();
//				arrowline.m_vcOrig = HitPoint;
//				isZhuan = false;
//			}
//		}
//	}
//}

//if (!Mouse_down)
//{
//	arrowline.Set(mousePos, Vector2(mousePos.x - 10, mousePos.y - 30));
//	for (int i = 0; i < 6; i++)
//	{
//		if (Collider::Intersects(arrowline, lines[i], HitPoint) == false)
//		{
//			Gizmo::drawArrowLine(lines[i], sColor(1, 0.5, 0.3, 1));
//		}
//		else
//		{
//			Gizmo::drawArrowLine(lines[i], sColor(0, 1, 0, 1));
//			Gizmo::drawPoint(HitPoint, sColor(1, 0, 0, 1));
//		}
//	}
//}
*/


////向量跟踪
//Vector2 player(mousePos);
//static Vector2 Enemy(600, 600);
//Vector2 dir(player - Enemy);
//dir.normalize();
//Enemy += dir * 5;
//Gizmo::drawPoint(player, sColor(1, 1, 0, 1));
//Gizmo::drawPoint(Vector2(Enemy.x, Enemy.y), sColor(1, 0, 0, 1));
//Gizmo::drawArrowLine(arrowline, sColor(1, 1, 1, 1));


/*	static float angle = 0;
angle += 30;
Vector2 initstartPoint(0, 0);
Vector2 initendPoint(0, -100);
Vector2 startPoint = initstartPoint + Vector2(mouse_x, mouse_y);
Vector2 endPoint;
endPoint.x = initendPoint.x*cos(angle * GL_PI / 180) - initendPoint.y*sin(angle * GL_PI / 180) + mouse_x;
endPoint.y = initendPoint.x*sin(angle * GL_PI / 180) + initendPoint.y*cos(angle * GL_PI / 180) + mouse_y;
Gizmo::drawArrowLine(startPoint, endPoint, sColor(1, 0, 0, 0));

Vector2 initstartPoint2(0, 0);
Vector2 initendPoint2(0, -150);
Vector2 startPoint2 = initstartPoint2 + Vector2(mouse_x, mouse_y);
Vector2 endPoint2;
endPoint2.x = initendPoint2.x*cos(angle * GL_PI / 180) - initendPoint2.y*sin(angle * GL_PI / 180) + mouse_x;
endPoint2.y = initendPoint2.x*sin(angle * GL_PI / 180) + initendPoint2.y*cos(angle * GL_PI / 180) + mouse_y;
Gizmo::drawPoint(endPoint2, sColor(0, 1, 0, 0));

Vector2 initstartPoint3(0, 0);
Vector2 initendPoint3(100, -100);
Vector2 startPoint3 = initstartPoint3 + Vector2(endPoint.x, endPoint.y);
Vector2 endPoint3;
endPoint3.x = initendPoint3.x*cos(angle * GL_PI / 180) - initendPoint3.y*sin(angle * GL_PI / 180) + mouse_x;
endPoint3.y = initendPoint3.x*sin(angle * GL_PI / 180) + initendPoint3.y*cos(angle * GL_PI / 180) + mouse_y;
Gizmo::drawArrowLine(startPoint3, endPoint3, sColor(0, 0, 1, 0));*/
//==================================================================
//线段和圆碰撞测试代码；
/*Vector2 hitPoint;
GLLine line;
GLCircle cir_a;
GLCircle cir_b;
cir_a.Set(Vector2(260, 150), 100);
cir_b.Set(Vector2(100, 100), 100);
line.Set(Vector2(100,200), Vector2(300,100));
if (Collider::Intersects(cir_a, cir_b))
{
Gizmo::drawCirle(cir_a, sColor(1, 0, 0, 1));
Gizmo::drawCirle(cir_b, sColor(0,1,0, 1));
}
else
{
Gizmo::drawCirle(cir_a, sColor(1, 1,1, 1));
Gizmo::drawCirle(cir_b, sColor(1, 1, 1, 1));
}

if (Collider::Intersects(line, cir_a, hitPoint))
{
Gizmo::drawLine(line, sColor(0, 0, 1, 1));
}
else
{
Gizmo::drawLine(line, sColor(1, 1, 1, 1));
}*/



//测试代码
/*GLPolygon poly;
GLCircle circle;
circle.Set(Vector2(400, 300), 50);
Gizmo::drawCirle(circle,sColor(1,1,1,1));

Vector2 vec[3] =
{
Vector2(100,100),
Vector2(50,50),
Vector2(150,50)
};
poly.Set(vec, 3);
Gizmo::drawGLPolygon(poly, sColor(1, 1, 1, 1));


GLLine lines[3] =
{
GLLine(Vector2(200,200),Vector2(150,250)),
GLLine(Vector2(150,250),Vector2(250,250)),
GLLine(Vector2(250,250),Vector2(200,200))
};
poly.Set(lines, 3);
Gizmo::drawGLPolygon(poly, sColor(1, 1, 1, 1));*/


//if (dir.length2q() < 25)
//{
//	Gizmo::drawPoint(player, sColor(1, 1, 1, 1));
//}

//画坐标轴和三角函数曲线图
//========================================================================================================
/*Giz->drawArrowLine(Vector2(0.0,windows_height/2), Vector2(windows_width,windows_height/2),sColor(1,1,1,1));
Giz->drawArrowLine(Vector2(windows_width/2, windows_height), Vector2(windows_width/2,0.0), sColor(1,1,1,1));

for (int i = -360; i < 360; i++)
{
x =sin(GL_PI / 180 * i);
y = sin(GL_PI / 180 * (i+1));
Giz->drawLine(Vector2(i+ windows_width / 2, x*100*(-1)+windows_height/2),
Vector2(i+1+windows_width / 2, y * 100 * (-1) + windows_height / 2), sColor(1, 0, 0, 1));

x = cos(GL_PI / 180 * i);
y = cos(GL_PI / 180 * (i + 1));
Giz->drawLine(Vector2(i + windows_width / 2, x * 100 * (-1) + windows_height / 2),
Vector2(i + 1 + windows_width / 2, y * 100 * (-1) + windows_height / 2), sColor(0, 1, 0, 1));

x = tan(GL_PI / 180 * i);
y = tan(GL_PI / 180 * (i + 1));
Giz->drawLine(Vector2(i + windows_width / 2, x * 100 * (-1) + windows_height / 2),
Vector2(i + 1 + windows_width / 2, y * 100 * (-1) + windows_height / 2), sColor(0, 0, 1, 1));
}*/
//========================================================================================================



//================================================================================
//平台类.h文件废弃对象

//GLfloat		x_rotate;								// X 旋转量
//GLfloat		y_rotate;								// Y 旋转量
//GLfloat		z_rotate;								// Z 旋转量
//GLuint		texture[99];								// 存储一个纹理
//GLuint		box[99];
//static float zuo;
//static float you;
//float line = 2.0;
//static float HowBig;
//static bool isPause;
//================================================================================





//==================================================================================
//平台类cpp废弃
//CPicture *picture;
//CPicture *picture2;
//case WM_KEYDOWN:
//{
//	switch (wParam)
//	{
//	case VK_LEFT:
//		zuo -= 0.05; break;
//
//	case VK_RIGHT:
//		zuo += 0.05; break;
//
//	case VK_UP:
//		you += 0.05; break;
//
//	case VK_DOWN:
//		you -= 0.05; break;
//	}
//
//}break;

//
//case WM_MOUSEWHEEL:
//	//LOWORD：取出无符号长整形的低16位
//	//HIWORD：取出无符号长整形的高16位
//	//WPARAM:word类型，    最早是16位通常用来存储小段信息  现在类型:unsigned int
//	//LPARAM:long int类型  通常用于存储消息所需的对象      现在类型:long int
//{
//	int mDate = HIWORD(wParam);
//
//	if (mDate == 120)//鼠标滚轮上
//	{
//		HowBig += 0.1; break;
//	}
//
//	if (mDate == 65416)//鼠标滚轮下
//	{
//		HowBig -= 0.1; break;
//	}
//}break;

//picture = new CPicture("木板.bmp");
//picture2 = new CPicture("blue.bmp");
//==================================================================================




//=================================================================================
//贴图立体的旋转1.
//glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);// 清除屏幕和深度缓存
//glLoadIdentity();	//改变视图矩阵在原点
//glTranslatef(-2.5f, 0.0f, -10.0f);					//移动模型
//glRotatef(x_rotate, 1.0f, 0.0f, 0.0f);				// 绕X轴旋转
//glRotatef(y_rotate, 0.0f, 1.0f, 0.0f);				// 绕Y轴旋转
//glRotatef(z_rotate, 0.0f, 0.0f, 1.0f);				// 绕Z轴旋转
//picture->LoadBMP();
//picture->DrawPicture();

//贴图立体的旋转2.
//glLoadIdentity();	//改变视图矩阵在原点
//glTranslatef(2.5f, 0.0f, -10.0f);					//移动模型
//glRotatef(x_rotate, 1.0f, 0.0f, 0.0f);				// 绕X轴旋转
//glRotatef(y_rotate, 0.0f, 1.0f, 0.0f);				// 绕Y轴旋转
//glRotatef(z_rotate, 0.0f, 0.0f, 1.0f);				// 绕Z轴旋转
//picture2->LoadBMP();
//picture2->DrawPicture();

//x_rotate += 0.5;
//y_rotate += 0.5;
//z_rotate += 0.5;

//==================================================================================





//几何体旋转============================================================
//glTranslatef(-2.2f, 1.6f, HowBig);
//glRotatef(x_rotate, 1.0f, 0.0f, 0.0f);				// 绕X轴旋转
//glRotatef(y_rotate, 0.0f, 1.0f, 0.0f);				// 绕Y轴旋转
//glRotatef(z_rotate, 0.0f, 0.0f, 1.0f);				// 绕Z轴旋转

//glBegin(GL_TRIANGLE_STRIP);
//glColor3f(1, 0, 0);
//glVertex3f(0.5, -0.5, 0.5f);
//glVertex3f(0.5f, 0.5f, 0.5f);
//glVertex3f(-0.5f, -0.5f, 0.5f);
//glVertex3f(-0.5f, 0.5f, 0.5f);

//glColor3f(0, 1, 0);
//glVertex3f(-0.5, -0.5f, -0.5f);
//glVertex3f(-0.5, 0.5f, -0.5f);

//glColor3f(0, 0, 1);
//glVertex3f(0.5, -0.5f, -0.5f);
//glVertex3f(0.5, 0.5f, -0.5f);

//glColor3f(1, 1, 0);
//glVertex3f(0.5, -0.5f, 0.5f);
//glVertex3f(0.5, 0.5f, 0.5f);

//glEnd();

//glBegin(GL_TRIANGLE_STRIP);
//glColor3f(0.5f, 0.6f, 0.7f);
//glVertex3f(0.5f, 0.5f, 0.5f);
//glVertex3f(0.5f, 0.5f, -0.5f);
//glVertex3f(-0.5f, 0.5f, 0.5f);
//glVertex3f(-0.5f, 0.5f, -0.5f);
//glEnd();


//glBegin(GL_TRIANGLE_STRIP);
//glColor3f(1.0f, 1.0f, 0.8f);
//glVertex3f(0.5f, -0.5f, -0.5f);
//glVertex3f(0.5f, -0.5f, 0.5f);
//glVertex3f(-0.5f, -0.5f, -0.5f);
//glVertex3f(-0.5f, -0.5f, 0.5f);
//glEnd();


//glLoadIdentity();
//glTranslatef(2.2f, 1.6f, HowBig);
//glRotatef(x_rotate, 1.0f, 0.0f, 0.0f);				// 绕X轴旋转
//glRotatef(y_rotate, 0.0f, 1.0f, 0.0f);				// 绕Y轴旋转
//glRotatef(z_rotate, 0.0f, 0.0f, 1.0f);				// 绕Z轴旋转

////画菱形
//glBegin(GL_TRIANGLES);
////前面
//glColor3f(1.0f, 0.0f, 0.0f);
//glVertex3f(-0.25f, 0.0f, 0.25f);
//glVertex3f(0.25f, 0.0f, 0.25f);
//glVertex3f(0.0f, 0.5f, 0.0f);

//glColor3f(0.5f, 0.5f, 0.5f);
//glVertex3f(0.25f, 0.0f, 0.25f);
//glVertex3f(-0.25f, 0.0f, 0.25f);
//glVertex3f(0.0f, -0.5f, 0.0f);

////左面
//glColor3f(0.0f, 1.0f, 0.0f);
//glVertex3f(-0.25f, 0.0f, -0.25f);
//glVertex3f(-0.25f, 0.0f, 0.25f);
//glVertex3f(0.0f, 0.5f, 0.0f);

//glColor3f(0.0f, 1.0f, 1.0f);
//glVertex3f(-0.25f, 0.0f, 0.25f);
//glVertex3f(-0.25f, 0.0f, -0.25f);
//glVertex3f(0.0f, -0.5f, 0.0f);


////后面
//glColor3f(0.0f, 0.0f, 1.0f);
//glVertex3f(0.25f, 0.0f, -0.25f);
//glVertex3f(-0.25f, 0.0f, -0.25f);
//glVertex3f(0.0f, 0.5f, 0.0f);

//glColor3f(0.5f, 8.0f, 0.0f);
//glVertex3f(-0.25f, 0.0f, -0.25f);
//glVertex3f(0.25f, 0.0f, -0.25f);
//glVertex3f(0.0f, -0.5f, 0.0f);


////右面
//glColor3f(0.0f, 0.8f, 1.0f);
//glVertex3f(0.25f, 0.0f, 0.25f);
//glVertex3f(0.25f, 0.0f, -0.25f);
//glVertex3f(0.0f, 0.5f, 0.0f);

//glColor3f(1.0f, 0.0f, 0.0f);
//glVertex3f(0.25f, 0.0f, -0.25f);
//glVertex3f(0.25f, 0.0f, 0.25f);
//glVertex3f(0.0f, -0.5f, 0.0f);

//glEnd();

//x_rotate += 0.5;
//y_rotate += 0.5;
//z_rotate += 0.5;
//===========================================================================

/*for (float i = 0.0; i < line; i += 0.1)
{
for (float j = 0.0; j < line; j += 0.1)
{
glBegin(GL_TRIANGLE_STRIP);
glVertex3f(i + 0.1, j, 0.0f);
glVertex3f(i, j, 0.0f);
glVertex3f(i + 0.1, j + 0.1, 0.0f);
glVertex3f(i, j + 0.1, 0.0f);
glEnd();
}
}*/

//
//glTranslatef(0.0f, 0.0f, HowBig);				// 移入屏幕 5 个单位
//glRotatef(x_rotate, 1.0f, 0.0f, 0.0f);						// 绕X轴旋转
//glRotatef(y_rotate, 0.0f, 1.0f, 0.0f);						// 绕Y轴旋转
//glRotatef(z_rotate, 0.0f, 0.0f, 1.0f);						// 绕Z轴旋转

//glBindTexture(GL_TEXTURE_2D, texture[0]);				// 选择纹理前面
//glBegin(GL_QUADS);
//glColor3f(1.0, 0.5, 1.0f);
//glTexCoord2f(0.0f, 0.0f); glVertex3f(-1.0f, -1.0f, 1.0f);	// 纹理和四边形的左下
//glTexCoord2f(1.0f, 0.0f); glVertex3f(1.0f, -1.0f, 1.0f);	// 纹理和四边形的右下
//glTexCoord2f(1.0f, 1.0f); glVertex3f(1.0f, 1.0f, 1.0f);		// 纹理和四边形的右上
//glTexCoord2f(0.0f, 1.0f); glVertex3f(-1.0f, 1.0f, 1.0f);	// 纹理和四边形的左上
//															// 后面
//glTexCoord2f(1.0f, 0.0f); glVertex3f(-1.0f, -1.0f, -1.0f);	// 纹理和四边形的右下
//glTexCoord2f(1.0f, 1.0f); glVertex3f(-1.0f, 1.0f, -1.0f);	// 纹理和四边形的右上
//glTexCoord2f(0.0f, 1.0f); glVertex3f(1.0f, 1.0f, -1.0f);	// 纹理和四边形的左上
//glTexCoord2f(0.0f, 0.0f); glVertex3f(1.0f, -1.0f, -1.0f);	// 纹理和四边形的左下
//															// 顶面
//glTexCoord2f(0.0f, 1.0f); glVertex3f(-1.0f, 1.0f, -1.0f);	// 纹理和四边形的左上
//glTexCoord2f(0.0f, 0.0f); glVertex3f(-1.0f, 1.0f, 1.0f);	// 纹理和四边形的左下
//glTexCoord2f(1.0f, 0.0f); glVertex3f(1.0f, 1.0f, 1.0f);		// 纹理和四边形的右下
//glTexCoord2f(1.0f, 1.0f); glVertex3f(1.0f, 1.0f, -1.0f);	// 纹理和四边形的右上
//															// 底面
//glTexCoord2f(1.0f, 1.0f); glVertex3f(-1.0f, -1.0f, -1.0f);	// 纹理和四边形的右上
//glTexCoord2f(0.0f, 1.0f); glVertex3f(1.0f, -1.0f, -1.0f);	// 纹理和四边形的左上
//glTexCoord2f(0.0f, 0.0f); glVertex3f(1.0f, -1.0f, 1.0f);	// 纹理和四边形的左下
//glTexCoord2f(1.0f, 0.0f); glVertex3f(-1.0f, -1.0f, 1.0f);	// 纹理和四边形的右下
//															// 右面
//glTexCoord2f(1.0f, 0.0f); glVertex3f(1.0f, -1.0f, -1.0f);	// 纹理和四边形的右下
//glTexCoord2f(1.0f, 1.0f); glVertex3f(1.0f, 1.0f, -1.0f);	// 纹理和四边形的右上
//glTexCoord2f(0.0f, 1.0f); glVertex3f(1.0f, 1.0f, 1.0f);		// 纹理和四边形的左上
//glTexCoord2f(0.0f, 0.0f); glVertex3f(1.0f, -1.0f, 1.0f);	// 纹理和四边形的左下
//															// 左面
//glTexCoord2f(0.0f, 0.0f); glVertex3f(-1.0f, -1.0f, -1.0f);	// 纹理和四边形的左下
//glTexCoord2f(1.0f, 0.0f); glVertex3f(-1.0f, -1.0f, 1.0f);	// 纹理和四边形的右下
//glTexCoord2f(1.0f, 1.0f); glVertex3f(-1.0f, 1.0f, 1.0f);	// 纹理和四边形的右上
//glTexCoord2f(0.0f, 1.0f); glVertex3f(-1.0f, 1.0f, -1.0f);	// 纹理和四边形的左上
//glEnd();

//x_rotate += 0.3f;								// X 轴旋转
//y_rotate += 0.2f;								// Y 轴旋转
//z_rotate += 0.4f;								// Z 轴旋转
//return ;										// 继续运行


//注意所有的面－三角形都是逆时针次序绘制的

//glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);// 清除屏幕和深度缓存
//glLoadIdentity();
//
//glTranslatef(-1.5f, 0.0f, -8.0f);				// 左移 1.5 单位，并移入屏幕 6.0
//glRotatef(rtri,0.0f, 1.0f, 0.0f);
//glBegin(GL_TRIANGLES);						

//glColor3f(1.0f, 1.0f, 0.0f);			// 黄色
//glVertex3f(0.0f, 1.0f, 0.0f);			// 三角形的上顶点 (前侧面)
//glColor3f(0.0f, 1.0f, 0.0f);			// 绿色
//glVertex3f(-1.0f, -1.0f, 1.0f);			// 三角形的左下顶点 (前侧面)
//glColor3f(0.0f, 0.0f, 1.0f);			// 蓝色
//glVertex3f(1.0f, -1.0f, 1.0f);			// 三角形的右下顶点 (前侧面)

//glColor3f(1.0f, 0.0f, 0.0f);			// 红色
//glVertex3f(0.0f, 1.0f, 0.0f);			// 三角形的上顶点 (右侧面)
//glColor3f(0.0f, 0.0f, 1.0f);			// 蓝色
//glVertex3f(1.0f, -1.0f, 1.0f);			// 三角形的左下顶点 (右侧面)
//glColor3f(0.0f, 1.0f, 0.0f);			// 绿色
//glVertex3f(1.0f, -1.0f, -1.0f);			// 三角形的右下顶点 (右侧面)

//glColor3f(1.0f, 0.0f, 0.0f);			// 红色
//glVertex3f(0.0f, 1.0f, 0.0f);			// 三角形的上顶点 (后侧面)
//glColor3f(0.0f, 1.0f, 0.0f);			// 绿色
//glVertex3f(1.0f, -1.0f, -1.0f);			// 三角形的左下顶点 (后侧面)
//glColor3f(0.0f, 0.0f, 1.0f);			// 蓝色
//glVertex3f(-1.0f, -1.0f, -1.0f);			// 三角形的右下顶点 (后侧面)

//glColor3f(1.0f, 0.0f, 0.0f);			// 红色
//glVertex3f(0.0f, 1.0f, 0.0f);			// 三角形的上顶点 (左侧面)
//glColor3f(0.0f, 0.0f, 1.0f);			// 蓝色
//glVertex3f(-1.0f, -1.0f, -1.0f);			// 三角形的左下顶点 (左侧面)
//glColor3f(0.0f, 1.0f, 0.0f);			// 绿色
//glVertex3f(-1.0f, -1.0f, 1.0f);			// 三角形的右下顶点 (左侧面)

//glEnd();								// 绘制结束

//
//glLoadIdentity();
//glTranslatef(1.5f, 0.0f, -8.0f);				// 先右移再移入屏幕
//glRotatef(rquad, 1.0f,1.0f, 1.0f);			// 在XYZ轴上旋转立方体
//glBegin(GL_QUADS);					// 开始绘制立方体

//glColor3f(0.0f, 1.0f, 0.0f);			// 颜色改为蓝色
//glVertex3f(1.0f, 1.0f, -1.0f);			// 四边形的右上顶点 (顶面)
//glVertex3f(-1.0f, 1.0f, -1.0f);			// 四边形的左上顶点 (顶面)
//glVertex3f(-1.0f, 1.0f, 1.0f);			// 四边形的左下顶点 (顶面)
//glVertex3f(1.0f, 1.0f, 1.0f);			// 四边形的右下顶点 (顶面)

//glColor3f(1.0f, 0.5f, 0.0f);			// 颜色改成橙色
//glVertex3f(1.0f, -1.0f, 1.0f);			// 四边形的右上顶点(底面)
//glVertex3f(-1.0f, -1.0f, 1.0f);			// 四边形的左上顶点(底面)
//glVertex3f(-1.0f, -1.0f, -1.0f);			// 四边形的左下顶点(底面)
//glVertex3f(1.0f, -1.0f, -1.0f);			// 四边形的右下顶点(底面)

//glColor3f(1.0f, 1.0f, 0.5f);			// 颜色改成红色
//glVertex3f(1.0f, 1.0f, 1.0f);			// 四边形的右上顶点(前面)
//glVertex3f(-1.0f, 1.0f, 1.0f);			// 四边形的左上顶点(前面)
//glVertex3f(-1.0f, -1.0f, 1.0f);			// 四边形的左下顶点(前面)
//glVertex3f(1.0f, -1.0f, 1.0f);			// 四边形的右下顶点(前面)

//glColor3f(1.0f, 1.0f, 0.0f);			// 颜色改成黄色
//glVertex3f(1.0f, -1.0f, -1.0f);			// 四边形的右上顶点(后面)
//glVertex3f(-1.0f, -1.0f, -1.0f);			// 四边形的左上顶点(后面)
//glVertex3f(-1.0f, 1.0f, -1.0f);			// 四边形的左下顶点(后面)
//glVertex3f(1.0f, 1.0f, -1.0f);			// 四边形的右下顶点(后面)

//glColor3f(0.0f, 0.0f, 1.0f);			// 颜色改成蓝色
//glVertex3f(-1.0f, 1.0f, 1.0f);			// 四边形的右上顶点(左面)
//glVertex3f(-1.0f, 1.0f, -1.0f);			// 四边形的左上顶点(左面)
//glVertex3f(-1.0f, -1.0f, -1.0f);			// 四边形的左下顶点(左面)
//glVertex3f(-1.0f, -1.0f, 1.0f);			// 四边形的右下顶点(左面)

//glColor3f(1.0f, 0.0f, 1.0f);			// 颜色改成紫罗兰色
//glVertex3f(1.0f, 1.0f, -1.0f);			// 四边形的右上顶点(右面)
//glVertex3f(1.0f, 1.0f, 1.0f);			// 四边形的左上顶点(右面)
//glVertex3f(1.0f, -1.0f, 1.0f);			// 四边形的左下顶点(右面)
//glVertex3f(1.0f, -1.0f, -1.0f);			// 四边形的右下顶点(右面)
//glEnd();						// 立方体绘制结束

#include "Engine.h"


namespace U3D
{
	CScene::CScene()
	{
		setAnchor(0.5f,0.5f,0.5f);
		CTextureManager::getInstance()->resetRef();
	}

	void CScene::_update()
	{
		CobjectManage::_update();
		update(); //多态
	}

	void CScene::_draw(float deltaTime)
	{
		if (visible == false)
			return;

		//计算从局部到全局的转换矩阵
		Matrix3D scaleMatrix;
		Matrix3D rotateMatrix;
		Matrix3D transMatrix;
		Matrix3D offsetMatrix;//偏移矩阵

		float win_wid = CPlateForm::getInstance()->Get_win_width();
		float win_hei = CPlateForm::getInstance()->Get_win_height();

		offsetMatrix.Translate(anchor.x,anchor.y,anchor.z);
		scaleMatrix.Scale(scale.x, scale.y,scale.z);//放缩
		if (flip == true)//水平翻转
			scaleMatrix._11 *= -1;

		Matrix3D tempx, tempy;
		tempy.YRotate(angle.y);//旋转
		tempx.XRotate(angle.x);//旋转
		rotateMatrix.ZRotate(angle.z);//旋转
		rotateMatrix = tempy*tempx*rotateMatrix;

		transMatrix.Translate(pos.x, pos.y, pos.z);//平移
		local_matrix = scaleMatrix*rotateMatrix*transMatrix;
		world_matrix = offsetMatrix*local_matrix;
		world_color = local_color;

		CobjectManage::_draw(deltaTime);//绘制场景元素
	}

	void CScene::_drawDebug()
	{
		CobjectManage::_drawDebug();
		CUI_Manage::_draw();
	}

	void CScene::_draw2D()
	{
	}


	void CScene::_my2DMsgProc(HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam)
	{

	}

	void CScene::dataLoad(char *txtName)
	{
		txtName = CUser::getInstance()->D_SpecialChar(txtName);

		sprintf(UserFilePath, "Memory/User%s.txt", txtName);
		sprintf(EngineFielPath, "Memory/Engine%s.txt", txtName);

		FILE *Userfile = fopen(UserFilePath, "r");
		FILE *Enginefile = fopen(EngineFielPath, "r");
		if (Userfile == NULL&&Enginefile == NULL)		//没有的话就在工作目录创建一个文件
		{
			_mkdir("Memory");
		}
		else						//如果有的话就读取
		{
			fopen_s(&Userfile, UserFilePath, "r");
			if (Userfile != NULL)
			{
				auto Obj = objectList.begin();
				while (1)
				{
					int flag;
					char name[50];
					int   visible;
					Vector3D pos;
					Vector3D scale;
					Vector3D angle;
					sColor local_color;

					//可见,位置，缩放，角度，颜色
					//0,{100,100,100} {1,1,1},{0,40,0},{255,255,0,255}
					int f = fscanf_s(Userfile, "%d %s %d {%f,%f,%f} {%f,%f,%f} {%f,%f,%f} {%f,%f,%f %f}\n",  //把记事本里的都写到对象里面去

						&flag,
						&name, 50,
						&visible,
						&pos.x, &pos.y, &pos.z,
						&scale.x, &scale.y, &scale.z,
						&angle.x, &angle.y, &angle.z,
						&local_color.r, &local_color.g, &local_color.b, &local_color.a);

					if (f == -1)
						break;


					if (Obj != objectList.end())
					{
						//if (strcmp((*Obj)->getName(), name) == 0)
						{
							(*Obj)->flag = flag;
							strcpy((*Obj)->name, name);
							(*Obj)->visible = visible;
							(*Obj)->pos = pos;
							(*Obj)->scale = scale;
							(*Obj)->angle = angle;
							(*Obj)->local_color = local_color;
						}

						
						if (strcmp((*Obj)->name, "玩家") == 0)
							(*Obj)->setAngle(Vector3D(0, 0, 0));

						Obj++;
					}

					
						
					//else//__比现在链表里的对象还要多就创建对象压入链表
					//{
					//	if (!strcpy_s((*Obj)->getName(), 50, "Player"))
					//	{
					//		//objectList.push_back(new C);
					//	}
					//	else if (!strcpy_s(theClassName, 50, "Tree"))
					//	{
					//		objectList.push_back(new Tree);
					//	}
					//}

					//objectList.back()->visible = (visible == 1);
					//objectList.back()->pos = pos;
					//objectList.back()->scale = scale;
					//objectList.back()->angle = angle;
					//objectList.back()->world_color = color;
				}
			}

			fopen_s(&Enginefile, EngineFielPath, "r");
			if (Enginefile != NULL)
			{
				while (1)
				{
					int flag;
					char name[50];
					int   visible;
					Vector3D pos;
					Vector3D scale;
					Vector3D angle;
					sColor local_color;

					//可见,位置，缩放，角度，颜色
					//0,{100,100,100} {1,1,1},{0,40,0},{255,255,0,255}
					int f = fscanf_s(Enginefile, "%d %s %d {%f,%f,%f} {%f,%f,%f} {%f,%f,%f} {%f,%f,%f %f}\n",  //把记事本里的都写到对象里面去

						&flag,
						&name, 50,
						&visible,
						&pos.x, &pos.y, &pos.z,
						&scale.x, &scale.y, &scale.z,
						&angle.x, &angle.y, &angle.z,
						&local_color.r, &local_color.g, &local_color.b, &local_color.a);

					if (f == -1)
						break;

					if (strcmp(name, "天空盒") == 0)
					{
						CSkyBox *sky = new CSkyBox;
						sky->create(2800);
						sky->flag = flag;
						strcpy(sky->name, name);
						sky->visible = visible;
						sky->pos = pos;
						sky->scale = scale;
						sky->angle= angle;
						sky->local_color = local_color;
						addObjectToFront("天空盒", sky);
					}

					else if (strcmp(name, "地形") == 0)
					{
						CCTexture texTile[4] = { "res/地形资源/lowTile.bmp","res/地形资源/lowestTile.bmp","res/地形资源/HighTile.bmp","res/地形资源/highestTile.bmp" };
						CTerrain*m_Terrain = new CTerrain("res/terrain.bmp", 12288, 12288);
						m_Terrain->LoadTerrainTile(texTile, 4);
						m_Terrain->texGen();
						m_Terrain->flag = flag;
						strcpy(m_Terrain->name, name);
						m_Terrain->visible = visible;
						m_Terrain->pos = pos;
						m_Terrain->scale = scale;
						m_Terrain->angle= angle;
						m_Terrain->local_color = local_color;
						//m_Terrain->setParent(this);
						addObject("天空盒","地形", m_Terrain);
					}
					else if (strcmp(name, "水") == 0)
					{
						CWater*water = new CWater;
						water->setPosition(0, 40, 0);
						water->create(12288,12288, 128, 128, 0.5, 2.0f);
						water->flag = flag;
						strcpy(water->name, name);
						water->visible = visible;
						water->pos = pos;
						water->scale = scale;
						water->angle= angle;

						water->local_color = local_color;
						addObject("地形", "水", water);
					}

					else if (strcmp(name, "树1") == 0)
					{
						CPlant*tree = new CPlant("res/地形资源/tree1.png", 50, 100, 1);
						tree->setPosition(rand() %10000,110, rand() % 10000);
						tree->flag = flag;
						strcpy(tree->name, name);
						tree->visible = visible;
						tree->pos = pos;
						tree->scale = scale;
						tree->angle= angle;
						tree->local_color = local_color;
						addObject("水", "树1", tree);

					}

					else if (strcmp(name, "树2") == 0)
					{
						CPlant*tree = new CPlant("res/地形资源/tree2.png", 50, 100, 1);
						tree->setPosition(rand() % 10000,110, rand() % 10000);
						tree->flag = flag;
						strcpy(tree->name, name);
						tree->visible = visible;
						tree->pos = pos;
						tree->scale = scale;
						tree->angle= angle;
						tree->local_color = local_color;
						addObject("水", "树2", tree);
					}

					else if (strcmp(name, "树3") == 0)
					{
						CPlant*tree = new CPlant("res/地形资源/tree3.png", 50, 100, 1);
						tree->flag = flag;
						strcpy(tree->name, name);
						tree->visible = visible;
						tree->pos = pos;
						tree->scale = scale;
						tree->angle = angle;
						tree->local_color = local_color;
						addObject("水", "树3", tree);

					}

					else if (strcmp(name, "苹果树") == 0)
					{
						CModelTree*tree = new CModelTree("res/model/树/苹果树.obj");
						tree->setPosition(rand() % 10000, 110, rand() % 10000);
						tree->flag = flag;
						strcpy(tree->name, name);
						tree->visible = visible;
						tree->pos = pos;
						tree->scale = scale;
						tree->angle = angle;
						tree->local_color = local_color;
						addObject("水", "苹果树", tree);
					}
		
					else if (strcmp(name, "棕榈") == 0)
					{
						CModelTree*tree = new CModelTree("res/model/树/棕榈.obj");
						tree->flag = flag;
						strcpy(tree->name, name);
						tree->visible = visible;
						tree->pos = pos;
						tree->scale = scale;
						tree->angle=angle;
						tree->local_color = local_color;
						addObject("水", "棕榈", tree);
					}
				
					else if (strcmp(name, "榆树") == 0)
					{
						CModelTree*tree = new CModelTree("res/model/树/榆树.obj");
						tree->flag = flag;
						strcpy(tree->name, name);
						tree->visible = visible;
						tree->pos = pos;
						tree->scale = scale;
						tree->angle = angle;
						tree->local_color = local_color;
						addObject("水", "榆树", tree);
					}
				
					else if (strcmp(name, "松树") == 0)
					{
						CModelTree*tree = new CModelTree("res/model/树/松树.obj");
						tree->flag = flag;
						strcpy(tree->name, name);
						tree->visible = visible;
						tree->pos = pos;
						tree->scale = scale;
						tree->angle = angle;
						tree->local_color = local_color;
						addObject("水", "松树", tree);
					}
					else if (strcmp(name, "岩石")==0)
					{
						CBuild*build = new CBuild("res/model/建筑/shitou.obj");
						build->flag = flag;
						strcpy(build->name, name);
						build->visible = visible;
						build->pos = pos;
						build->scale = scale;
						build->angle = angle;
						build->local_color = local_color;
						addObject("水","岩石",build);
					}
				}
			}
		}

		//弹出:天空盒,地形,水
		m_totalObjects = objectList;
		for (auto iter =m_totalObjects.begin(); iter !=m_totalObjects.end();)
		{
			int deleteNum = 0;
			//if(CPlateForm::getInstance()->)
			if (strcmp((*iter)->getName(), "天空盒") == 0)
			{
				m_totalObjects.erase(iter++);
				++deleteNum;
			}
			else if (strcmp((*iter)->getName(), "地形") == 0)
			{
				m_totalObjects.erase(iter++);
				++deleteNum;
			}
			else if (strcmp((*iter)->getName(), "水") == 0)
			{
				m_totalObjects.erase(iter++);
				++deleteNum;
			}
			else 
				iter++;

			if (deleteNum == 3)
				break;
		}

		for (auto iter = m_totalObjects.begin(); iter != m_totalObjects.end(); iter++)
		{
			Vector3D xx = (*iter)->getPosition();
			(*iter)->aabbHit.m_vcCenter = (*iter)->getPosition();
			(*iter)->aabbHit.Set((*iter)->aabbHit.length, (*iter)->aabbHit.width, (*iter)->aabbHit.height, (*iter)->aabbHit.m_vcCenter);
		}

 		for (auto iter = m_totalObjects.begin(); iter != m_totalObjects.end(); iter++)
 		{
			(*iter)->CollisionDifference(); //第一次更新位置
		}

		m_TreeRoot = new QuadTree();
		m_TreeRoot->create(m_totalObjects, 3);

		if (Userfile != NULL)
			fclose(Userfile);   //最后关闭文件
		if (Enginefile != NULL)
			fclose(Enginefile);
	}
	

	void CScene::UserSaveData()
	{
		FILE *file = fopen(UserFilePath, "w");
		if (file == NULL)		//没有的话就在工作目录创建一个文件
		{
			MessageBox(CPlateForm::getInstance()->getHwnd(), L"存入失败,请检查路径是否正确", L"失败", NULL);
			return;
		}

		for (auto iter = objectList.begin(); iter != objectList.end(); iter++)
		{
			char temp[255];
			Cobject *obj = *iter;
			if (obj->getFlag() ==0)
			{
				sprintf_s(temp, 255,"%d %s %d {%f,%f,%f} {%f,%f,%f} {%f,%f,%f} {%f,%f,%f %f}\n",
					
					obj->getFlag(),
					obj->getName(),
					obj->isVisible(),
					obj->getPosition().x, obj->getPosition().y, obj->getPosition().z,
					obj->getScaleX(), obj->getScaleY(), obj->getScaleZ(),
					obj->getAngle().x, obj->getAngle().y, obj->getAngle().z,
					obj->getlocalColor().r, obj->getlocalColor().g, obj->getlocalColor().b, obj->getlocalColor().a);
				fputs(temp, file);
			}
			//可见,位置，缩放，角度，颜色
			//0,{100,100,100} {1,1,1},{0,40,0},{255,255,0,255}
			
		}
		MessageBox(CPlateForm::getInstance()->getHwnd(), L"用户数据存入成功",L"成功", NULL);
		fclose(file);
	}



	void CScene::EngineSave()
	{
		FILE *file = fopen(EngineFielPath, "w+");
		if (file == NULL)		//没有的话就在工作目录创建一个文件
		{
			MessageBox(CPlateForm::getInstance()->getHwnd(), L"存入失败,请检查路径是否正确", L"失败", NULL);
			return;
		}

		for (auto iter = objectList.begin(); iter != objectList.end(); iter++)
		{
			char temp[255];
			Cobject *obj = *iter;

			if (obj->getFlag()==1)
			{
				//可见,位置，缩放，角度，颜色
				//0,{100,100,100} {1,1,1},{0,40,0},{255,255,0,255}
				sprintf_s(temp,255, "%d %s %d {%f,%f,%f} {%f,%f,%f} {%f,%f,%f} {%f,%f,%f %f}\n",
					obj->getFlag(),		//字符串必须用\0结束,不然写入的时候会一直寻找\0导致错误.
					obj->getName(),
					obj->isVisible(),
					obj->getPosition().x, obj->getPosition().y, obj->getPosition().z,
					obj->getScaleX(), obj->getScaleY(), obj->getScaleZ(),
					obj->getAngle().x, obj->getAngle().y, obj->getAngle().z,
					obj->getlocalColor().r, obj->getlocalColor().g, obj->getlocalColor().b, obj->getlocalColor().a);
				fputs(temp, file);
			}
		}
		MessageBox(CPlateForm::getInstance()->getHwnd(), L"引擎数据存入成功", L"成功", NULL);
		fclose(file);
	}

	//command0-2作为接收的命令使用
	//command3-4作为发送命令用
	void CScene::setCommand(char *command)
	{strcpy(Command, command);}
	void CScene::setCommand1(char *command)
	{strcpy(command1, command);}
	void CScene::setCommand2(char *command)
	{strcpy(command2, command);}
	void CScene::setCommand3(char *command)
	{strcpy(command3, command);}
	void CScene::setCommand4(char *command)
	{strcpy(command4, command);}

	char *CScene::getCommand()
	{return Command;}
	char *CScene::getCommand1()
	{return command1;}
	char *CScene::getCommand2()
	{return command2;}
	char *CScene::getCommand3()
	{return command3;}
	char *CScene::getCommand4()
	{return command4;}
		
	void CScene::destroyCommand(){int len = strlen(Command); for (int i = 0;i < len;++i) { Command[i] = '\0';}}
	void CScene::destroyCommand1(){int len = strlen(command1);for (int i = 0;i < len;++i){command1[i] = '\0';}}
	void CScene::destroyCommand2(){int len = strlen(command2);for (int i = 0;i < len;++i){command2[i] = '\0';}}
	void CScene::destroyCommand3(){int len = strlen(command3);for (int i = 0;i < len;++i){command3[i] = '\0';}}
	void CScene::destroyCommand4(){int len = strlen(command4);for (int i = 0;i < len;++i){command4[i] = '\0';}}
	


	CScene::~CScene()
	{
		//CTextureManager::getInstance()->releaseRef();
	}

}
#include "Engine.h"

 
namespace U3D
{
	CResource::CResource()
	{
	}

	CResource::CResource(const char *artName, int num,float wid, float hei)
	{
		//元素的名字和按钮的名字是一样的。
		label = new CUI_Label("0","宋体",20);
		setElementName(artName);
		ArticleNumber = num;

		char temp[128];
		sprintf(temp, "res/道具/%s.png", artName);
		res = new Button(temp);
		res->setName(artName);
	
		if(wid>0&&hei>0)
			res->setUI_Width_Height(wid, hei);

		spreadMenu[USE] = new Button("res/UI/使用0.png","res/UI/使用1.png","res/UI/使用1.png");
		spreadMenu[USE]->setName(artName);
		spreadMenu[USE]->setUI_Width_Height(75,25);
		spreadMenu[COM]= new Button("res/UI/合成0.png", "res/UI/合成1.png", "res/UI/合成1.png");
		spreadMenu[COM]->setName(artName);
		spreadMenu[COM]->setUI_Width_Height(75, 25);
		spreadMenu[DIS] = new Button("res/UI/丢弃0.png", "res/UI/丢弃1.png", "res/UI/丢弃1.png");
		spreadMenu[DIS]->setName(artName);
		spreadMenu[DIS]->setUI_Width_Height(75, 25);
	}

	
	void CResource::setElementNumber(int num)
	{
		this->ArticleNumber = num;
	}


	int CResource::getElementNumber()
	{
		return ArticleNumber;
	}


	void CResource::draw()
	{
		res->draw();
		label->setString("x%d", ArticleNumber);
		label->setPosition(pos.x, pos.y, pos.z);
		label->draw();

	}


	CResource::~CResource()
	{
		delete label;
		delete res;
	}


	CResouceManage*CResouceManage::instance = NULL;

	CResouceManage::CResouceManage()
	{
		
	}


	CResouceManage*CResouceManage::getInstance()
	{
		if (instance == NULL)
			instance = new CResouceManage;

		return instance;
	}


	void CResouceManage::addResouce(char *addName,int num)
	{
		for (auto iter = allArticleList.begin(); iter != allArticleList.end(); iter++)
		{
			if (strcmp((*iter)->getElementName(), addName)==0)
			{
				int tempNum = (*iter)->getElementNumber()+num;
				(*iter)->setElementNumber(tempNum);
				++currentResNum;
				return;
			}
		}
		
		CResource *RES = new CResource(addName, num,40,40);
		RES->setPosition(ShortcutIndex[shortcutRows][shortcutCols]);
		RES->res->setPosition(RES->pos);
		RES->res->addEventListener(Event::MOUSE_UP, event_selector(&CResouceManage::select));
		RES->spreadMenu[USE]->addEventListener(Event::MOUSE_UP, event_selector(&CResouceManage::useing));
		RES->spreadMenu[COM]->addEventListener(Event::MOUSE_UP, event_selector(&CResouceManage::compound));
		RES->spreadMenu[DIS]->addEventListener(Event::MOUSE_UP, event_selector(&CResouceManage::discard));

		allArticleList.push_back(RES);
		
		++shortcutCols;
		++bagCols;
		
		
		//对象的名字和元素的名字要一样，最好图片的名字也要一样
		//shitou->setPosition()
		//1 2 3 4 5 6 7
		//8 9 10 11 12 13 14
		//回调函数对应功能，添加后减少物品的数量，如果物品的数量等于0则删除对应的图标

	}

	CResource*CResouceManage::findResouce(char *name)
	{
		for (auto iter = allArticleList.begin(); iter != allArticleList.end(); iter++)
		{
			if (strcmp((*iter)->getElementName(), name)==0)
			{
				return (*iter);
			}
		}

		return NULL;
	}

	int CResouceManage::findResouceNumber(char *name)
	{
		for (auto iter = allArticleList.begin(); iter != allArticleList.end(); iter++)
		{
			if (strcmp((*iter)->getElementName(), name) == 0)
			{
				return (*iter)->getElementNumber();
			}
		}
		return 0;
	}


	void CResouceManage::eraseResouce(char *Name)
	{
		for (auto iter = allArticleList.begin(); iter != allArticleList.end();)
		{
			if (strcmp((*iter)->getElementName(), Name) == 0)
			{
				delete(*iter);
				allArticleList.erase(iter++);
				--currentResNum;
				return;
			}
			else
				iter++;
		}
	}

	void CResouceManage::minusResouce(char *name,int num)
	{
		for (auto iter = allArticleList.begin(); iter != allArticleList.end();)
		{
			if (strcmp((*iter)->getElementName(), name) == 0)
			{
				(*iter)->setElementNumber((*iter)->getElementNumber()-num);
				if ((*iter)->getElementNumber() <= 0)
				{
					delete (*iter);
					allArticleList.erase(iter++);
					return;
				}
				return;
			}
			else
				iter++;
		}
	}


	void CResouceManage::ShortcutGrooveDraw()
	{
		for (int i = 0;i < SHORTCUT_GROOVE_NUMBER;++i)
		{
			nullGroove[i]->draw();
		}
	}

	void CResouceManage::BagGrooveDraw()
	{ 
		CPlateForm::getInstance()->select2DSpace();
		glEnable(GL_TEXTURE_2D);
		glEnable(GL_BLEND);
		glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
		glBindTexture(GL_TEXTURE_2D, Bag->getTextureID());
		glBegin(GL_QUADS);
		glTexCoord2f(0, 0);	glVertex2f(140, 880);
		glTexCoord2f(1, 0);	glVertex2f(1140, 880);
		glTexCoord2f(1, 1); glVertex2f(1140, 80);
		glTexCoord2f(0, 1); glVertex2f(140, 80);
		glEnd();
		glDisable(GL_TEXTURE_2D);
		glDisable(GL_BLEND);
		CPlateForm::getInstance()->select3DSpace();

		for (int i = 14;i < BAG_GROOVE_NUMBER+SHORTCUT_GROOVE_NUMBER;++i)
		{
			nullGroove[i]->draw();
		}
	}

	void CResouceManage::BagResouceDraw()
	{ 
		BagGrooveDraw();

		int ii =0;
		int jj =0;
		
		for (auto iter = allArticleList.begin();iter != allArticleList.end();iter++)
		{
			Vector3D tempPos = (*iter)->getPosition();
			(*iter)->setPosition(BagLocationIndex[ii][jj]);
			(*iter)->res->setPosition(BagLocationIndex[ii][jj]);
			(*iter)->draw();
			(*iter)->setPosition(tempPos);
			(*iter)->res->setPosition(tempPos);
			
			if ((*iter)->isSpread)
			{
				for (int i = 0;i < 3;++i)
				{
					Vector3D pos = BagLocationIndex[ii][jj];
					pos.y += 40+i*25;
					(*iter)->spreadMenu[i]->setPosition(pos);
					(*iter)->spreadMenu[i]->draw();
					//下面设置坐标
				}
			}

			++jj;
			if (jj >= 7)
			{
				ii++;
				jj = 0;
			}
			if (ii >= 5 && jj >= 7)
			{
				ii = 4;
				jj = 6;
			}
		}
		CResourceCompound::getInstance()->draw();
	}



	void CResouceManage::ShortcutResouceDraw()
	{
		ShortcutGrooveDraw();

			int ii = 0;
			int jj = 0;
		for (auto iter = allArticleList.begin();iter != allArticleList.end();iter++)
		{
			//(*iter)->draw();

			Vector3D tempPos = (*iter)->getPosition();
			(*iter)->setPosition(ShortcutIndex[ii][jj]);
			(*iter)->res->setPosition(ShortcutIndex[ii][jj]);
			(*iter)->draw();
			(*iter)->setPosition(tempPos);
			(*iter)->res->setPosition(tempPos);
		
			++jj;
			if (jj >= 7)
			{
				ii++;
				jj = 0;
			}
			if (ii >=2 && jj >= 7)
			{
				ii = 1;
				jj = 6;
				break;
			}

		}
	}

	void CResouceManage::draw()
	{
		ShortcutResouceDraw();

		if (isOpenBag)
			BagResouceDraw();
	}

	void CResouceManage::update()
	{
		ResouceUpdate();
		CResourceCompound::getInstance()->update();
	}

	void CResouceManage::ResouceUpdate()
	{
			if (shortcutCols >6)
			{
				shortcutRows++;
				shortcutCols = 0;
			}
			if (shortcutRows >1&& shortcutCols>6)
			{
				shortcutRows =1;
				shortcutCols = 6;
			} 
	}

	void CResouceManage::Init()
	{
		int index = 1;
		for (int i =0; i <2; ++i)//14个物品槽
		{
			for (int j =0; j <7; ++j)
			{
				ShortcutIndex[i][j] = Vector3D(435 + 60 * j, 870 + 60 * i, 1);
				char temp[128];
				sprintf(temp, "res/UI/%d.png", index);
				U3D::Button*daojulan = new U3D::Button(temp);
				daojulan->setPosition(ShortcutIndex[i][j]);
				nullGroove.push_back(daojulan);
				++index;
			}
		}

		for (int i = 0;i < 5;++i)
		{
			for (int j = 0;j < 7;++j)
			{
				BagLocationIndex[i][j] = Vector3D((640+20)+j*70,(480+55)+i*70,1);
				U3D::Button*daojulan = new U3D::Button("res/UI/格子.png");
				daojulan->setPosition(BagLocationIndex[i][j]);
				daojulan->setUI_Width_Height(70, 70);
				nullGroove.push_back(daojulan);
			}
		}
		Bag = CTextureManager::getInstance()->addTexture("res/UI/物品栏.png");
		
		//addResouce("篝火");
		//addResouce("棕榈叶", 99);
		//addResouce("木棍", 99);
		//addResouce("草药",30);
		//addResouce("矿石",99);
		//addResouce("弓箭");
		//addResouce("火把");
		//addResouce("石斧");
		//addResouce("U能量石", 99);
		addResouce("木棍", 15);
		addResouce("岩石", 10);
		
		//loadResouce();
	}

	void CResouceManage::ResMsgProc(HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam)
	{
		if (isOpenBag)
		{
			CResourceCompound::getInstance()->compoundMsgProc(hWnd, uMsg, wParam, lParam);
			for (auto iter = allArticleList.begin(); iter != allArticleList.end(); iter++)
			{
				int lastNum = allArticleList.size();
				(*iter)->res->MsgProc(hWnd, uMsg, wParam, lParam);
				int nowNum = allArticleList.size();

				if (lastNum != nowNum)
					break;

				if ((*iter)->isSpread)
				{
					for (int i = 0;i < 3;++i)
					{
						nowNum = allArticleList.size();
						if (lastNum != nowNum)
							return;
						(*iter)->spreadMenu[i]->MsgProc(hWnd, uMsg, wParam, lParam);
					}
				}
			}
		}
	}

	void CResouceManage::saveResouce()
	{
		char temp[255];
		FILE *file = fopen(resoucePaht, "w");

		for (auto iter = allArticleList.begin(); iter != allArticleList.end(); iter++)
		{
			CResource *obj = *iter;
			sprintf_s(temp, 255, "%s %d\n",
				obj->getElementName(),
				obj->getElementNumber());
			fputs(temp, file);
		}

		MessageBox(CPlateForm::getInstance()->getHwnd(), L"资源数据存入成功", L"成功", NULL);
		fclose(file);

	}


	void CResouceManage::loadResouce()
	{
		sprintf(resoucePaht, "Memory/%s.txt", "Resouce");

		FILE *file = fopen(resoucePaht, "r+");
		if (file == NULL)		//没有的话就在工作目录创建一个文件
		{
			_mkdir("Memory");
		}
		else if (resoucePaht != NULL)
		{
			auto Obj = allArticleList.begin();
			while (1)
			{
				char name[50];
				int number;
				//可见,位置，缩放，角度，颜色
				//0,{100,100,100} {1,1,1},{0,40,0},{255,255,0,255}
				int f = fscanf_s(file, "%s %d\n", 
									&name, &number);

				if (f == -1)
					break;

				CResouceManage::getInstance()->addResouce(name, number);
			}
		}

	}


	void CResouceManage::openBag() { isOpenBag = true; }
	void CResouceManage::closeBag() { isOpenBag = false; }
	bool CResouceManage::getIsOpenBag() { return isOpenBag; }
	

	char * CResouceManage::haveAdd()
	{
		if (currentResNum >= MAX_RES)
		{
			return "-资源已经满了！";
		}
		return NULL;
	}
	 
	void CResouceManage::select(CUI *ui)
	{
		if (strcmp(ui->getName(), "水") == 0)
		{
			CResource*water=CResouceManage::getInstance()->findResouce("水");
			water->isSpread = water->isSpread == true ? false : true;
		}
		else if (strcmp(ui->getName(), "草药") == 0||
			strcmp(ui->getName(), "篝火") == 0||
			strcmp(ui->getName(), "小屋") == 0||
			strcmp(ui->getName(), "苹果") == 0)
		{
			CResouceManage::getInstance()->use(ui->getName());
		}
		else
		{
			addComArt(ui->getName());
		}
	}

	void CResouceManage::use(char*name)
	{
		if (strcmp(name, "苹果") == 0)
		{
			int h = atoi(CUser::getInstance()->reserve_number(CSceneManage::getInstance()->getCurrentScene()->getCommand3()));
			if (h < 100)
			{
				CSceneManage::getInstance()->getCurrentScene()->setCommand("玩家加饥饿5");
				CResouceManage::getInstance()->minusResouce(name);
			}
		}
		else if (strcmp(name,"水") == 0)
		{
			int h = atoi(CUser::getInstance()->reserve_number(CSceneManage::getInstance()->getCurrentScene()->getCommand3()));
			if (h < 100)
			{
				CSceneManage::getInstance()->getCurrentScene()->setCommand("玩家加饥饿1");
				CResouceManage::getInstance()->minusResouce(name);
				if (CResourceCompound::getInstance()->findWaitCompoundRes(name))
					CResourceCompound::getInstance()->minusWantToCompound(name);
			}
		}
		else if (strcmp(name, "小屋") == 0)
		{
			CBuild *home = new CBuild("res/model/建筑/小屋.obj");
			home->setHavePick(0);
			home->setScale(150, 150, 150);
			Vector3D pos = Camera::getInstance()->getPosition() + (Camera::getInstance()->getLook() * 400);
			pos.y = CTerrain::getPixelHeight(pos.x, pos.z);
			home->setPosition(pos);
			CSceneManage::getInstance()->getCurrentScene()->addObject("小屋", home);
			CResouceManage::getInstance()->minusResouce("小屋");
		}
		else if (strcmp(name, "篝火") == 0)
		{
			CBuild *home = new CBuild("res/model/建筑/篝火.obj",".\\Particle2.cfg", "Fire");
			home->setHavePick(0);
			home->setScale(5, 5, 5);
			Vector3D pos = Camera::getInstance()->getPosition() + (Camera::getInstance()->getLook() * 400);
			pos.y = CTerrain::getPixelHeight(pos.x, pos.z);
			home->setPosition(pos);
			CSceneManage::getInstance()->getCurrentScene()->addObject("篝火", home);
			CResouceManage::getInstance()->minusResouce("篝火");
		}
		else if (strcmp(name, "草药") == 0)
		{
			CSceneManage::getInstance()->getCurrentScene()->setCommand("玩家加血20");
			CResouceManage::getInstance()->minusResouce("草药");
		}
	}

	void CResouceManage::addComArt(char*name)
	{
		int totalResNum = CResouceManage::getInstance()->findResouceNumber(name);//总资源数量
		int WantToCompundResNum = CResourceCompound::getInstance()->findWaitCompoundResNumber(name);
		if (WantToCompundResNum < totalResNum)
		{
			CResourceCompound::getInstance()->addWantToCompound(name);
		}
		else
		{
			CEffects::getInstance()->hintFont("-你没有那么多资源！", 640, 480);
		}
	}

	void CResouceManage::useing(CUI*ui)
	{
		CResouceManage::getInstance()->use(ui->getName());
	}
	void CResouceManage::compound(CUI*ui)
	{
		CResouceManage::getInstance()->addComArt(ui->getName());
	}

	void CResouceManage::discard(CUI*ui)
	{
		
	}

	void CResouceManage::allResClear()
	{
		for (auto iter = allArticleList.begin();iter != allArticleList.end();)
		{
			delete(*iter);
			allArticleList.erase(iter++);
		}
		allArticleList.clear();
		CResourceCompound::getInstance()->allwaitCompoundResClear();
	}

	CResouceManage::~CResouceManage()
	{
		for(auto iter=allArticleList.begin();iter!=allArticleList.end();)
 		{
 			delete(*iter);
 			allArticleList.erase(iter++);
		}
		allArticleList.clear();
	}

}
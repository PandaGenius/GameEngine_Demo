#include"Engine.h"

namespace U3D
{

	static bool isAddSky = false;
	static bool isAddH2O = false;
	static bool isAddTerrain = false;
	CEngineButton*CEngineButton::instance;

	CEngineButton::CEngineButton()
	{
	
	}


	void CEngineButton::InitAll()
	{
		this;
		button = new Button("res/按钮/确定1.png", "res/按钮/确定2.png");
		button->setPosition(840+380, 20, 1);
		button->addEventListener(Event::MOUSE_UP, event_selector(&CEngineButton::saveEngineResource));

		tree1 = new Button("res/按钮/treeButton1.png", "res/按钮/ok.png");
		tree1->setPosition(840 + 40, 320, 1);
		tree1->addEventListener(Event::MOUSE_UP, event_selector(&CEngineButton::addTree1));

		tree2 = new Button("res/按钮/treeButton2.png", "res/按钮/ok.png");
		tree2->setPosition(840 + 100, 320, 1);
		tree2->addEventListener(Event::MOUSE_UP, event_selector(&CEngineButton::addTree2));

		tree3 = new Button("res/按钮/treeButton3.png", "res/按钮/ok.png");
		tree3->setPosition(840 + 160, 320, 1);
		tree3->addEventListener(Event::MOUSE_UP, event_selector(&CEngineButton::addTree3));

		h2oButton = new Button("res/按钮/waterButton.png", "res/按钮/ok.png");
		h2oButton->setPosition(840 + 40, 380, 1);
		h2oButton->addEventListener(Event::MOUSE_UP, event_selector(&CEngineButton::addH2O));


		skyButton = new Button("res/按钮/skyButton.png", "res/按钮/ok.png");
		skyButton->setPosition(840 + 100, 380, 1);
		skyButton->addEventListener(Event::MOUSE_UP, event_selector(&CEngineButton::addSky));

		TerrainButton = new Button("res/按钮/terrainButton.png", "res/按钮/ok.png");
		TerrainButton->setPosition(840 + 160, 380, 1);
		TerrainButton->addEventListener(Event::MOUSE_UP, event_selector(&CEngineButton::addTerrain));

		refreshButton = new Button("res/按钮/刷新.png", "res/按钮/ok.png");
		refreshButton->setPosition(840 + 40, 260, 1);
		refreshButton->addEventListener(Event::MOUSE_UP, event_selector(&CEngineButton::refresh));

		transformButton = new Button("res/按钮/平移.png", "res/按钮/ok.png");
		transformButton->setPosition(840 + 100, 260, 1);
		transformButton->addEventListener(Event::MOUSE_UP, event_selector(&CEngineButton::setTransformButton));

		zoomButton = new Button("res/按钮/缩放.png", "res/按钮/ok.png");
		zoomButton->setPosition(840 + 160, 260, 1);
		zoomButton->addEventListener(Event::MOUSE_UP, event_selector(&CEngineButton::setZoomButton));

		rotButton = new Button("res/按钮/旋转.png", "res/按钮/ok.png");
		rotButton->setPosition(840 + 220, 260, 1);
		rotButton->addEventListener(Event::MOUSE_UP, event_selector(&CEngineButton::setRotButton));

		沙漠植物按钮 = new Button("res/按钮/果树.png", "res/按钮/ok.png");
		沙漠植物按钮->setPosition(840 + 220, 320, 1);
		沙漠植物按钮->addEventListener(Event::MOUSE_UP, event_selector(&CEngineButton::addAppleTree));

		棕榈按钮=new Button("res/按钮/棕榈.png", "res/按钮/ok.png");
		棕榈按钮->setPosition(840 + 280, 320, 1);
		棕榈按钮->addEventListener(Event::MOUSE_UP, event_selector(&CEngineButton::addPalm));

		榆树按钮 = new Button("res/按钮/榆树.png", "res/按钮/ok.png");
		榆树按钮->setPosition(840 + 340, 320, 1);
		榆树按钮->addEventListener(Event::MOUSE_UP, event_selector(&CEngineButton::addElm));

		松树按钮 = new Button("res/按钮/松树.png", "res/按钮/ok.png");
		松树按钮->setPosition(840+400, 320, 1);
		松树按钮->addEventListener(Event::MOUSE_UP, event_selector(&CEngineButton::addPine));

		rockButton = new Button("res/按钮/岩石.png", "res/按钮/ok.png");
		rockButton->setPosition(840 + 400, 260, 1);
		rockButton->addEventListener(Event::MOUSE_UP, event_selector(&CEngineButton::addRock));
		
		
		addUIButton(button);
		addUIButton(tree1);
		addUIButton(tree2);
		addUIButton(tree3);
		addUIButton(h2oButton);
		addUIButton(skyButton);
		addUIButton(TerrainButton);
		addUIButton(refreshButton);
		addUIButton(transformButton);
		addUIButton(zoomButton);
		addUIButton(rotButton);
		addUIButton(沙漠植物按钮);
		addUIButton(棕榈按钮);
		addUIButton(榆树按钮);
		addUIButton(松树按钮);
		addUIButton(rockButton);
	}

	void CEngineButton::_draw()
	{
		list<Button*>::iterator iter;
		for (iter = uiButtonList.begin(); iter != uiButtonList.end(); iter++)
		{
			(*iter)->draw();
		}
	}


	void CEngineButton::MsgProc(HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam)
	{
		list<Button*>::reverse_iterator iter;
		for (iter = uiButtonList.rbegin(); iter != uiButtonList.rend(); iter++)
		{
			if ((*iter)->MsgProc(hWnd, uMsg, wParam, lParam))
				break;
		}
	}



	void CEngineButton::addUIButton(Button * ui)
	{
		uiButtonList.push_back(ui);
	}

	void CEngineButton::addUIButton(char * name, Button * ui)
	{
		ui->setName(name);
		addUIButton(ui);
	}


	Button*CEngineButton::findUI(char * name)
	{
		list<Button*>::iterator iter;
		for (iter = uiButtonList.begin(); iter != uiButtonList.end(); iter++)
		{
			if (strcmp((*iter)->getName(), name) == 0)
			{
				return *iter;
			}
		}
		return NULL;
	}

	
	void CEngineButton::addTree1(Button*ui)
	{
		CScene*scene=CSceneManage::getInstance()->getCurrentScene();
		
		tree = new CPlant("res/地形资源/tree1.png", 50, 100, 1);

		float x =3500+rand() %4500;
		float z = 3500+rand() %4500;
		float y = 110;
		tree->setPosition(x,y, z);
		tree->setFlag(1);
		scene->addObject("树1", tree);
		
		scene->m_totalObjects.clear();
		scene->m_totalObjects = scene->objectList;
		for (auto iter = scene->m_totalObjects.begin(); iter != scene->m_totalObjects.end(); iter++)
		{
			static int deleteNum = 0;
			if (strcmp((*iter)->getName(), "天空盒") == 0)
			{
				scene->m_totalObjects.erase(iter++);
				++deleteNum;
			}
			if (strcmp((*iter)->getName(), "地形") == 0)
			{
				scene->m_totalObjects.erase(iter++);
				++deleteNum;
			}
			if (strcmp((*iter)->getName(), "水") == 0)
			{
				scene->m_totalObjects.erase(iter++);
				++deleteNum;
			}
			if (deleteNum == 3)
				break;
		}

		for (auto iter = scene->m_totalObjects.begin(); iter != scene->m_totalObjects.end(); iter++)
		{
			Vector3D xx = (*iter)->getPosition();
			(*iter)->aabbHit.m_vcCenter = (*iter)->getPosition();
			(*iter)->aabbHit.Set((*iter)->aabbHit.length, (*iter)->aabbHit.width, (*iter)->aabbHit.height, (*iter)->aabbHit.m_vcCenter);
		}
		scene->CobjectManage::m_TreeRoot->create(scene->m_totalObjects, 3);

	}

	void CEngineButton::addTree2(Button*ui)
	{
		CScene*scene = CSceneManage::getInstance()->getCurrentScene();
		tree = new CPlant("res/地形资源/tree2.png", 50, 100, 1);
		tree->setPosition(3500+rand()%4500,110, 3500+rand()%4500);
		tree->setFlag(1);

		scene->addObject("树2", tree);
		scene->m_totalObjects.clear();
		scene->m_totalObjects = scene->objectList;
		for (auto iter = scene->m_totalObjects.begin(); iter != scene->m_totalObjects.end(); iter++)
		{
			static int deleteNum = 0;
			if (strcmp((*iter)->getName(), "天空盒") == 0)
			{
				scene->m_totalObjects.erase(iter++);
				++deleteNum;
			}
			if (strcmp((*iter)->getName(), "地形") == 0)
			{
				scene->m_totalObjects.erase(iter++);
				++deleteNum;
			}
			if (strcmp((*iter)->getName(), "水") == 0)
			{
				scene->m_totalObjects.erase(iter++);
				++deleteNum;
			}
			if (deleteNum == 3)
				break;
		}

		for (auto iter = scene->m_totalObjects.begin(); iter != scene->m_totalObjects.end(); iter++)
		{
			Vector3D xx = (*iter)->getPosition();
			(*iter)->aabbHit.m_vcCenter = (*iter)->getPosition();
			(*iter)->aabbHit.Set((*iter)->aabbHit.length, (*iter)->aabbHit.width, (*iter)->aabbHit.height, (*iter)->aabbHit.m_vcCenter);
		}
		scene->CobjectManage::m_TreeRoot->create(scene->m_totalObjects, 3);

	}

	void CEngineButton::addTree3(Button*ui)
	{
		CScene*scene = CSceneManage::getInstance()->getCurrentScene();
		tree = new CPlant("res/地形资源/tree3.png", 50, 100, 1);
		tree->setPosition(3500 + rand() % 4500, 110, 3500 + rand() % 4500);
		tree->setFlag(1);

		scene->addObject("树3", tree);
		scene->m_totalObjects.clear();
		scene->m_totalObjects = scene->objectList;
		for (auto iter = scene->m_totalObjects.begin(); iter != scene->m_totalObjects.end(); iter++)
		{
			static int deleteNum = 0;
			if (strcmp((*iter)->getName(), "天空盒") == 0)
			{
				scene->m_totalObjects.erase(iter++);
				++deleteNum;
			}
			if (strcmp((*iter)->getName(), "地形") == 0)
			{
				scene->m_totalObjects.erase(iter++);
				++deleteNum;
			}
			if (strcmp((*iter)->getName(), "水") == 0)
			{
				scene->m_totalObjects.erase(iter++);
				++deleteNum;
			}
			if (deleteNum == 3)
				break;
		}

		for (auto iter = scene->m_totalObjects.begin(); iter != scene->m_totalObjects.end(); iter++)
		{
			Vector3D xx = (*iter)->getPosition();
			(*iter)->aabbHit.m_vcCenter = (*iter)->getPosition();
			(*iter)->aabbHit.Set((*iter)->aabbHit.length, (*iter)->aabbHit.width, (*iter)->aabbHit.height, (*iter)->aabbHit.m_vcCenter);
		}
		scene->CobjectManage::m_TreeRoot->create(scene->m_totalObjects, 3);

	}


	void CEngineButton::saveEngineResource(Button*ui)
	{
		CScene *scene = CSceneManage::getInstance()->getCurrentScene();
		scene->EngineSave();

	}

	void CEngineButton::addSky(Button*ui)
	{
		CScene*scene = CSceneManage::getInstance()->getCurrentScene();
		if (!isAddSky)
		{
			if (!scene->findObjects("天空盒"))
			{
				skyBox = new CSkyBox;
				skyBox->create(2800);
				skyBox->setFlag(1);
				scene->addObjectToFront("天空盒", skyBox);
				isAddSky = true;
			}

		}

	}

	void CEngineButton::addH2O(Button*ui)
	{
		CScene*scene = CSceneManage::getInstance()->getCurrentScene();
		if (!isAddH2O)
		{
			if (!scene->findObjects("水"))
			{
				water = new CWater;
				water->setPosition(0, 30, 0);
				water->create(12288, 12288, 128, 128, 0.5, 2.0f);
				water->setFlag(1);
				scene->addObject("地形", "水", water);
				isAddH2O = true;
			}
		}

	}

	void CEngineButton::addAppleTree(Button*ui)
	{
		CScene*scene = CSceneManage::getInstance()->getCurrentScene();
		modelTree = new CModelTree("res/model/树/苹果树.obj");
		modelTree->setPosition(3500 + rand() % 4500, 110, 3500 + rand() % 4500);
		modelTree->setFlag(1);
		scene->addObject("苹果树", modelTree);
	}

	void CEngineButton::addPine(Button*ui)
	{
		CScene*scene = CSceneManage::getInstance()->getCurrentScene();
		modelTree = new CModelTree("res/model/树/松树.obj");
		modelTree->setPosition(3500 + rand() % 4500, 110, 3500 + rand() % 4500);
		modelTree->setFlag(1);
		scene->addObject("松树", modelTree);
	}

	void CEngineButton::addElm(Button*ui)
	{
		CScene*scene = CSceneManage::getInstance()->getCurrentScene();
		modelTree = new CModelTree("res/model/树/榆树.obj");
		modelTree->setPosition(3500 + rand() % 4500, 110, 3500 + rand() % 4500);
		modelTree->setFlag(1);
		scene->addObject("榆树", modelTree);
	}

	void CEngineButton::addPalm(Button*ui)
	{
		CScene*scene = CSceneManage::getInstance()->getCurrentScene();
		modelTree = new CModelTree("res/model/树/棕榈.obj");
		modelTree->setPosition(3500 + rand() % 4500, 110, 3500 + rand() % 4500);
		modelTree->setFlag(1);
		scene->addObject("棕榈", modelTree);
	}

	void CEngineButton::addRock(Button *ui)
	{
		CScene*scene = CSceneManage::getInstance()->getCurrentScene();
		build = new CBuild("res/model/建筑/shitou.obj");
		build->setPosition(5000 + rand()%200, 110, 5000 + rand()%200);
		build->setFlag(1);
		build->setScale(15, 15, 15);
		scene->addObject("岩石", build);
	
	}

	void CEngineButton::addTerrain(Button*ui)
	{
		CScene*scene = CSceneManage::getInstance()->getCurrentScene();
		if (!isAddTerrain)
		{
			if (!scene->findObjects("地形"))
			{
				CCTexture texTile[4] = { "res/地形资源/lowTile.bmp","res/地形资源/lowestTile.bmp","res/地形资源/HighTile.bmp","res/地形资源/highestTile.bmp" };
				m_Terrain = new CTerrain("res/terrain.bmp", 12288, 12288);
				m_Terrain->LoadTerrainTile(texTile, 4);
				m_Terrain->texGen();
				m_Terrain->setFlag(1);
				scene->addObject("天空盒", "地形", m_Terrain);
				isAddTerrain = true;
			}
		}

	}


	void CEngineButton::refresh(Button *ui)
	{
		CScene*scene = CSceneManage::getInstance()->getCurrentScene();
		scene->m_totalObjects.clear();
		scene->m_totalObjects = scene->objectList;
		for (auto iter = scene->m_totalObjects.begin(); iter != scene->m_totalObjects.end(); iter++)
		{
			static int deleteNum = 0;
			if (strcmp((*iter)->getName(), "天空盒") == 0)
			{
				scene->m_totalObjects.erase(iter++);
				++deleteNum;
			}
			if (strcmp((*iter)->getName(), "地形") == 0)
			{
				scene->m_totalObjects.erase(iter++);
				++deleteNum;
			}
			if (strcmp((*iter)->getName(), "水") == 0)
			{
				scene->m_totalObjects.erase(iter++);
				++deleteNum;
			}
			if (deleteNum == 3)
				break;
		}

		for (auto iter = scene->m_totalObjects.begin(); iter != scene->m_totalObjects.end(); iter++)
		{
			Vector3D xx = (*iter)->getPosition();
			(*iter)->aabbHit.m_vcCenter = (*iter)->getPosition();
			(*iter)->aabbHit.Set((*iter)->aabbHit.length, (*iter)->aabbHit.width, (*iter)->aabbHit.height, (*iter)->aabbHit.m_vcCenter);
		}
		scene->CobjectManage::m_TreeRoot->create(scene->m_totalObjects, 3);

	}

	void CEngineButton::setTransformButton(Button*ui)
	{
		CPlateForm::getInstance()->setAxisMode(1);
	}
	void CEngineButton::setZoomButton(Button*ui)
	{
		CPlateForm::getInstance()->setAxisMode(2);
	}
	void CEngineButton::setRotButton(Button*ui)
	{
		CPlateForm::getInstance()->setAxisMode(3);
	}


	CEngineButton::~CEngineButton()
	{
		/*delete water;
		delete m_Terrain;
		delete skyBox;
		delete tree;
		delete tree1;
		delete tree2;
		delete tree3;
		delete modelTree;
		delete build;*/

		delete button;
		delete h2oButton;
		delete skyButton;
		delete TerrainButton;
		delete refreshButton;
		delete transformButton;
		delete zoomButton;
		delete rotButton;
		delete 沙漠植物按钮;
		delete 棕榈按钮;
		delete 榆树按钮;
		delete 松树按钮;
		delete rockButton;
	}

}
#pragma once


namespace U3D
{
	class CEngineButton:public CNode
	{
	private:
		static CEngineButton*instance;
		list<Button*> uiButtonList;

	private:
	
		CWater *water;
		CTerrain *m_Terrain;
		CSkyBox *skyBox;
		CPlant *tree;
		CModelTree *modelTree;
		CBuild *build;

		Button *button;
		Button *tree1;
		Button *tree2;
		Button *tree3;
		Button *h2oButton;
		Button *skyButton;
		Button *TerrainButton;
		Button*refreshButton;
		Button *transformButton;
		Button *zoomButton;
		Button *rotButton;
		Button *沙漠植物按钮;
		Button *棕榈按钮;
		Button *榆树按钮;
		Button *松树按钮;
		Button *rockButton;

	public:

		//只有需要批量new出来的才能加进Engine按钮;
		void InitAll();
		void _draw();
		void MsgProc(HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam);
		void addUIButton(Button* ui);
		void addUIButton(char *name, Button*ui);
		Button *findUI(char *name);

		void addTree1(Button*ui);
		void addTree2(Button*ui);
		void addTree3(Button*ui);
		void addSky(Button*ui);
		void addH2O(Button*ui);
		void addTerrain(Button*ui);
		void addAppleTree(Button*ui);//苹果树
		void addPine(Button*ui);	//松树
		void addElm(Button*ui);		//榆树
		void addPalm(Button *ui);	//棕榈
		void addRock(Button *ui);  //岩石

		void saveEngineResource(Button*ui);
		void refresh(Button*ui);
		void setTransformButton(Button*ui);
		void setZoomButton(Button*ui);
		void setRotButton(Button*ui);
		

		static CEngineButton*getInstance()
		{
			if (instance == NULL)
				instance = new CEngineButton;

			return instance;
		}

		CEngineButton();
		~CEngineButton();
	};

}
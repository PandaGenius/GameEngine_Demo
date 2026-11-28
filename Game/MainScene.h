#pragma once


class CMainScene :public U3D::CScene
{
	private:
		CPlayer *player;
		CEnemy *enemy;
		CSpaceCraft *craft;
		CAnimal *fish[2];
		U3D::CModelTree*mogu;
		U3D::CBuild *Mine;//矿山
		CMonster *walf[5];
		bool isAddWalf = false;
		bool qiehuan = false;			//切换黑白天
		bool canPlayDayTimeAudio = true;
		bool canPlayNightAudio = false;
		int lastSurvivalTime;			//上一次的生存时间
		float change_speed = 0.2;
		sColor CurrentEnvColor;			//当前环境颜色

	public:
		void update();
		void _draw2D();
		void _my2DMsgProc(HWND hWnd =NULL, UINT uMsg= NULL, WPARAM wParam= NULL, LPARAM lParam= NULL);

		void Peng(U3D::Cobject*other);
		void Exit(U3D::Cobject*other);
		void In(U3D::Cobject*other);

		void playDayTimeAudio();
		void playNightAudio();
		void gotoFlyScene();
		CMainScene();
		~CMainScene();
};


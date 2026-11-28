#pragma once


	class CTitleScene :public U3D::CScene
	{
		U3D::Button *start;
		U3D::Button *quit;
		CCTexture *anim[11];
		CVideo video;

	public:
		void update();
		void _draw2D();
		void Start(U3D::CUI*ui);
		void Exit(U3D::CUI* ui);
		CTitleScene();
		~CTitleScene();
	};

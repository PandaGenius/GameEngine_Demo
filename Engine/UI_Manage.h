#pragma once

namespace U2D
{
	class CUI_Manage
	{

		class ZOrder_Op
		{
		public:
			bool operator()(CUI*a, CUI*b);
		};

	protected:
		//friend class CPlateForm;
		list<CUI*> uiList;//UIµÄÁ´±í
		static CUI_Manage*instance;
	public:
		static CUI_Manage*getInstance();
		void _draw();
		void MsgProc(HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam);
		void addUI(CUI* ui, int z = 0);
		void addUI(char *name, CUI*ui, int z = 0);
		CUI *findUI(char *name);

		CUI_Manage();
		virtual ~CUI_Manage();
	};

}
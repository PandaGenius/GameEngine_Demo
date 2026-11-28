#pragma once

namespace U3D
{
	class CUI_Manage
	{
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
		void eraseUI(char *eraseName);
		CUI *findUI(char *findName);


		CUI_Manage();
		virtual ~CUI_Manage();
	};
}
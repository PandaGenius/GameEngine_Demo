#include "Engine.h"


namespace U3D
{
	CUI_Manage*CUI_Manage::instance = NULL;

	CUI_Manage*CUI_Manage::getInstance()
	{
		if (instance == NULL)
		{
			instance = new CUI_Manage;
		}
		return instance;
	}

	CUI_Manage::CUI_Manage()
	{
	}

	void CUI_Manage::_draw()
	{
		for (auto iter = uiList.begin(); iter != uiList.end(); iter++)
		{
			(*iter)->draw();
		}
	}



	void CUI_Manage::MsgProc(HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam)
	{
		//用逆迭代器的目的:后面的最后画。所以最后画出来是在最上面，如果点击了最上面的按钮就跳出，这样就不会消息穿透到下面的按钮！
		list<CUI*>::reverse_iterator rev_iter;//iterator
		for (rev_iter = uiList.rbegin(); rev_iter != uiList.rend(); rev_iter++)
		{
			if ((*rev_iter)->MsgProc(hWnd, uMsg, wParam, lParam))
				break;
		}
	}

	void CUI_Manage::addUI(CUI* ui, int z)
	{
		//CUI*temp = findUI(ui->name);
		//if (temp != NULL)
		//	return;

		//ui->setParent((CNode*)(CScene*)this);
		uiList.push_back(ui);
	}

	void CUI_Manage::addUI(char *name, CUI*ui, int z)
	{
		ui->setName(name);
		addUI(ui, z);
	}

	CUI* CUI_Manage::findUI(char *name)
	{
		for (auto iter = uiList.begin(); iter != uiList.end(); iter++)
		{
			if (strcmp((*iter)->name, name) == 0)
			{
				return (*iter);
			}
		}
		return NULL;
	}

	void CUI_Manage::eraseUI(char *name)
	{
		for (auto iter = uiList.begin();iter != uiList.end();)
		{
			if (strcmp((*iter)->getName(), name) == 0)
			{
				delete(*iter);
				uiList.erase(iter++);
				return;
			}
			else
				iter++;
		}
	}

	CUI_Manage::~CUI_Manage()
	{
		for (auto iter = uiList.begin(); iter != uiList.end();)
		{
			delete(*iter);
			uiList.erase(iter++);
		}
		uiList.clear();
	}
}
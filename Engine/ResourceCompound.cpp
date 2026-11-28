#include "Engine.h"

namespace U3D 
{

	CResourceCompound*CResourceCompound::instance = NULL;

	CResourceCompound::CResourceCompound()
	{
		for (int i=0;i<3;++i)
		{
			isHave[i] =0;
		}

	}

	void CResourceCompound::init()
	{
		for (int i = 0; i < 4; ++i)
		{
			CompoundLocationIndex[i] = Vector3D(690 + i * 100, 175, 1);
			if (i == 3)
			{
				CompoundLocationIndex[i] = Vector3D((690 + i * 80) + 150, 175, 1);
			}
		}

		for (int i = 0;i < 3;++i)
		{
			if (i == 1)
			{
				compoundGroove[i] = new Button("res/UI/加号.png");
				compoundGroove[i]->setPosition(CompoundLocationIndex[i]);
				compoundGroove[i]->setUI_Width_Height(70,70); 
			}
			else
			{
				compoundGroove[i] = new Button("res/UI/格子.png");
				compoundGroove[i]->setPosition(CompoundLocationIndex[i]);
				compoundGroove[i]->setUI_Width_Height(100, 100);
			}
		}
	}


	CResourceCompound*CResourceCompound::getInstance()
	{
		if (instance == NULL)
			instance = new CResourceCompound;

		return instance;
	}


	void CResourceCompound::addWantToCompound(CResource *res)
	{
		/*waitCompound[Index] = res;

		if (Index ==1)
			Index = 0;
		else if (Index == 0);
		Index = 1;*/
	}

	void CResourceCompound::addWantToCompound(char *Name)
	{
		//compoundResult->res->addEventListener();
		int pos = Index;
		if (pos == 1)
			pos = 2;

		if (waitCompound.size() < 2)//如果小于2不判断，直接压
		{
			if (waitCompound.size() == 0)
				pos = 0;

			if (isHave[0] == 1 && isHave[2] == 0)
			{
				pos = 2;
			}
			else if (isHave[0] == 0 && isHave[2] == 1)
			{
				pos = 0;
			}
			CResource*tempRes = findWaitCompoundRes(Name);

			if (tempRes!=NULL)
			{
				tempRes->setElementNumber(tempRes->getElementNumber()+1);
			}
			else if (tempRes ==NULL)
			{
				CResource *Res = new CResource(Name, 1, 70, 70);
				Res->setPosition(CompoundLocationIndex[pos]);
				Res->res->setPosition(CompoundLocationIndex[pos]);
				Res->res->addEventListener(Event::MOUSE_UP, event_selector(&CResourceCompound::deleteUi));
				Res->res->in_Col(pos);
				isHave[pos] = 1;
				waitCompound.push_back(Res);
			}
		}
		else
		{
			for (auto iter = waitCompound.begin(); iter != waitCompound.end(); iter++)
			{ 
				if (strcmp(Name,(*iter)->getElementName()) == 0)
				{
					(*iter)->setElementNumber((*iter)->getElementNumber() + 1);
					return;
				}
			}
			waitCompound[Index] = new CResource(Name, 1, 70, 70);
			waitCompound[Index]->setPosition(CompoundLocationIndex[pos]);
			waitCompound[Index]->res->setPosition(CompoundLocationIndex[pos]);
			waitCompound[Index]->res->addEventListener(Event::MOUSE_UP, event_selector(&CResourceCompound::deleteUi));
			waitCompound[Index]->res->in_Col(pos);
			isHave[pos] = 1;
		}
		if (Index == 1)
			Index = 0;
		else if (Index == 0)
			Index = 1;
	}



	void CResourceCompound::minusWantToCompound(char *Name,int occ)
	{
		for (auto iter = waitCompound.begin(); iter != waitCompound.end(); iter++)
		{
			if (strcmp((*iter)->getElementName(), Name) == 0)
			{
				(*iter)->setElementNumber((*iter)->getElementNumber() - 1);

				if ((*iter)->getElementNumber() <= 0)
				{
					if (occ != -1)
						updateOccupy(occ);

					eraseWantToCompound(Name);
				}
					

				return;
			}
		}
	}

	void CResourceCompound::eraseWantToCompound(char *Name)
	{
		for (auto iter = waitCompound.begin(); iter != waitCompound.end();)
		{
			if (strcmp((*iter)->getElementName(), Name) == 0)
			{
				delete(*iter);
				iter=waitCompound.erase(iter);
				return;
			}
			else
				iter++;
		}
	}


	void CResourceCompound::update()
	{ 
		char *nowName=NULL;//现在能合成的名字				|如果不相等就说明能合成的物体发生了改变
		static char *lastName;//上一个能合成的名字			|
		CResource *lastRes = NULL;


		for (auto iter = waitCompound.begin();iter != waitCompound.end();iter++)
		{
			int num = waitCompound.size();
			
			if (num >= 2)
			{
				if (lastRes !=NULL)
				{
					nowName = judge((*iter), lastRes);
					if (nowName != NULL)//说明有
					{
							if (!haveCompound_||strcmp(nowName,lastName)!=0)
							{
								compoundResult = new CResource(nowName, 1, 70, 70);
								compoundResult->setPosition(CompoundLocationIndex[3]);
								compoundResult->res->setPosition(CompoundLocationIndex[3]);
								compoundResult->res->addEventListener(Event::MOUSE_UP, event_selector(&CResourceCompound::OK));
							}
							haveCompound_ = true;
					}
					else//没有
					{
						deleteResultRes();
						haveCompound_ = false;
					}
				}
			}
			else if(num==1)//不满足两个对象
			{
				//judge()
				//deleteResultRes();
				nowName = judge((*waitCompound.begin()));
				if (nowName !=NULL)
				{
					if (!haveCompound_||strcmp(nowName, lastName)!=0)
					{
						haveCompound_ = true;
						compoundResult = new CResource(nowName, 1, 70, 70);
						compoundResult->setPosition(CompoundLocationIndex[3]);
						compoundResult->res->setPosition(CompoundLocationIndex[3]);
						compoundResult->res->addEventListener(Event::MOUSE_UP, event_selector(&CResourceCompound::OK));
					}
					haveCompound_ = true;
				}
				else if(nowName ==NULL)
				{ deleteResultRes(); haveCompound_ = false; }
				
			}
			
			lastRes = (*iter);
		}

		lastName = nowName;
	}

	

	char* CResourceCompound::judge(CResource *a, CResource *b)
	{
		char *com_string = NULL;

		if (a != NULL&&strcmp(a->getElementName(), "木棍") == 0 && a->getElementNumber() == 2 && b == NULL ||
			b != NULL&&strcmp(b->getElementName(), "木棍") == 0 && b->getElementNumber() == 2 && a == NULL)
		{
			com_string = "火种";
			return com_string;
		}

		if (a!= NULL&&b != NULL)
		{
			if (strcmp(a->getElementName(), "岩石") == 0 &&
				strcmp(b->getElementName(), "木棍") == 0 &&
				b->getElementNumber() == 2 ||
				strcmp(a->getElementName(), "木棍") == 0 &&
				strcmp(b->getElementName(), "岩石") == 0 &&
				a->getElementNumber() == 2)
			{
				com_string = "石斧";
				return com_string;
			}
			else if (strcmp(a->getElementName(), "火种") == 0 && a->getElementNumber() == 1 &&
				strcmp(b->getElementName(), "木棍") == 0 && b->getElementNumber() == 1 ||
				strcmp(a->getElementName(), "木棍") == 0 && a->getElementNumber() == 1
				&& strcmp(b->getElementName(), "火种") == 0 && b->getElementNumber() == 1
				)
			{
				com_string = "火把";
				return com_string;
			}
			else if (strcmp(a->getElementName(), "木棍") == 0 && a->getElementNumber() ==5 &&
				strcmp(b->getElementName(), "岩石") == 0 && b->getElementNumber() == 5 ||
				strcmp(a->getElementName(), "岩石") == 0 && a->getElementNumber() == 5
				&& strcmp(b->getElementName(), "木棍") == 0 && b->getElementNumber() ==5
				)
			{
				com_string = "篝火";
				return com_string;
			}
			else if (strcmp(a->getElementName(), "岩石") == 0 && a->getElementNumber() == 5 &&
				strcmp(b->getElementName(), "木棍") == 0 && b->getElementNumber() == 10 ||
				strcmp(a->getElementName(), "木棍") == 0 && a->getElementNumber() == 10
				&& strcmp(b->getElementName(), "岩石") == 0 && b->getElementNumber() == 5)
			{
				com_string = "小屋一半";
				return com_string;
			}
			else if (strcmp(a->getElementName(), "小屋一半") == 0 && a->getElementNumber() == 1 &&
				strcmp(b->getElementName(), "棕榈叶") == 0 && b->getElementNumber() == 10 ||
				strcmp(a->getElementName(), "棕榈叶") == 0 && a->getElementNumber() == 10
				&& strcmp(b->getElementName(), "小屋一半") == 0 && b->getElementNumber() == 1
				)
			{
				com_string = "小屋";
				return com_string;
			}
			else if (strcmp(a->getElementName(), "矿石") == 0 && a->getElementNumber() ==1&&
				strcmp(b->getElementName(), "木棍") == 0 && b->getElementNumber() ==1 ||
				strcmp(a->getElementName(), "木棍") == 0 && a->getElementNumber() ==1
				&& strcmp(b->getElementName(), "矿石") == 0 && b->getElementNumber() ==1)
			{
				if (CResouceManage::getInstance()->findResouce("石斧"))
				{
					com_string = "箭";
					return com_string;
				}
				else
				{
					CEffects::getInstance()->hintFont("需要斧头才能制造弓和箭", notCompoundHint.x, notCompoundHint.y);
				}
			}
			else if (strcmp(a->getElementName(), "棕榈叶") == 0 && a->getElementNumber() ==3 &&
				strcmp(b->getElementName(), "木棍") == 0 && b->getElementNumber() ==2 ||
				strcmp(a->getElementName(), "木棍") == 0 && a->getElementNumber() == 2
				&& strcmp(b->getElementName(), "棕榈叶") == 0 && b->getElementNumber() ==3)
			{
				if (CResouceManage::getInstance()->findResouce("石斧"))
				{
					com_string = "弓";
					return com_string;
				}
				else
				{
					CEffects::getInstance()->hintFont("需要斧头才能制造弓和箭", notCompoundHint.x, notCompoundHint.y);
				}
			}
			else if (strcmp(a->getElementName(), "弓") == 0 && a->getElementNumber() ==1 &&
				strcmp(b->getElementName(), "箭") == 0 && b->getElementNumber() ==1 ||
				strcmp(a->getElementName(), "箭") == 0 && a->getElementNumber() ==1
				&& strcmp(b->getElementName(), "弓") == 0 && b->getElementNumber() ==1)
			{
				if (CResouceManage::getInstance()->findResouce("石斧"))
				{
					com_string = "弓箭";
					return com_string;
				}
				else
				{
					CEffects::getInstance()->hintFont("需要斧头才能制造弓和箭", notCompoundHint.x, notCompoundHint.y);
				}
			}
			else if (strcmp(a->getElementName(), "榆叶") == 0 && a->getElementNumber() == 3 &&
				strcmp(b->getElementName(), "水") == 0 && b->getElementNumber() == 1 ||
				strcmp(a->getElementName(), "水") == 0 && a->getElementNumber() == 1
				&& strcmp(b->getElementName(), "榆叶") == 0 && b->getElementNumber() == 3)
			{
				com_string = "草药";
				return com_string;
			}

		}
		return NULL;
	}


	void CResourceCompound::draw()
	{
		for (int i = 0; i <3; ++i)
		{
			compoundGroove[i]->draw();
		}

		for (auto iter = waitCompound.begin();iter != waitCompound.end();iter++)
		{
			(*iter)->draw();
		}

		if (compoundResult != NULL)
		{
			compoundResult->draw();
			CEffects::getInstance()->playCompoundAnimate(CompoundLocationIndex[3].x, CompoundLocationIndex[3].y+30, 100, 100);
		}
	}
		

	void CResourceCompound::deleteResultRes()
	{
		if (compoundResult != NULL)
		{
			delete compoundResult;
			compoundResult = NULL;
		}
	}


	void CResourceCompound::compoundMsgProc(HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam)
	{
		for (auto iter = waitCompound.begin();iter != waitCompound.end(); iter++)
		{
			int lastSize = waitCompound.size();
			(*iter)->res->MsgProc(hWnd, uMsg, wParam,lParam);
			int nowtSize = waitCompound.size();

			if(nowtSize!=lastSize)
				break;
		}

		
		if (compoundResult != NULL)
		{
			compoundResult->res->MsgProc(hWnd, uMsg, wParam, lParam);
		}
			//compoundResult->res->MsgProc(hWnd, uMsg, wParam, lParam);
	}
	
	CResource* CResourceCompound::findWaitCompoundRes(char *name)
	{
		for (int i = 0; i < waitCompound.size(); ++i)
		{
			if (strcmp(waitCompound[i]->getElementName(), name) == 0)
			{
				return waitCompound[i];
			}
		}

		return NULL;
	}

	int CResourceCompound::findWaitCompoundResNumber(char *name)
	{
		for (int i = 0; i < waitCompound.size(); ++i)
		{
			if (strcmp(waitCompound[i]->getElementName(), name) == 0)
			{
				return waitCompound[i]->getElementNumber();
			}
		}
		return 0;
	}


	void CResourceCompound::AllMinus()
	{
		for (int i = 0;i < 3;++i)
			isHave[i]=0;


		for (auto iter = waitCompound.begin(); iter != waitCompound.end();)
		{
			CResouceManage::getInstance()->minusResouce((*iter)->getElementName(),(*iter)->getElementNumber());
			(*iter)->setElementNumber(0);
			if((*iter)->getElementNumber() <= 0)
			{
				iter=waitCompound.erase(iter);
			}
			else
			{
				iter++;
			}
			
		}
// 
// 		for (int i = 0;i < waitCompound.size();++i)
// 		{
// 			waitCompound[i]->setElementNumber(waitCompound[i]->getElementNumber() - 1);
// 			
// 			if (waitCompound[i]->getElementNumber() <= 0)
// 			{
// 				waitCompound.remove();
// 			}
// 			else
// 			{
// 				iter++;
// 			}
// 		}

// 		for (auto iter = waitCompound.begin(); iter != waitCompound.end();)
// 		{
// 			if (strcmp((*iter)->getElementName(), Name) == 0)
// 			{
// 				delete(*iter);
// 				waitCompound.erase(iter++);
// 				return;
// 			}
// 			else
// 				iter++;
// 		}
	}

	void CResourceCompound::updateOccupy(int x)
	{
		if (x > 2)
		{
			x = 2;
		}
		isHave[x]=0;
	}

	void CResourceCompound::allwaitCompoundResClear()
	{
		deleteResultRes();
		for (int i = 0;i < 3;++i)
			isHave[i] = 0;
		
		for (auto iter = waitCompound.begin(); iter != waitCompound.end();)
		{
			delete(*iter);
			iter=waitCompound.erase(iter);
		}
	}


	void CResourceCompound::deleteUi(CUI *ui)
	{
		//CResourceCompound::getInstance()->updateOccupy(ui->InWhereCol());
		CResourceCompound::getInstance()->minusWantToCompound(ui->getName(), ui->InWhereCol());
	}


	void CResourceCompound::OK(CUI *ui)
	{
		CResourceCompound::getInstance()->AllMinus();
		CResouceManage::getInstance()->addResouce(ui->getName());
		CResourceCompound::getInstance()->deleteResultRes();
	}



	CResourceCompound::~CResourceCompound()
	{
		
	}
}




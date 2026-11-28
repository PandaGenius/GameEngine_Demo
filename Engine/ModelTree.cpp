#include "Engine.h"

namespace U3D
{
	CModelTree::CModelTree()
	{
	}

	CModelTree::CModelTree(const char *fileName)
	{
		tree = new CModel;
		tree->load(fileName);
		tree->calculateBounds(&minPoint, &maxPoint);
		minPoint *= 0.5;
		maxPoint *= 0.5;
		setAABBCollider(minPoint, maxPoint);
		//setAABBCollider(50, 50, 300,Vector3D(0,0,0));
		//tree->setParent(this);
		setaabbStop(40,40,200, Vector3D(0, 0, 0));
		addElement(tree);

	}
	
	//effects

	void CModelTree::update()
	{
		if (getHitNumber()>7)
		{
			if (!isSaveRight)
			{
				firstRight = Camera::getInstance()->getRight();
				isSaveRight = true;
			}
			
			if (!isDelete)
			{
				fallenAngle++;
				if (fallenAngle >= 80)
				{
					isDelete = true;
					fallenAngle = 78;
					setRotateMatrix(MatrixRotationAxis(firstRight, fallenAngle));
				}
				else
					setRotateMatrix(MatrixRotationAxis(firstRight, fallenAngle)); 
			}
			else if (isDelete)
			{
				if (CResouceManage::getInstance()->haveAdd() == NULL)
				{
					havePick = 1;
					if (getpickUpState() == PICK_OVER)
					{
						if (strcmp(name, "ËÉÊ÷") == 0)
						{
							CResouceManage::getInstance()->addResouce("Ä¾¹÷");
						}
						else if (strcmp(name, "×Øéµ") == 0)
						{
							CResouceManage::getInstance()->addResouce("Ä¾¹÷",3);
							CResouceManage::getInstance()->addResouce("×ØéµÒ¶",rand()%3+4);
						}
						else if (strcmp(name, "Æ»¹ûÊ÷") == 0)
						{
							CResouceManage::getInstance()->addResouce("Æ»¹û",rand()%7+1);
							CResouceManage::getInstance()->addResouce("Ä¾¹÷", rand()%7+1);
						}
						else if (strcmp(name, "ÓÜÊ÷") == 0)
						{
							CResouceManage::getInstance()->addResouce("Ä¾¹÷",rand()%6+1);
							CResouceManage::getInstance()->addResouce("ÓÜÒ¶", rand()%2+4);
						}
						Release();
					}
				}
			}
			else
			{
				CEffects::getInstance()->hintFont(CResouceManage::getInstance()->haveAdd(),640,480);
			}
		}

	}

	CModelTree::~CModelTree()
	{
	}
}
#include "Engine.h"

namespace U2D
{
	CScene::CScene()
	{
		setAnchor(0, 0);
		CTextureManager::getInstance()->resetRef();
		CCSpxManager::getInstance()->resetRef();

		tishi = new CUI_Label("上下左右移动，X攻击..", "宋体", 20);

		PosInfo = new CUI_Label("当前坐标:0.0", "宋体", 20);
		CurrentMode = new CUI_Label("当前模式:", "宋体", 20);
		FPS = new CUI_Label("FPS:", "宋体", 20);

		PosInfo->setPosition(0, 50);
		CurrentMode->setPosition(0, 100);
		FPS->setPosition(0, 150);
		tishi->setColor(255, 0, 0);
		addUI(tishi);
		addUI(FPS);
		addUI(PosInfo);
		addUI(CurrentMode);
	}

	void CScene::_update()
	{
		CobjectManage::_update();
		update(); //多态
	}

	void CScene::_draw()
	{
		if (visible == false)
			return;

		//计算从局部到全局的转换矩阵
		Matrix3 scaleMatrix;
		Matrix3 rotateMatrix;
		Matrix3 transMatrix;
		Matrix3 offsetMatrix;//偏移矩阵

		float win_wid = CPlateForm::getInstance()->Get_win_width();
		float win_hei = CPlateForm::getInstance()->Get_win_height();
		offsetMatrix.Translate(-win_wid*anchor.x, -win_hei*anchor.y);
		scaleMatrix.Scale(scale.x, scale.y);//放缩
		if (flip == true)//水平翻转
			scaleMatrix._11 *= -1;
		rotateMatrix.Rotate(angle);//旋转

		transMatrix.Translate(pos.x, pos.y);//平移
		local_matrix = scaleMatrix*rotateMatrix*transMatrix;
		world_matrix = offsetMatrix*local_matrix;
		world_color = local_color;

		
		CobjectManage::_draw();//绘制场景元素
		CUI_Manage::_draw();//绘制UI


		MouseData data;
		if (Input::getMouseMove(/*MouseCode::Moving, */&data));
		{
			PosInfo->setString("当前坐标:%d %d", data.mousePos.x, data.mousePos.y);
		}
		if (CPlateForm::getInstance()->getGameMode()==EDITMODE)
			CurrentMode->setString("编辑模式");
		else
			CurrentMode->setString("正常模式");

		FPS->setString("FPS:%f", CPlateForm::getInstance()->getFPS());


		if (CPlateForm::getInstance()->getGameMode() == EDITMODE)
		{
			static Cobject *target = NULL;
			list<Cobject*>::iterator iter;
			for (iter = objectListEditor.begin(); iter != objectListEditor.end(); iter++)
			{
				MouseData data;
				if (Input::getMouseDown(MouseCode::LButton, &data))
				{
					Cobject *obj = *iter;
					Vector2 point = Vector2(data.mousePos.x, data.mousePos.y);
					if (Collider::Intersects(point, obj->getBoundBox()))
					{
						target = obj;
						break;
					}
				}
			}
			if (target)
			{
				if (Input::getMouseUp(MouseCode::LButton))
				{
					target = NULL;
				}
				MouseData data;
				if (Input::getMouse(MouseCode::LButton, &data))
				{
					target->setPosition(target->getPosition().x + data.delta.x,
						target->getPosition().y + data.delta.y);
				}
			}//以下保存

			if (Input::getKeyDown('\r'))
			{
				FILE *file = fopen(filePath, "r");
				file = fopen(filePath, "w");	//写入
				if (filePath != NULL)
					MessageBox(CPlateForm::getInstance()->getHwnd(), L"保存成功", L"成功", NULL);
				else
					return;

				for (auto iter = objectListEditor.begin(); iter != objectListEditor.end(); iter++)
				{
					char temp[255];
					Cobject *obj = *iter;
					//可见,深度 位置 缩放 角度 颜色
					//0 0 {100, 100} {2, 2} 45 {255, 255, 0, 255}
					sprintf(temp, "%d %d {%f,%f} {%f,%f} %f {%f,%f,%f,%f}\n",
						obj->isVisible(),
						obj->getZorder(),
						obj->getPosition().x, obj->getPosition().y,
						obj->getScaleX(),
						obj->getScaleY(),
						obj->getAngle(),
						obj->getlocalColor().r, obj->getlocalColor().g, obj->getlocalColor().b, obj->getlocalColor().a);
					fputs(temp, file);
				}
			}

			MouseData mouseData;
			if (Input::getMouse(MouseCode::RButton, &mouseData))
			{
				if (Input::getMouseWheel(&mouseData))
				{
					for (auto iter = objectListEditor.begin(); iter != objectListEditor.end(); iter++)
					{
						if (Collider::Intersects
						(Vector2(mouseData.mousePos.x, mouseData.mousePos.y), (*iter)->getBoundBox()))
						{
							if (mouseData.scroll == -120)
								(*iter)->setScale((*iter)->getScaleX() - 0.1, (*iter)->getScaleY() - 0.1);

							if (mouseData.scroll == 120)
								(*iter)->setScale((*iter)->getScaleX() + 0.1, (*iter)->getScaleY() + 0.1);
						}
					}
				}
			}

			else if (Input::getMouseWheel(&mouseData))
			{
				for (auto iter = objectListEditor.begin(); iter != objectListEditor.end(); iter++)
				{
					if (Collider::Intersects
					(Vector2(mouseData.mousePos.x, mouseData.mousePos.y), (*iter)->getBoundBox()))
					{
						if (mouseData.scroll == -120)
						{
							(*iter)->setAngle((*iter)->getAngle() + 10);

						}
						else
							(*iter)->setAngle((*iter)->getAngle() - 10);
					}

				}
			}



		}
	}

	void CScene::dataLoad(char *txtName)
	{
		objectListEditor = objectList;

		sprintf(filePath, "temp/%s.txt", txtName);
		FILE *file = fopen(filePath, "r");
		if (file == NULL)		//没有的话就在工作目录创建一个文件
		{
			_mkdir("temp");
			file = fopen(filePath, "w");	//写入
			list<Cobject*>::iterator iter;			//把所有的对象都写入
			for (iter = objectListEditor.begin(); iter != objectListEditor.end(); iter++)
			{
				char temp[255];
				Cobject *obj = *iter;
				//可见,深度 位置 缩放 角度 颜色
				//0 0 {100, 100} {2, 2} 45 {255, 255, 0, 255}
				sprintf(temp, "%d %d {%f,%f} {%f,%f} %f {%f,%f,%f,%f}\n",
					obj->isVisible(),
					obj->getZorder(),
					obj->getPosition().x, obj->getPosition().y,
					obj->getScaleX(),
					obj->getScaleY(),
					obj->getAngle(),
					obj->getlocalColor().r, obj->getlocalColor().g, obj->getlocalColor().b, obj->getlocalColor().a);
				fputs(temp, file);
			}
		}
		else						//如果有的话就读取
		{
			file = fopen(filePath, "r");
			list<Cobject*>::iterator iter;
			for (iter = objectListEditor.begin(); iter != objectListEditor.end(); iter++)
			{
				char temp[255];
				Cobject *obj = *iter;
				//可见,深度 位置 缩放 角度 颜色
				//0 0 {100, 100} {2, 2} 45 {255, 255, 0, 255}
				fscanf_s(file, "%d %d {%f,%f} {%f,%f} %f {%f,%f,%f,%f}\n",  //把记事本里的都写到对象里面去
					&obj->visible,
					&obj->zOrder,
					&obj->pos.x, &obj->pos.y,
					&obj->scale.x,
					&obj->scale.y,
					&obj->angle,
					&obj->local_color.r, &obj->local_color.g, &obj->local_color.b, &obj->local_color.a);
			}

		}
		fclose(file);   //最后关闭文件
	}

	CScene::~CScene()
	{
		CTextureManager::getInstance()->releaseRef();
		CCSpxManager::getInstance()->releaseRef();
	}

}
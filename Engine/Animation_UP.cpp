#include "Engine.h"

namespace U2D
{

	CAnimation_UP::CAnimation_UP()
	{
	}

	CAnimation_UP::CAnimation_UP(char * FileName, int sNum, int eNum, char*type)
	{
		for (int i = sNum; i <= eNum; i++)
		{
			char _temp[50];
			sprintf_s(_temp, 50, "%s%d%s", FileName, i, type);
			CCTexture *pic = CTextureManager::getInstance()->addTexture(_temp);
			pic_list.push_back(pic);
			SetRect(&srcRect, 0, 0, pic->getWidth(), pic->getHeight());
		}

		this->PicNum = (eNum - sNum) + 1;
		startIndex = 0;
		endIndex = pic_list.size();
		endIndex--;
		curIndex = startIndex;
		frameWidth = srcRect.right - srcRect.left;
		frameHeight = srcRect.bottom - srcRect.top;
		isPlaying = true;
		isLoop = true;
		frameSpeed = 10;
		frameTimer = 0;
	}

	UINT CAnimation_UP::getFrameCount()
	{

		return 0;
	}


	void CAnimation_UP::draw()
	{
		if (isPlaying)
		{
			if (frameTimer++%frameSpeed == 0)
			{
				if (curIndex == startIndex)
				{
				}
				curIndex++;
				if (curIndex == pic_list.size())
				{
					if (isLoop)
					{
						curIndex = startIndex;
					}
					else
					{
						isPlaying = false;
						curIndex = endIndex;
					}
				}

			}

		}
		pTexture = pic_list[curIndex];
		CPicture::draw();

	}


	RECT CAnimation_UP::getBoundBox()
	{
		int wid = srcRect.right - srcRect.left;
		int hei = srcRect.bottom - srcRect.top;
		Vector2 ver[4];
		ver[0] = Vector2(-wid*anchor.x, -hei*anchor.y);
		ver[1] = Vector2(wid*(1 - anchor.x), -hei*anchor.y);
		ver[2] = Vector2(wid*(1 - anchor.x), hei*(1 - anchor.y));
		ver[3] = Vector2(-wid*anchor.x, hei*(1 - anchor.y));

		RECT dst = { 9999,9999,-9999,-9999 };
		for (int i = 0; i < 4; i++)
		{
			Vec2TransformCoord(ver[i], ver[i], world_matrix);
			if (dst.left > ver[i].x)
				dst.left = ver[i].x;
			if (dst.top > ver[i].y)
				dst.top = ver[i].y;
			if (dst.right < ver[i].x)
				dst.right = ver[i].x;
			if (dst.bottom < ver[i].y)
				dst.bottom = ver[i].y;
		}
		return dst;

	}


	CAnimation_UP::~CAnimation_UP()
	{

	}

}
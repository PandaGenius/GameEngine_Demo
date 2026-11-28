#include "Engine.h"

namespace U2D
{
	CAnimate::CAnimate(char *fileName, UINT rows, UINT cols)
		:CPicture(fileName)
	{
		strcmp(this->name, fileName);
		this->rows = rows;
		this->cols = cols;
		isPlaying = true;
		isLoop = true;
		frameSpeed = 10;
		frameWidth = pTexture->getWidth() / cols;
		frameHeight = pTexture->getHeight() / rows;
		startIndex = 0;
		endIndex = rows*cols - 1;
		curIndex = startIndex;
	}

	CAnimate::CAnimate(CCTexture *tex, UINT rows, UINT cols)
		:CPicture(tex)
	{
		strcmp(this->name, tex->getName());
		this->rows = rows;
		this->cols = cols;
		isPlaying = true;
		isLoop = true;
		frameSpeed = 10;
		frameWidth = tex->getWidth() / cols;
		frameHeight = tex->getHeight() / rows;
		startIndex = 0;
		endIndex = rows*cols - 1;
		curIndex = startIndex;
	}


	void CAnimate::setMovementEventCallFunc(animate_selector fun_movementEvent)
	{
		this->listener_movementEvent = fun_movementEvent;
	}


	void CAnimate::draw()
	{
		if (isPlaying)
		{
			if (frameTimer++%frameSpeed == 0)
			{
				if (curIndex == startIndex)
				{
					if (listener_movementEvent)
					{
						if (parent != NULL)
						{
							(parent->*listener_movementEvent)(this, MovementEvent::START);
						}
						else
							(parent->*listener_movementEvent)(this, MovementEvent::START);
					}
				}

				if (curIndex == endIndex + 1)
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

					if (listener_movementEvent)
					{
						if (parent != NULL)
						{
							if (parent != NULL)
							{
								(parent->*listener_movementEvent)(this, MovementEvent::COMPLETE);
							}
							else
								(parent->*listener_movementEvent)(this, MovementEvent::COMPLETE);
						}
					}

				}

				(&srcRect,
					curIndex%cols*frameWidth,
					curIndex / cols*frameHeight,
					(curIndex%cols + 1)*frameWidth,
					(curIndex / cols + 1)*frameHeight);
				curIndex++;
			}

		}
		CPicture::draw();
	}

	void CAnimate::all_Anchor_0_0()
	{

	}


	void CAnimate::all_Anchor_05_05()
	{

	}


}
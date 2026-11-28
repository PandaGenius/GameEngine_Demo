#include "Engine.h"

namespace U3D
{
	Button::Button()
	{
	}

	Button::Button(Vector2 point[4])
	{
		m_bPressed = false;
		m_bMouseIn = false;

		normalTexture = NULL;
		mouseInTexture = NULL;
		pressTexture = NULL;

		for (int i = 0; i < 4; i++)
		{
			cornerPoint[i] = point[i];
		}

	}

	Button::Button(char *normalImage)
	{
		m_bPressed = false;
		m_bMouseIn = false;

		normalTexture = CTextureManager::getInstance()->addTexture(normalImage);
		int wid = normalTexture->getWidth();
		int hei = normalTexture->getHeight();
		cornerPoint[0] = Vector2(-wid*anchor.x,-hei*anchor.y);
		cornerPoint[1] = Vector2(-wid*anchor.x, hei*( - anchor.y));
		cornerPoint[2] = Vector2(wid*(1 - anchor.x),hei*(1 - anchor.y));
		cornerPoint[3] = Vector2(wid*(1 - anchor.x),-hei*anchor.y);

		mouseInTexture = normalTexture;
		pressTexture = mouseInTexture;

	}

	Button::Button(char *normalImage, char *pressImage)
	{
		m_bPressed = false;
		m_bMouseIn = false;

		normalTexture = CTextureManager::getInstance()->addTexture(normalImage);
		int wid = normalTexture->getWidth();
		int hei = normalTexture->getHeight();
		cornerPoint[0] = Vector2(-wid*anchor.x, -hei*anchor.y);
		cornerPoint[1] = Vector2(-wid*anchor.x, hei*(1 - anchor.y));
		cornerPoint[2] = Vector2(wid*(1 - anchor.x), hei*(1 - anchor.y));
		cornerPoint[3] = Vector2(wid*(1 - anchor.x), -hei*anchor.y);

		mouseInTexture = normalTexture;
		pressTexture = CTextureManager::getInstance()->addTexture(pressImage);

	}

	Button::Button(char *normalImage, char *mouseInImage, char *pressImage)
	{
		m_bPressed = false;
		m_bMouseIn = false;

		normalTexture = CTextureManager::getInstance()->addTexture(normalImage);
		int wid = normalTexture->getWidth();
		int hei = normalTexture->getHeight();
		cornerPoint[0] = Vector2(-wid*anchor.x, -hei*anchor.y);
		cornerPoint[1] = Vector2(-wid*anchor.x, hei*(1 - anchor.y));
		cornerPoint[2] = Vector2(wid*(1 - anchor.x), hei*(1 - anchor.y));
		cornerPoint[3] = Vector2(wid*(1 - anchor.x), -hei*anchor.y);

		mouseInTexture = CTextureManager::getInstance()->addTexture(mouseInImage);
		pressTexture = CTextureManager::getInstance()->addTexture(pressImage);

	}

	void Button::draw()
	{
		if (visible == false)
			return;

		/*if(m_bMouseIn)
			Gizmo::drawGLPolygon(goly, sColor(1,0,1,1));
		else if(!m_bMouseIn)
			Gizmo::drawGLPolygon(goly, sColor(1,1,1,1));*/
		
		//计算从局部到全局的转换矩阵
		Matrix3D scaleMatrix;
		Matrix3D rotateMatrix;
		Matrix3D transMatrix;

		//放缩
		scaleMatrix.Scale(scale.x, scale.y, scale.z);
		//水平翻转
		if (flip == true)
			scaleMatrix._11 *= -1;
		//旋转
		Matrix3D tempx, tempy;
		tempy.YRotate(angle.y);
		tempx.XRotate(angle.x);
		rotateMatrix.ZRotate(angle.z);
		rotateMatrix = tempy*tempx*rotateMatrix;

		//平移
		transMatrix.Translate(pos.x, pos.y, pos.z);
		local_matrix = scaleMatrix*rotateMatrix*transMatrix;
		if (parent == NULL)
		{
			world_color = local_color;
			world_matrix = local_matrix;
		}
		else
		{
			sColor col = parent->getWorldColor();
			world_color.r = local_color.r*col.r;
			world_color.g = local_color.g*col.g;
			world_color.b = local_color.b*col.b;
			world_color.a = local_color.a*col.a;
			world_matrix = local_matrix*parent->getWorldMatrix();
		}

		if (m_bPressed)
		{
			currentTexture = pressTexture;
		}
		else if (m_bMouseIn)
		{
			currentTexture = mouseInTexture;
		}
		else
		{
			currentTexture = normalTexture;
		}

		glPushMatrix();
		glViewport(0, 0, _WINDOW_WID_, _WINDOW_HEI_);
		glMatrixMode(GL_PROJECTION);					// 选择投影矩阵
		glLoadIdentity();
		gluOrtho2D(0, _WINDOW_WID_, _WINDOW_HEI_, 0);
		glMatrixMode(GL_MODELVIEW);

		glLoadIdentity();
		glColor4fv(world_color.color);
		glLoadMatrixf(world_matrix.mat);

		glEnable(GL_TEXTURE_2D);
		glEnable(GL_BLEND);
		glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
		glBindTexture(GL_TEXTURE_2D, currentTexture->getTextureID());
		
		glBegin(GL_TRIANGLE_STRIP);
		
		int wid = 0;
		int hei = 0;

		if (ratioMode == 0)
		{
			wid = ratio*currentTexture->getWidth();
			hei = ratio*currentTexture->getHeight();
		}
		else if (ratioMode == 1)
		{
			wid = ratio*width;
			hei = ratio*height;
		}
		
		cornerPoint[0] = Vector2(-wid*anchor.x, -hei*anchor.y);
		cornerPoint[1] = Vector2(-wid*anchor.x, hei*(1 - anchor.y));
		cornerPoint[2] = Vector2(wid*(1 - anchor.x), hei*(1 - anchor.y));
		cornerPoint[3] = Vector2(wid*(1 - anchor.x), -hei*anchor.y);

		Vector2 ver[4];

		for (int i = 0; i < 4; i++)
		{
			ver[i] = Vec3TransformCoord(world_matrix, cornerPoint[i]);
		}
		goly.Set(ver, 4);
		glTexCoord2f(0, 1);		glVertex2f(-wid*anchor.x, -hei*anchor.y);
		glTexCoord2f(0, 0);		glVertex2f(-wid*anchor.x, hei*(1 - anchor.y));
		glTexCoord2f(1, 1);		glVertex2f(wid*(1 - anchor.x), -hei*anchor.y);
		glTexCoord2f(1, 0);		glVertex2f(wid*(1 - anchor.x), hei*(1 - anchor.y));
		glEnd();
		glDisable(GL_BLEND);
		glDisable(GL_TEXTURE_2D);

		CPlateForm::getInstance()->select3DSpace();
		glColor4f(1.0f,1.0f,1.0f,1.0f);
		glPopMatrix();
	}



	bool Button::MsgProc(HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam)
	{
		if (visible == false)
			return false;

		switch (uMsg)
		{
		case WM_LBUTTONDOWN:
		{
			Vector2 mousePos = Vector2(LOWORD(lParam), HIWORD(lParam));

			if (Collider::Intersects(mousePos, goly))
			{
				m_bPressed = true;
				//鼠标移动出客户区，你也可以接受到鼠标消息
				SetCapture(hWnd);
				ratio = 1.5f;
				return true;
			}
		}
		break;
		case WM_MOUSEMOVE:
		{
			Vector2 mousePos = Vector2(LOWORD(lParam), HIWORD(lParam));
			if (Collider::Intersects(mousePos, goly))
			{
				if (m_bPressed == false)
				{
					m_bMouseIn = true;
				}
				return true;
			}
			else
			{
				m_bPressed = false;
				m_bMouseIn = false;
				//必须与SetCapture配对
				ReleaseCapture();
			}
		}break;
		case WM_LBUTTONUP:
		{
			Vector2 mousePos = Vector2(LOWORD(lParam), HIWORD(lParam));
			if (m_bPressed == true)
			{
				m_bPressed = false;
				//必须与SetCapture配对
				ReleaseCapture();
				ratio = 1.0;
				if (Collider::Intersects(mousePos, goly))
				{
					// 鼠标弹起时发送消息
					sendEvent(Event::MOUSE_UP);
					return true;
				}

			}
		}break;
	}
		
		return false;
}


	Button::~Button()
	{
	}
}
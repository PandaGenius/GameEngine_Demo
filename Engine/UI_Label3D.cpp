#include "Engine.h"

namespace U3D
{
	CUI_Label::CUI_Label()
	{
	}


	CUI_Label::CUI_Label(const char *string, const char *fontName, float fontSize)
	{
	
		HDC hdc = CPlateForm::getInstance()->getHdc();
		HFONT font;

		font = CreateFont(-fontSize, 0, 0, 0, FW_BOLD, false, false, false, ANSI_CHARSET, OUT_TT_ONLY_PRECIS,
			CLIP_DEFAULT_PRECIS, ANTIALIASED_QUALITY, FF_DONTCARE | DEFAULT_PITCH, CUser::getInstance()->CharToWchar(fontName));
		_base = glGenLists(96);

		HFONT oldfont = (HFONT)SelectObject(hdc, font);
		wglUseFontBitmaps(hdc, 32, 96, _base);
		SelectObject(hdc, oldfont);
		DeleteObject(font);

		m_fontSize = fontSize;
		m_string = string;
	}

	void CUI_Label::draw()
	{
		int len, i;
		wchar_t* wstring;
		HDC hDC = CPlateForm::getInstance()->getHdc();; //获取显示设备

		if (visible == false)
			return;

		CPlateForm::getInstance()->select2DSpace();
		glPushMatrix(); 
		//计算从局部到全局的转换矩阵
		Matrix3D scaleMatrix;
		Matrix3D rotateMatrix;
		Matrix3D transMatrix;

		scaleMatrix.Scale(scale.x, scale.y, scale.z);//放缩

		if (flip == true)					//水平翻转
			scaleMatrix._11 *= -1;

		Matrix3D tempx, tempy;
		tempy.YRotate(angle.y);
		tempx.XRotate(angle.x);
		rotateMatrix.ZRotate(angle.z);
		rotateMatrix = tempy*tempx*rotateMatrix;

		transMatrix.Translate(pos.x, pos.y,pos.z);//平移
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
	
		glPushAttrib(GL_LIST_BIT);
		glColor4fv(world_color.color);
		glDisable(GL_TEXTURE_2D);
		glRasterPos3f(pos.x, pos.y + m_fontSize, pos.z);

		len = 0;
		for (i = 0; m_string[i] != '\0'; ++i)	//计算字符的个数
		{
			if (IsDBCSLeadByte(m_string[i]))	//如果是双字节字符的（比如中文字符），两个字节才算一个字符
				++i;							//否则一个字节算一个字符
			++len;
		}
		wstring = (wchar_t*)malloc((len + 1) * sizeof(wchar_t));//将混合字符转化为宽字符
		MultiByteToWideChar(CP_ACP, MB_PRECOMPOSED, m_string.c_str(), -1, wstring, len);
		wstring[len] = L' ';// 只是转义符,它本身的类型是wchar_t

		for (i = 0; i < len; ++i)  // 逐个输出字符
		{
			wglUseFontBitmapsW(hDC, wstring[i], 1, _base);
			glCallList(_base);
		}

		glColor3f(1, 1, 1);
		glPopAttrib(); 
		glPopMatrix();
		CPlateForm::getInstance()->select3DSpace();
		free(wstring);// 回收所有临时资源
		glDeleteLists(_base, 1);

	}


	void CUI_Label::drawDebug()
	{
		int len, i;
		wchar_t* wstring;
		HDC hDC = CPlateForm::getInstance()->getHdc();; //获取显示设备

		if (visible == false)
			return;

		glPushMatrix();
		//计算从局部到全局的转换矩阵
		Matrix3D scaleMatrix;
		Matrix3D rotateMatrix;
		Matrix3D transMatrix;


		scaleMatrix.Scale(scale.x, scale.y, scale.z);//放缩

		if (flip == true)					//水平翻转
			scaleMatrix._11 *= -1;

		rotateMatrix.YRotate(angle.y);//y旋转
		rotateMatrix.XRotate(angle.x);//x旋转
		rotateMatrix.ZRotate(angle.z);//z旋转

		transMatrix.Translate(pos.x, pos.y, pos.z);//平移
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


		glPushAttrib(GL_LIST_BIT);
		glColor4fv(world_color.color);
		glDisable(GL_LIGHTING);
		glDisable(GL_BLEND);
		glDisable(GL_TEXTURE_2D);
		glRasterPos3f(pos.x, pos.y + m_fontSize, pos.z);


		len = 0;

		for (i = 0; m_string[i] != '\0'; ++i)	//计算字符的个数
		{
			if (IsDBCSLeadByte(m_string[i]))	//如果是双字节字符的（比如中文字符），两个字节才算一个字符
				++i;							//否则一个字节算一个字符
			++len;
		}

		wstring = (wchar_t*)malloc((len + 1) * sizeof(wchar_t));//将混合字符转化为宽字符
		MultiByteToWideChar(CP_ACP, MB_PRECOMPOSED, m_string.c_str(), -1, wstring, len);
		wstring[len] = L' ';// 只是转义符,它本身的类型是wchar_t

		for (i = 0; i < len; ++i)  // 逐个输出字符
		{
			wglUseFontBitmapsW(hDC, wstring[i], 1, _base);
			glCallList(_base);
		}

		glColor4f(1,1,1,1);
		glPopAttrib();
		glPopMatrix();
		
		free(wstring);// 回收所有临时资源
		glDeleteLists(_base, 1);
	}


	void CUI_Label::setString(char* string,...)
	{
		char temp[255];
		m_string = "";

		va_list ap;
		va_start(ap, string);

		while (0 != *string)
		{
			if ('%' != *string)
			{
				m_string += *string;
			}
			else
			{
				switch (*++string)
				{
				case 'd':
				{
					int val = va_arg(ap, int);
					_itoa(val, temp, 10);
					m_string += temp;
				}
				break;
				case 'c':
				{
					char val = va_arg(ap, char);
					m_string += val;
				}
				break;
				case 's':
				{
					char *str = va_arg(ap, char*);
					m_string += str;
				}
				break;
				case 'f':
				case '.':
				{
					double val = va_arg(ap, double);
					char fmt[10];
					char *lp = fmt;
					*lp++ = '%';
					while (*string != 'f')
					{
						*lp++ = *string++;
					}
					*lp++ = 'f';
					*lp = 0;
					sprintf(temp, fmt, val);
					m_string += temp;
				}
				break;
				case 'x':
				{
					int val = va_arg(ap, int);
					_itoa(val, temp, 16);
					m_string += temp;
				}
				break;
				default:
					break;
				}
			}
			string++;
		}

		va_end(ap);
	}

	void CUI_Label::drawCNString(const char* str)
	{
		int len, i;
		wchar_t* wstring;
		HDC hDC = CPlateForm::getInstance()->getHdc();; //获取显示设备
		GLuint list = glGenLists(1); //申请1个显示列表
									 //计算字符的个数
									 //如果是双字节字符的（比如中文字符），两个字节才算一个字符
									 //否则一个字节算一个字符
		len = 0;
		for (i = 0; str[i] != '\0'; ++i)
		{
			if (IsDBCSLeadByte(str[i]))
				++i;
			++len;
		}


		wstring = (wchar_t*)malloc((len + 1) * sizeof(wchar_t));// 将混合字符转化为宽字符
		MultiByteToWideChar(CP_ACP, MB_PRECOMPOSED, str, -1, wstring, len);
		wstring[len] = L' ';// 只是转义符,它本身的类型是wchar_t

		for (i = 0; i < len; ++i)  // 逐个输出字符
		{
			wglUseFontBitmapsW(hDC, wstring[i], 1, list);
			glCallList(list);
		}

		free(wstring);// 回收所有临时资源
		glDeleteLists(list, 1);
	}


	void CUI_Label::destoryStr()
	{
		//for (int i = 0; i < wcslen(wstring); ++i)
		//{
		//	//wglUseFontBitmapsW(hDC, wstring[i], 1, _base);
		//	//glCallList(_base);
		//	wstring[i] = '\0';
		//}
	}



	//这个函数的用法比较简单，只要了解了wglUseFontBitmapsW()函数就很容易明白了。调用方法如下：
	//
	//glColor3f(1.0f, 1.0f, 0.0f);  // 颜色
	//glRasterPos2f(-0.7f, -0.1f);  // 位置
	//drawCNString(“中国汉字”);
	//

	CUI_Label::~CUI_Label()
	{
		glDeleteLists(_base, 96);
	}

}

#pragma once

namespace U3D
{
typedef char *  va_list;
#define va_start(ap,v)  ( ap = (va_list)&v + _INTSIZEOF(v) )
#define va_arg(ap,t)    ( *(t *)((ap += _INTSIZEOF(t)) - _INTSIZEOF(t)) )
#define va_end(ap)      ( ap = (va_list)0 )

	class CUI_Label :public CUI
	{
	private:
		GLuint _base;
		UINT m_fontSize;
		string m_string;
		//wchar_t* wstring;
	
	public:
		CUI_Label(const char *string, const char *fontName, float fontSize);
		void setString(char* string, ...);
		void drawCNString(const char *str);
		void draw();
		void drawDebug();
		void destoryStr();

		CUI_Label();
		~CUI_Label();
	};

}

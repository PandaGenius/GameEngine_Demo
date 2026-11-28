#include "Engine.h"

CUser* CUser::instance=NULL;
CUser::CUser()
{
	m_char = NULL;
	m_wchar = NULL;
}

char* CUser::WcharToChar(const wchar_t* wc)
{
	Release();
	int len = WideCharToMultiByte(CP_ACP, 0, wc, wcslen(wc), NULL, 0, NULL, NULL);
	m_char = new char[len + 1];
	WideCharToMultiByte(CP_ACP, 0, wc, wcslen(wc), m_char, len, NULL, NULL);
	m_char[len] = '\0';
	return m_char;
}

wchar_t* CUser::CharToWchar(const char* c)
{
	Release();
	int len = MultiByteToWideChar(CP_ACP, 0, c, strlen(c), NULL, 0);
	m_wchar = new wchar_t[len + 1];
	MultiByteToWideChar(CP_ACP, 0, c, strlen(c), m_wchar, len);
	m_wchar[len] = '\0';
	return m_wchar;
}



char *CUser::D_SpecialChar(char *ch)
{
	//有几个字符与输入法有关；

	//const char *punc = ":@#$%^&*()_+=";

	int len = strlen(ch);

	char *str =new char[len+1];;

	int j = 0;
	for (int i = 0; i < len; ++i)
	{
		if (ch[i] != ':')
		{
			str[j++] = ch[i];
		}
	}
	str[j] = '\0';


	return str;
}

char* CUser::exclude_number(char *ch)
{
	const char *e = "0123456789";
	int eLen=strlen(e);//要排除的字符数字的长度

	
	int len = strlen(ch);
	char *str = new char[len + 1];

	int j = 0;

	for (int i = 0; i < len; ++i)
	{
		for (int k = 0;k < eLen;++k)
		{
			if (ch[i] ==e[k])
				break;
			if (k == eLen-1)
			{
				str[j++] = ch[i];
			}
		}
	
	}
	str[j] = '\0';

	return str;
}


char* CUser::reserve_number(char *ch)
{
	const char *e = "0123456789";
	int eLen = strlen(e);//要排除的字符数字的长度

	int len = strlen(ch);
	char *str = new char[len + 1];

	int j = 0;

	for (int i = 0; i < len; ++i)
	{
		for (int k = 0;k < eLen;++k)
		{
			if (ch[i] == e[k])
			{
				str[j++] = ch[i];
				break;
			}
		}

	}
	str[j] = '\0';

	return str;
}

void CUser::Release()
{
	if (m_char)
	{
		delete m_char;
		m_char = NULL;
	}
	if (m_wchar)
	{
		delete m_wchar;
		m_wchar = NULL;
	}
}

CUser::~CUser()
{
}

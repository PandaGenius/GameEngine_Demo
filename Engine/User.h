#pragma once

class CUser
{
	static CUser *instance;
public:
	CUser();
	static CUser*getInstance()
	{
		if (instance == NULL)
		{
			instance = new CUser;
		}
		return instance;
	}
	virtual~CUser();
	 char* WcharToChar(const wchar_t* wc);//宽字节转单字节    
	 wchar_t* CharToWchar(const char* c); //单字节转宽字节    
	 char *D_SpecialChar(char *ch);//删除冒号
	 char *exclude_number(char *ch);//剔除数字
	 char *reserve_number(char *ch);//保留数字

	 void Release();//释放资源    
private:
	char* m_char;
	wchar_t* m_wchar;
};


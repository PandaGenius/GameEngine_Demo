// GLFont.h: interface for the CGLFont class.

//#if !defined(AFX_GLFONT_H__88F1F000_50F5_452A_B95E_60ED83712FA5__INCLUDED_)
//#define AFX_GLFONT_H__88F1F000_50F5_452A_B95E_60ED83712FA5__INCLUDED_
//
//#if _MSC_VER > 1000
//#pragma once
//#endif // _MSC_VER > 1000

class CGLFont  
{
	static CGLFont*instance;
	HFONT	hFontAr[6];
	HFONT hFont; //字体句柄
public:
	static CGLFont*getInstance();

	//3D字体
	void entext(float x, float y, string str, HFONT hFont, sColor color);//平面字，不能写中文
	void c3dtext(ATL::CString str,HFONT hFont,float z);
	void Printfc3d(ATL::CString strText,HFONT hFont,float z=0.05f);
	
	CGLFont();
	virtual ~CGLFont();
protected:
	
};

//#endif // !defined(AFX_GLFONT_H__88F1F000_50F5_452A_B95E_60ED83712FA5__INCLUDED_)

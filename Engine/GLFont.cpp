// GLFont.cpp: implementation of the CGLFont class.
//
//////////////////////////////////////////////////////////////////////
#include "Engine.h"
//#include"afxwin.h"
#include"atlstr.h"

//#ifdef _DEBUG
//#undef THIS_FILE
//static char THIS_FILE[] = __FILE__;
//#define new DEBUG_NEW
//#endif
//////////////////////////////////////////////////////////////////////
//unsigned int Base;
//////////////////////////////////////////////////////////////////////
//font
 //CGLFont m_myfont;
CGLFont*CGLFont::instance;

CGLFont::CGLFont()
{
}

CGLFont*CGLFont::getInstance()
{
	if (instance == NULL)
	{
		instance = new CGLFont;
	}

	return instance;
}

void CGLFont::entext( float x,float y, string str, HFONT hFont,sColor color) //平面字符显示，不支持汉字。
{ 	HDC hdc = wglGetCurrentDC();        //获取设置场景
	SelectObject(hdc, hFont);           //设置字体
	unsigned int Base = glGenLists(96); //创建大小为96显示列表,存放字符位图
	wglUseFontBitmaps(hdc, 32, 96,Base);//创建位图字体
	glDisable(GL_TEXTURE_2D);           //不使用贴图
	glDisable(GL_LIGHTING);             //不使用光照
	glPushAttrib(GL_LIST_BIT);          //保存显示列表位属性
	glColor3fv(color.color);                   //颜色
	glRasterPos2f(x/100, y/100);        //平面定位
	glListBase(Base - 32);          //从显示列表开始
	glCallLists(strlen(str.c_str()), GL_UNSIGNED_BYTE, str.c_str()); //绘制显示列表
	glPopAttrib();                      //恢复显示列表属性
	glEnable(GL_LIGHTING);              //使用贴图
	glEnable(GL_TEXTURE_2D);            //使用光照
	glDeleteLists(Base, 96);            //删除显示列表
	//c3dtext("asas", reinterpret_cast<HFONT>("宋体"), 1);
}

//////////////////////////////////////////////////////////////////
void CGLFont::c3dtext(ATL::CString str,HFONT hFont,float z)// 3D文字显示,支持汉字。
{	 
	glDisable(GL_TEXTURE_2D);     // 关闭贴图
	glDisable(GL_LIGHTING);       // 关闭光照
	Printfc3d(str/*"立体汉字"*/,hFont,z);// 调用3D文字显示
	glEnable(GL_LIGHTING);        // 使用光照
	glEnable(GL_TEXTURE_2D);      // 使用贴图
}

void CGLFont::Printfc3d(ATL::CString strText,HFONT hFont,float z)
{	HDC hdc = wglGetCurrentDC(); //当前设备场景
	HFONT hOldFont=(HFONT)::SelectObject(hdc,hFont);//将字体选入场景
	UCHAR * pChar=(UCHAR*)strText.GetBuffer(strText.GetLength());//定义字符串长度
	int   nListNum;                                 //显示列表
	DWORD dwChar;                                   //字符指针
	GLYPHMETRICSFLOAT pgmf[1];                      //轮廓字体字符集的信息
	glPushMatrix();                                 //压入堆栈
	for(int i = 0; i < strText.GetLength(); i++)
	{ if(IsDBCSLeadByte((BYTE)pChar[i]))            //是否双字节(汉字)
		{ dwChar=(DWORD)((pChar[i]<<8)|pChar[i+1]); //取当前字符，双字节转换
		  i++;
		}
	  else	dwChar = pChar[i];                      //取当前字符
	  nListNum = glGenLists(1);                     //创建列表
	  wglUseFontOutlines( hdc,						//拥有字体的HDC
						  dwChar,					//转化为显示列表的第一个字符
						  1,						//转化为显示列表的字符数
						  nListNum,					//显示列表的开始
						  0.0f, 
						  z,						//Z轴负方向的厚度
						  WGL_FONT_POLYGONS,		//绘制字体方式
						  pgmf						//指向存放信息的数组,为count个
						);
	  glCallList(nListNum);                         //绘制显示列表
	  glDeleteLists(nListNum, 1);                   //删除列表
	}	
	glPopMatrix();                                  //弹出堆栈
	strText.ReleaseBuffer();                        //清除字符串
	::SelectObject(hdc,hOldFont);                   //恢复字体
}

CGLFont::~CGLFont()
{
}
////////////////////////////////////////////////////////////////////////

//////////////////////////////////////////////////////////////////////////


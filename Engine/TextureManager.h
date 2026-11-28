#pragma once
#include <list>

struct  textureHeight
{
public:
	GLfloat m_iLowHeight=0;//最低高度
	GLfloat	m_iHighHeight=0;//最高高度
	GLfloat m_iOptimalHeight=0;//最佳高度
};

class CCTexture
{
	friend class CTextureManager;
private:
	char name[255]; //纹理路径
	GLuint type;	//类型，保存了一个16进制数
	GLuint texID;	//纹理ID
	UINT  width;     //图片的宽
	UINT height;	//图片的高
	UINT uReference; //引用计数
	int bytesPerPixel; //每个像素的位(Bit)
	GLubyte *imageData;//纹理数据(unsigned char)
	Vector3D centerPos ={0,0,1};

public:
	textureHeight *Tex=new textureHeight;
	CCTexture();
	CCTexture(const char *fileName,float width=1,float height=1);
	CCTexture(const char * name, int wid, int hei, int BitCount);
	int getbyte() { return bytesPerPixel; }
	GLuint getType() { return type; }
	char *getName() { return name; }
	GLuint getTextureID() { return texID; }
	UINT getWidth() { return width; }
	UINT getHeight() { return height; }
	BOOL saveBmp(const char * fileName);
	GLubyte *getImageData() { return imageData; }
	void setImageData(GLubyte *data) { this->imageData = data; }
	void setCenterPos(Vector3D centerPoint);
	void draw();

	~CCTexture() ;

public:
	
	
};

class CTextureManager
{
private:
	std::list<CCTexture*> textureList;
	static CTextureManager*instance;

public:
	static CTextureManager*getInstance();
	CCTexture* addTexture(char *fileName,float width=1,float height=1);
	CCTexture *addTexture(const char*fileName);
	CCTexture * addTexture(char *name, int width, int height, int pixelFormat);
	void resetRef();//把引用计数全都归零
	void releaseRef();//把引用计数全都归零
	void CreateGLTextures(int wid, int hei, int biBitCount, OUT GLuint &texture, OUT GLubyte*&textureData);

	CTextureManager();
	~CTextureManager();
};


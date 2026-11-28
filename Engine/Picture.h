#pragma once


	class CPicture :public U2D::CElement
	{
	protected:
		CCTexture *pTexture;//纹理
		RECT srcRect;//显示矩形范围
	public:

		void setTextureRect(RECT rc) { srcRect = rc; }
		void setTextureRect(float left, float top, float wid, float hei);
		Vector2 getSize() { return Vector2(srcRect.right - srcRect.left, srcRect.bottom - srcRect.top); }//图片的宽高大小
		void setTexture(char* fileName);//传纹理的名字加载图片
		void setTexture(CCTexture *tex);//直接传纹理加载图片
		RECT getRect() { return srcRect; }
		CCTexture*getTexture() { return pTexture; }
		void draw();
		RECT getBoundBox();
		CPicture();
		CPicture(char *fileName);
		CPicture(CCTexture *tex);
		~CPicture();
	};

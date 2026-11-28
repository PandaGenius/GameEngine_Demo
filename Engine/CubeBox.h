#pragma once



namespace U3D
{
class CCubeBox :public CElement
	{
	private:
		float width;
		float height;
		float thickness;

		float _lenght=0;
		float _width = 0;
		float _height = 0;
		
		CCTexture *cubeTex;
	public:

		CCubeBox(float wid,float hei,float thick);
		void draw(float deltaTime);
		GLAABB3D getBoundBox() { return GLAABB3D{ Vector3D(-99999,-99999,-99999),Vector3D(99999,99999,99999) }; }
		
		float getLenght() { return _lenght; }
		float getWidth() { return _width; }
		float getHeigth() { return _height; }
		
		CCubeBox();
		~CCubeBox();
	};

}



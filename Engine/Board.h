#pragma once


namespace U3D
{
	class CBoard:public CElement
	{

	private:
		CCTexture *boardTex;
		float width=0;
		float height=0;
		float deep=0;

		float _lenght=0;
		float _width=0;
		float _height=0;

	public:
		
		CBoard(char *texfile,float wid, float hei, float d);
		void draw(float deltaTime);
		void drawSelect();
		GLAABB3D getBoundBox() { return GLAABB3D{Vector3D(-99999,-99999,-99999),Vector3D(99999,99999,99999)};}

		float getLenght() { return _lenght;}
		float getWidth() { return _width;}
		float getHeigth() { return _height;}


		CBoard();
		~CBoard();
	};
}

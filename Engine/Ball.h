#pragma once

namespace U3D
{
	class CBall :public CElement
	{
	private:
		GLSphere *sphere=NULL;
		CCTexture *ballTexture;

	public:
		void draw(float deltaTime);
		GLAABB3D getBoundBox() { return GLAABB3D{Vector3D(-9999,-9999,-99999),Vector3D(9999,9999,9999)};}
		GLSphere *getBall();

		void setBall(Vector3D &center, float radius,char*name="res/其他/地球.png");
		CBall(Vector3D &center, float radius,char*name="res/其他/地球.png");
		CBall();
		~CBall();
	};
}

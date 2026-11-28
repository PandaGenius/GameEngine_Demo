#pragma once

namespace U3D
{

class CSkyBox :public Cobject
{
private:		
	char **texTure=NULL;
	GLuint cubeTexture;
	GLuint cubeTextureNight;
	CCTexture *boxTextures[6];//前，后，上，下，左，右
	float fHlafSize;
	
public:
	void create(float fSize);
	void draw(float deltaTime);
	void update() ;
	CSkyBox(char **Texture=NULL);
	~CSkyBox();

	//GLuint cubeTexture;
public:
	/*CSkyBox();
	void creat();
	void draw();
	~CSkyBox();

	float half_x;
	float y;
	float half_z;*/

};
}
#pragma once

class Star:public U3D::Cobject
{
private:
	U3D::CBall *m_star;			//我的星球
	Vector3D firstPos;

public: 
	void update();
	void reset();

	Star(Vector3D center,float rad,char *fileName);
	Star();
	~Star();
};

class StarPool
{
private:
	int max_count =3;
	list<Star*>starList;
	static StarPool*instance;
	int starLocation = 0;						//当在第50个星的时候就到这个星球里面去
	int starCount = 0;
	Vector3D starInitPos[9];
	float earthSize = 30;
	float starSzie = 10;
	bool falling =false;

public:
	static StarPool*getInstance();
	void  init();
	Star* popStar();

	int getStarCount(){return starCount;}
	void setStarCount(int c){starCount=c;}
	int MAX_STAR_COUNT(){return max_count;}

	StarPool();
	~StarPool();
};

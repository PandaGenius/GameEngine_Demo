#pragma once


class CAnimal:public U3D::Cobject
{
	CAnimateModel *animal;
	Vector3D minPoint;
	Vector3D maxPoint;
	static float nowDir;

public:

	void update();

	CAnimal(char *filePath);
	CAnimal();
	~CAnimal();
};


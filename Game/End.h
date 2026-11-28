#pragma once


class CEnd:public U3D::CScene
{
	CCTexture *thank;
	float bottom = 1960.0f;
	float top = 960.0f;
	

public:

	void _draw2D();
	void update();
	CEnd();
	~CEnd();
};


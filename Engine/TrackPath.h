#pragma once
#include<vector>
using namespace std;
class Camera;

enum PathType
{
	Line,  //Ö±Ïß
	Curve, //ÇúÏß
};

enum EaseType
{
	linear,
	easeInQuad,
	easeOutQuad,
	easeInOutQuad,
};

class CTrackPath
{
	enum
	{
		None,
		SEL_BODY,
		SEL_X,
		SEL_Y,
		SEL_Z,
		SEL_XY,
		SEL_YZ,
		SEL_XZ,

	}sel_elm;
	int sel_index;
private:
	static int id;
	int _id;
	PathType _type;
	EaseType _easeType;
	float runningTime;
	FLOAT percentage;
	
	float time;
	bool isLoop;
	bool isMoveToPath;
	bool isOrientToPath;
	
	U3D::Cobject*target;

	Vector3D *lookTargetPoint;

	vector<Vector3D>path;
	vector<Vector3D>controlPoint;
private:
	void pathControlPointGenerator();
	Vector3D interp(float t);
	float pathLength();
	void drawNode(Vector3D center,float radius,sColor color);
	void drawLine(Vector3D startPoint,Vector3D endPoint,sColor color);
	void drawAxis(Vector3D originPoint,Vector3D dir,sColor color);
	void drawPlane(Vector3D originPoint,Vector3D dirX,Vector3D dirY,sColor color);
public:
	CTrackPath(PathType type=Curve);
	bool isSelected(){return sel_index!=-1;}
	void addNode(Vector3D &point);
	void delNode(int index);
	void updateNode(int index,Vector3D &dx,Vector3D &dy);
	void drawPath();
	//
	void play(){runningTime=0;percentage=0;}
	bool isComplete(){return percentage>=1;}
	void setEaseType(EaseType type){_easeType=type;}
	void setTime(float time){this->time=time;}
	void setLoop(bool loop){isLoop=loop;}
	void setMoveToPath(bool flag);
	void setOrientToPath(bool flag){isOrientToPath=flag;}
	void setTarget(U3D::Cobject*target){this->target=target;}
	void setLookTargetPoint(Vector3D lookPoint){lookTargetPoint=new Vector3D(lookPoint);}


	//
	void update(float detlaTime);
	void inEditor(Camera *editorCamera);
	void save();
	void load();
public:
	~CTrackPath(void);
};

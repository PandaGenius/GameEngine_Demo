#pragma once

#define VSFRONT    0	//面前
#define VSBACK     1	//面后
#define VSPLANAR   2	//面上

#define VSCLIPPED  0   //剪裁
#define VSCULLED   1   //刨除
#define VSCONTAIN  2   //包含
#define EPSILON_E3 0.00001

//线段类
class GLLine
{
private:
	
public:
	Vector2 m_vcOrig;	//源点|起点
	Vector2 m_vcDir;		//单位方向长度
	float   m_len;		//向量长度|模

	//通过起点和终点获取线段
	void Set(Vector2 &vcOrig, Vector2 &vcEnd);
	//通过点和方向获取线段
	void Set(Vector2 &vcOrig, Vector2 &vcDir, float len);
	GLLine(Vector2 &vcOrig, Vector2 &vcEnd);
	Vector2 getEnd()const;

	GLLine() {};
	~GLLine() {};

};



//圆
class GLCircle
{
private:
public:
	float radius;
	Vector2 center;
	void Set(Vector2 pos, float r);
	GLCircle(Vector2 pos, float r);
	GLCircle() {}
	~GLCircle() {}
};

//多边形类
class GLPolygon
{
private:
public:
	GLLine *m_line;
	int m_lineNum;
	GLPolygon(GLLine the_lines[], int the_lineNum);
	GLPolygon(Vector2 the_points[], int the_pointNum);
	void Set(GLLine lines[], int lineNum);
	void Set(Vector2 points[], int pointNum);
	Vector2 m_vcMin;
	Vector2 m_vcMax;
	GLPolygon() { m_line = nullptr; }
	~GLPolygon() {}
};


class GLAABB
{
public:
	Vector2 m_vcMin; //最小边界
	Vector2 m_vcMax; //最大边界
	Vector2 m_vcCenter;  // 中心

	 //通过最大点，最小点获取Aabb
	void Set(Vector2 &vcMin, Vector2 &vcMax);
	//通过长宽高和位置获取Aabb
	void Set(float width, float height, Vector2 &centerPos);
	//
	void Set(Vector2 aabb[]);
	GLAABB(float wid, float hei, Vector2 center);
	GLAABB() {}
	~GLAABB() {}
};


class  GLRay
{
public:
	Vector2 m_vcOrig;  //源点
	Vector2 m_vcDir;	//单位方向

	//通过点和方向获取射线
	void Set(Vector2 &vcOrig, Vector2 &vcDir);
	GLRay() {}
	~GLRay() {}
};



class GLPlane
{

public:
	Vector3D m_vcN;      //平面法向量
	Vector3D m_vcPoint;   // 平面上的点
	float	m_fD;        // 到原点的距离(ax+by+cz+d=0,-d)
						

	void Set(Vector3D &vcN, float fD);//通过法线和常量d获取平面
	void Set(Vector3D &vcN, Vector3D &vcP);//通过法线，点获取平面
	void Set(Vector3D &v0, Vector3D &v1, Vector3D &v2);//通过三个点获取平面
	
    /*点和平面的位置关系(VSFRONT VSBACK VSPLANAR)
	算法描述
	用平面上点和vcPoint组成向量和平面向量做点积,根据值的符号判断位置*/
	int Classify(Vector3D &vcPoint);//判断点是不是在平面上
	
	GLPlane(){}
	~GLPlane(){}

};



class GLPoint
{
public:

	Vector3D m_center;
	void setCenter(Vector3D &center);
	int Cull(GLPlane *pPlanes, int nNumPlanes);//判断点是不是在平面里
	GLPoint() {}
	~GLPoint() {}
};



//球类
class GLSphere
{

public:
	Vector3D m_center;
	float m_radius;

public:
	GLSphere(Vector3D &center,float radius);

	void Set(Vector3D center, float radius);//通过中心点和半径获取球
	int Cull(GLPlane *pPlanes, int nNumPlanes);//判断多面体和球位置关系(VSCULLED,VSCLIPPED,VSVISIBLE)
		
	bool IsPointIn(Vector3D &point);//判断点在球内
	bool Intersects(Vector3D &v1, Vector3D &v2);//是否与线段相交

	GLSphere() {}
	~GLSphere() {}
};


class GLAABB3D
{
public:
	Vector3D m_vcMin;	//最小边界
	Vector3D m_vcMax;	//最大边界
	Vector3D m_vcCenter;  // 中心
	Vector3D CORNERPOINT[8];//八个顶点
	
	float length;
	float width;
	float height;

	GLAABB3D(Vector3D &vcMin, Vector3D &vcMax);
	GLAABB3D(float length, float width, float height, Vector3D &position);
	void Set(Vector3D &vcMin, Vector3D &vcMax);//通过最大点，最小点获取Aabb
	void Set(float length, float width, float height, Vector3D &position);//通过长宽高和位置获取Aabb
	void Set(Vector3D everyPoint[]);
	bool IsPointIn(Vector3D &point);//判断点在AABB内
	int Cull(GLPlane *pPlanes, int nNumPlanes);//判断多面体和AABB位置关系(VSCULLED,VSCLIPPED,VSVISIBLE)

	GLAABB3D() {}
	~GLAABB3D() {}
};


class GLLine3D
{
private:

public:
	Vector3D m_vcOrig;	//源点|起点
	Vector3D m_vcDir;		//单位方向长度
	float   m_len;		//向量长度|模

	void Set(Vector3D &vcOrig, Vector3D &vcEnd);	//通过起点和终点获取线段
													//通过点和方向获取线段
	void Set(Vector3D &vcOrig, Vector3D &vcDir, float len);

	GLLine3D(Vector3D &vcOrig, Vector3D &vcEnd);
	Vector3D getEnd()const;

	GLLine3D() {};
	~GLLine3D() {};
};

 


class GLRay3D
{
public:
	Vector3D m_vcOrig;  //源点
	Vector3D m_vcDir;	//单位方向

	void Set(Vector3D &vcOrig, Vector3D &vcDir);//通过点和方向获取射线
	bool Intersects(GLSphere &sphere_a, Vector3D &hitPoint);
	bool Intersects(GLLine3D &line_a, Vector3D &hitPoint);
	bool Intersects(GLPlane & plane_a, int size, Vector3D & hitPoint);
	GLRay3D() {}
	~GLRay3D() {}
};





class GLTrianglePlane:public GLPlane
{
public:
	Vector3D m_v0, m_v1, m_v2;
	Vector3D m_vertex[3];
	void set(Vector3D v0, Vector3D v1, Vector3D v2);
	bool IsPointIn(Vector3D & point);
};

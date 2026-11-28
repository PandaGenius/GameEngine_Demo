#pragma once
class Collider
{
private:
	static int num;


public:
	/////////////////////////2D碰撞////////////////////////////////////////////////////////////////////////////
	static bool Intersects(GLLine &line_a, GLLine &line_b, Vector2 &hitPoint/*(Out_HIT_Point)*/);//线段和线段
	static bool Intersects(Vector2 &point, GLLine lines[], int linesNums);//点在多边形中(用射线)
	static bool Intersects(Vector2 &point, GLPolygon &poly);//点在多边形中(用叉乘法)							
	static bool Intersects(GLCircle &circle_a, GLCircle &circle_b);//圆与圆
	static bool Intersects(GLLine &line_a, GLCircle &circle,Vector2 &hitPoint);//线与圆
	static bool Intersects(GLLine line_a[], GLCircle &circle, int linesNum);//线与圆										
	static bool Intersects(GLRay &ray_a, GLCircle &circle,/*_Out_*/ Vector2 &hitPoint);//射线与圆
	static bool Intersects(GLRay &ray_a, GLAABB &aabb,/*_Out_*/ Vector2 &hitPoint);//射线与AABB
	static bool Intersects(GLAABB &aabb_a, GLAABB &aabb_b);//AABB与AABB
	static bool Intersects(Vector2 point,RECT rect);
	static bool Intersects(GLPolygon &poly_a, GLPolygon &poly_b);//多边形与多边形


	/////////////////////////3D碰撞////////////////////////////////////////////////////////////////////////////
	static bool Intersects(GLSphere sphere,GLPlane *plane,int PlansNum);	//球和多面体
	static bool Intersects(GLPoint &point, GLAABB3D &Aabb);					//点在Aabb内
	static bool Intersects(GLPoint &point, GLPlane *plane, int PlansNum);	//点和面
	static bool Intersects(GLRay3D &ray,GLAABB3D &aabb,Vector3D &vcHit);	//射线和AABB3D
	static bool Intersects(GLRay3D &ray, GLLine3D &line, Vector3D &HitPoint);
	static bool Intersects(GLRay3D &ray, GLTrianglePlane &trianglePlane,Vector3D &HitPoint);//射线和三角面
	static bool Intersects(Vector3D &RayOrig, Vector3D &RayDir, Vector3D &v0, Vector3D v1, Vector3D v2,Vector3D &HitPoint);
	static bool Intersects(GLAABB3D &AABB_1, GLAABB3D &AABB_2);				//两个立方体
	static bool Intersects(GLSphere &sphere_a, GLTrianglePlane &triplane_a);		//球和三角面
	static bool Intersects(GLSphere &sphere_a, Vector3D &line_a, Vector3D &line_b);	//球和线段
	static bool Intersects(GLSphere &sphere_a, GLSphere & sphere_b);				//球和球
	static bool Intersects(GLSphere & sphere, GLPlane &plane);						//球和面
	static bool Intersects(GLLine3D &line_a, GLAABB3D &aabb, Vector3D &hitPoint);		////线段与Aabb
	static bool Intersects(GLLine3D &line, GLTrianglePlane &triangle, Vector3D &hitPoint);//线段和三角面
	
	Collider();
	~Collider(); 
};


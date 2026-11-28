#pragma once

#include <glew.h>		// 包含最新的gl.h,glu.h库
#include <glaux.h>
#include <glut.h>		// 包含OpenGL实用库
#include "assimp/cimport.h"
#include "assimp/scene.h"
#include "assimp/postprocess.h"

#include "Node3D.h"
#include "TextureManager.h"

#include <map>
#include <string>
#include<list>

struct Vertex
{
	aiVector3D position;
	aiVector3D normal;
	aiVector2D texcoord;
	aiColor4D color;
	enum FVF
	{
		Position = 0,
		Normal = 2,
		Color = 3,
		Texcoord = 8,
	};
};

struct Mesh
{
	unsigned int nVBO; // 顶点缓存对象的名称
	unsigned int nIBO; // 索引缓存对象的名称

	aiColor4D vAmbientColor;
	aiColor4D vDiffuseColor;
	aiColor4D vSpecularColor;
	aiColor4D vEmissiveColor;

	//shininess for the specular
	float fShininess;
	//strength of the specular highlight
	float fSpecularStrength;

	bool isUseTexture;
	GLuint texture;	//纹理
};


class modelQuadTree
{
public:
	std::list<GLTrianglePlane>childNodeAllTri;	//这个AABB范围里所包含的所有三角形
	GLAABB3D aabbHit;							//AABB里面包含着在范围里的三角形
	GLSphere shhereHit;							//圆只是为了好做碰撞判断，所以才写的过渡
	modelQuadTree *child[4];					//节点的孩子
	void creat(modelQuadTree *&tree_root, aiScene*current_ai_scene);
	modelQuadTree();
	~modelQuadTree();
};

class CModel :public U3D::CElement
{
private:
	char modelName[100];//模型名
	char pathName[100]; //路径名

	aiScene* scene;
	Mesh **pMeshes;

	GLuint vertexShader;
	GLuint fragmentShader;
	GLuint program;

	aiMatrix4x4 transform; //模型视图矩阵(行矩阵/根骨骼)

	Vector3D scene_min;
	Vector3D scene_max;
	Vector3D scene_center;

	modelQuadTree *m_TreeRoot;//模型四叉树的根节点 //1 2
												   //3 4
	
private:
	char *getPathName(const char *name); //获取路径名
	char *getFileName(const char *name); //获取文件名
										 //void generalNormals(); //生成法线
	void get_bounding_box_for_node(aiNode* node, Vector3D* minv, Vector3D* maxv, aiMatrix4x4 &piMatrix);

	void create_program();	//创建着色器
	void build_vbo_ibo();	//创建顶点缓冲区/索引缓冲区
	void load_textures();
	void set_material();
	void render_node(aiNode* node, aiMatrix4x4 &piMatrix);
public:
	CModel();
	void calculateBounds(Vector3D *minv, Vector3D *maxv);
	void load(const char *modelName);
	void draw(float detlaTime);
	void setColor(float r, float g, float b, float a);

	aiScene *getAiScene() { return scene; }

	void setModelCount(int c);
	void addModelCount(int c=1);
	int getModelCount();
	//void setPosition(float x, float y, float z);
	//void setRotate(float xrot, float yrot, float zrot);
	//void setScale(float sx, float sy, float sz);
	virtual ~CModel();
};
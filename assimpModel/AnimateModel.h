#pragma once

#include <glew.h>		// 包含最新的gl.h,glu.h库
#include <glaux.h>
#include <glut.h>		// 包含OpenGL实用库
#include "assimp/cimport.h"
#include "assimp/scene.h"
#include "assimp/postprocess.h"

#include <vector>
#include <map>
#include <string>
#include <time.h>
#include "assimp/tuple.hpp"

#include "Node3D.h"
#include "TextureManager.h"

//////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////
class AnimEvaluator
{
public:
	AnimEvaluator(const aiAnimation* pAnim);
	void Evaluate(double pTime);
	const std::vector<aiMatrix4x4>& GetTransformations() const { return mTransforms; }
protected:
	const aiAnimation* mAnim;
	double mLastTime;
	std::vector<boost::tuple<unsigned int, unsigned int, unsigned int> > mLastPositions;
	std::vector<aiMatrix4x4> mTransforms;
};

//////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////

struct SceneAnimNode
{
	std::string mName;
	SceneAnimNode* mParent;
	std::vector<SceneAnimNode*> mChildren;

	//! most recently calculated local transform
	aiMatrix4x4 mLocalTransform;

	//! same, but in world space
	aiMatrix4x4 mGlobalTransform;

	//!  index in the current animation's channel array. -1 if not animated.
	size_t mChannelIndex;

	SceneAnimNode() {
		mChannelIndex = -1; mParent = NULL;
	}

	SceneAnimNode(const std::string& pName)
		: mName(pName) {
		mChannelIndex = -1; mParent = NULL;
	}

	~SceneAnimNode() {
		for (std::vector<SceneAnimNode*>::iterator it = mChildren.begin(); it != mChildren.end(); ++it)
			delete *it;
	}
};
//////////////////////////////////////////////////////////////////////////

class SceneAnimator
{
public:
	SceneAnimator(const aiScene* pScene, size_t pAnimIndex = 0);
	~SceneAnimator();
	void SetAnimIndex(size_t pAnimIndex);
	void Calculate(double pTime);
	const aiMatrix4x4& GetLocalTransform(const aiNode* node) const;
	const aiMatrix4x4& GetGlobalTransform(const aiNode* node) const;
	const std::vector<aiMatrix4x4>& GetBoneMatrices(const aiNode* pNode,size_t pMeshIndex = 0);
	size_t CurrentAnimIndex() const {
		return mCurrentAnimIndex;
	}
	aiAnimation* CurrentAnim() const {
		return  mCurrentAnimIndex < mScene->mNumAnimations ? mScene->mAnimations[mCurrentAnimIndex] : NULL;
	}
protected:
	SceneAnimNode* CreateNodeTree(aiNode* pNode, SceneAnimNode* pParent);
	void UpdateTransforms(SceneAnimNode* pNode, const std::vector<aiMatrix4x4>& pTransforms);
	void CalculateGlobalTransform(SceneAnimNode* pInternalNode);
protected:
	const aiScene* mScene;
	size_t mCurrentAnimIndex;
	AnimEvaluator* mAnimEvaluator;
	SceneAnimNode* mRootNode;
	typedef std::map<const aiNode*, SceneAnimNode*> NodeMap;
	NodeMap mNodesByName;
	typedef std::map<const char*, const aiNode*> BoneMap;
	BoneMap mBoneNodesByName;
	std::vector<aiMatrix4x4> mTransforms;
	aiMatrix4x4 mIdentityMatrix;
};


//////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////


struct BoneVertex
{
	aiVector3D position;
	aiVector3D normal;
	aiVector2D texcoord;
	aiColor4D color;
	unsigned char boneIndices[4]; //骨骼索引
	float boneWeights[4]; //骨骼权重(各骨骼权重之和应该为1)
	enum FVF
	{
		Position,
		Color,
		Normal,
		Texcoord,
		
		BoneIndices,
		BoneWeights,
	};
};

struct SkinMesh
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

class CAnimateModel:public U3D::CElement
{
private:
	char modelName[100];//模型名
	char pathName[100]; //路径名

	aiScene* scene;
	SkinMesh **pMeshes;

	SceneAnimator* mAnimator;
	std::string *mAnimateList;

	GLuint vertexShader;
	GLuint fragmentShader;
	GLuint program;

	bool isPlaying;
	bool isLoop;
	bool isComplete;
	float animSpeed;

	double passingTimer; //流逝时间

	//aiVector3D position;
	//aiVector3D rotate;
	//aiVector3D scale;
	aiMatrix4x4 transform; //模型视图矩阵(行矩阵/根骨骼)

	Vector3D scene_min;
	Vector3D scene_max;
	Vector3D scene_center;
private:
	char *getPathName(const char *name); //获取路径名
	char *getFileName(const char *name); //获取文件名
	//void generalNormals(); //生成法线
	void get_bounding_box_for_node(aiNode* node, Vector3D* minv, Vector3D* maxv, aiMatrix4x4 &piMatrix);

	void create_program();	//创建着色器
	void build_vbo_ibo();	//创建顶点缓冲区/索引缓冲区
	void load_textures();	//载入纹理
	void set_material();	//设置材质
	void load_animate_list();//加载动画列表
	void render_node(aiNode* node, aiMatrix4x4 &piMatrix);
public:
	CAnimateModel();
	void calculateBounds(Vector3D *minv, Vector3D *maxv);
	void load(const char *modelName);
	void draw(float detlaTime);
	void setColor(float r, float g, float b, float a);
	//void setPosition(float x, float y, float z);
	//void setRotate(float xrot, float yrot, float zrot);
	//void setScale(float sx, float sy, float sz);
	void setAnimSpeed(float speed);
	void setRepeat(bool loop);
	bool isPlayComplete();
	void play();
	void stop();
	void setAnimate(int index);	//动画索引(从0开始)
	void setAnimate(const char*name); //动画名
	void getAnimateList(std::string **animates, int &number);//获取所有动画
	bool isPlayingOver();
	~CAnimateModel();
};

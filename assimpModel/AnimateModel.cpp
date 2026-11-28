#include "AnimateModel.h"

namespace AnimateModel
{
	std::map<std::string, std::pair<CAnimateModel *, int>> manager;

	void Scale(Matrix3D &mat, float sx, float sy, float sz)
	{
		mat.m[0][0] = sx; mat.m[0][1] = 0; mat.m[0][2] = 0; mat.m[0][3] = 0;
		mat.m[1][0] = 0; mat.m[1][1] = sy; mat.m[1][2] = 0; mat.m[1][3] = 0;
		mat.m[2][0] = 0; mat.m[2][1] = 0; mat.m[2][2] = sz;  mat.m[2][3] = 0;
		mat.m[3][0] = 0; mat.m[3][1] = 0; mat.m[3][2] = 0;  mat.m[3][3] = 1;
	}

	void RotateX(Matrix3D &mat, float angle)
	{
		float arc = angle *  3.1415926535898 / 180;
		mat.m[0][0] = 1; mat.m[0][1] = 0;         mat.m[0][2] = 0;        mat.m[0][3] = 0;
		mat.m[1][0] = 0; mat.m[1][1] = cos(arc);  mat.m[1][2] = sin(arc); mat.m[1][3] = 0;
		mat.m[2][0] = 0; mat.m[2][1] = -sin(arc); mat.m[2][2] = cos(arc); mat.m[2][3] = 0;
		mat.m[3][0] = 0; mat.m[3][1] = 0;         mat.m[3][2] = 0;        mat.m[3][3] = 1;
	}
	void RotateY(Matrix3D &mat, float angle)
	{
		float arc = angle *  3.1415926535898 / 180;
		mat.m[0][0] = cos(arc); mat.m[0][1] = 0; mat.m[0][2] = -sin(arc); mat.m[0][3] = 0;
		mat.m[1][0] = 0;		mat.m[1][1] = 1; mat.m[1][2] = 0;		  mat.m[1][3] = 0;
		mat.m[2][0] = sin(arc); mat.m[2][1] = 0; mat.m[2][2] = cos(arc);  mat.m[2][3] = 0;
		mat.m[3][0] = 0;        mat.m[3][1] = 0; mat.m[3][2] = 0;		  mat.m[3][3] = 1;
	}
	void RotateZ(Matrix3D &mat, float angle)
	{
		float arc = angle *  3.1415926535898 / 180;
		mat.m[0][0] = cos(arc); mat.m[0][1] = sin(arc);  mat.m[0][2] = 0; mat.m[0][3] = 0;
		mat.m[1][0] = -sin(arc); mat.m[1][1] = cos(arc);  mat.m[1][2] = 0; mat.m[1][3] = 0;
		mat.m[2][0] = 0;        mat.m[2][1] = 0;         mat.m[2][2] = 1; mat.m[2][3] = 0;
		mat.m[3][0] = 0;        mat.m[3][1] = 0;         mat.m[3][2] = 0; mat.m[3][3] = 1;
	}
	void Translate(Matrix3D &mat, float x, float y, float z)
	{
		mat.m[0][0] = 1; mat.m[0][1] = 0; mat.m[0][2] = 0; mat.m[0][3] = 0;
		mat.m[1][0] = 0; mat.m[1][1] = 1; mat.m[1][2] = 0; mat.m[1][3] = 0;
		mat.m[2][0] = 0; mat.m[2][1] = 0; mat.m[2][2] = 1; mat.m[2][3] = 0;
		mat.m[3][0] = x; mat.m[3][1] = y; mat.m[3][2] = z; mat.m[3][3] = 1;
	}

	Matrix3D Multiply(Matrix3D& a, Matrix3D &b)
	{
		Matrix3D c;
		for (int i = 0; i < 4; i++)
		{
			for (int j = 0; j < 4; j++)
			{
				c.m[i][j] = a.m[i][0] * b.m[0][j] + a.m[i][1] * b.m[1][j] + a.m[i][2] * b.m[2][j] + a.m[i][3] * b.m[3][j];
			}
		}
		return c;
	}
}

AnimEvaluator::AnimEvaluator(const aiAnimation* pAnim)
{
	mAnim = pAnim;
	mLastTime = 0.0;
	mLastPositions.resize(pAnim->mNumChannels, boost::make_tuple(0, 0, 0));
}

void AnimEvaluator::Evaluate(double pTime)
{
	// extract ticks per second. Assume default value if not given
	double ticksPerSecond = mAnim->mTicksPerSecond != 0.0 ? mAnim->mTicksPerSecond : 25.0;
	// every following time calculation happens in ticks
	pTime *= ticksPerSecond;

	// map into anim's duration
	double time = 0.0f;
	if (mAnim->mDuration > 0.0)
		time = fmod(pTime, mAnim->mDuration);

	if (mTransforms.size() != mAnim->mNumChannels)
		mTransforms.resize(mAnim->mNumChannels);

	// calculate the transformations for each animation channel
	for (unsigned int a = 0; a < mAnim->mNumChannels; a++)
	{
		const aiNodeAnim* channel = mAnim->mChannels[a];

		// ******** Position *****
		aiVector3D presentPosition(0, 0, 0);
		if (channel->mNumPositionKeys > 0)
		{
			// Look for present frame number. Search from last position if time is after the last time, else from beginning
			// Should be much quicker than always looking from start for the average use case.
			unsigned int frame = (time >= mLastTime) ? mLastPositions[a].get<0>() : 0;
			while (frame < channel->mNumPositionKeys - 1)
			{
				if (time < channel->mPositionKeys[frame + 1].mTime)
					break;
				frame++;
			}

			// interpolate between this frame's value and next frame's value
			unsigned int nextFrame = (frame + 1) % channel->mNumPositionKeys;
			const aiVectorKey& key = channel->mPositionKeys[frame];
			const aiVectorKey& nextKey = channel->mPositionKeys[nextFrame];
			double diffTime = nextKey.mTime - key.mTime;
			if (diffTime < 0.0)
				diffTime += mAnim->mDuration;
			if (diffTime > 0)
			{
				float factor = float((time - key.mTime) / diffTime);
				presentPosition = key.mValue + (nextKey.mValue - key.mValue) * factor;
			}
			else
			{
				presentPosition = key.mValue;
			}

			mLastPositions[a].get<0>() = frame;
		}

		// ******** Rotation *********
		aiQuaternion presentRotation(1, 0, 0, 0);
		if (channel->mNumRotationKeys > 0)
		{
			unsigned int frame = (time >= mLastTime) ? mLastPositions[a].get<1>() : 0;
			while (frame < channel->mNumRotationKeys - 1)
			{
				if (time < channel->mRotationKeys[frame + 1].mTime)
					break;
				frame++;
			}

			// interpolate between this frame's value and next frame's value
			unsigned int nextFrame = (frame + 1) % channel->mNumRotationKeys;
			const aiQuatKey& key = channel->mRotationKeys[frame];
			const aiQuatKey& nextKey = channel->mRotationKeys[nextFrame];
			double diffTime = nextKey.mTime - key.mTime;
			if (diffTime < 0.0)
				diffTime += mAnim->mDuration;
			if (diffTime > 0)
			{
				float factor = float((time - key.mTime) / diffTime);
				aiQuaternion::Interpolate(presentRotation, key.mValue, nextKey.mValue, factor);
			}
			else
			{
				presentRotation = key.mValue;
			}

			mLastPositions[a].get<1>() = frame;
		}

		// ******** Scaling **********
		aiVector3D presentScaling(1, 1, 1);
		if (channel->mNumScalingKeys > 0)
		{
			unsigned int frame = (time >= mLastTime) ? mLastPositions[a].get<2>() : 0;
			while (frame < channel->mNumScalingKeys - 1)
			{
				if (time < channel->mScalingKeys[frame + 1].mTime)
					break;
				frame++;
			}

			// TODO: (thom) interpolation maybe? This time maybe even logarithmic, not linear
			presentScaling = channel->mScalingKeys[frame].mValue;
			mLastPositions[a].get<2>() = frame;
		}

		// build a transformation matrix from it
		aiMatrix4x4& mat = mTransforms[a];
		mat = aiMatrix4x4(presentRotation.GetMatrix());
		mat.a1 *= presentScaling.x; mat.b1 *= presentScaling.x; mat.c1 *= presentScaling.x;
		mat.a2 *= presentScaling.y; mat.b2 *= presentScaling.y; mat.c2 *= presentScaling.y;
		mat.a3 *= presentScaling.z; mat.b3 *= presentScaling.z; mat.c3 *= presentScaling.z;
		mat.a4 = presentPosition.x; mat.b4 = presentPosition.y; mat.c4 = presentPosition.z;
		//mat.Transpose();
	}

	mLastTime = time;
}

//////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////

SceneAnimator::SceneAnimator(const aiScene* pScene, size_t pAnimIndex)
{
	mScene = pScene;
	mCurrentAnimIndex = -1;
	mAnimEvaluator = NULL;
	mRootNode = NULL;

	// build the nodes-for-bones table
	for (unsigned int i = 0; i < pScene->mNumMeshes; ++i)
	{
		const aiMesh* mesh = pScene->mMeshes[i];
		for (unsigned int n = 0; n < mesh->mNumBones; ++n)
		{
			const aiBone* bone = mesh->mBones[n];

			mBoneNodesByName[bone->mName.data] = pScene->mRootNode->FindNode(bone->mName);
		}
	}

	// changing the current animation also creates the node tree for this animation
	SetAnimIndex(pAnimIndex);
}

SceneAnimator::~SceneAnimator()
{
	delete mRootNode;
	delete mAnimEvaluator;
}

void SceneAnimator::SetAnimIndex(size_t pAnimIndex)
{
	// no change
	if (pAnimIndex == mCurrentAnimIndex)
		return;

	// kill data of the previous anim
	delete mRootNode;  mRootNode = NULL;
	delete mAnimEvaluator;  mAnimEvaluator = NULL;
	mNodesByName.clear();

	mCurrentAnimIndex = pAnimIndex;

	// create the internal node tree. Do this even in case of invalid animation index
	// so that the transformation matrices are properly set up to mimic the current scene
	mRootNode = CreateNodeTree(mScene->mRootNode, NULL);

	// invalid anim index
	if (mCurrentAnimIndex >= mScene->mNumAnimations)
		return;

	// create an evaluator for this animation
	mAnimEvaluator = new AnimEvaluator(mScene->mAnimations[mCurrentAnimIndex]);
}

void SceneAnimator::Calculate(double pTime)
{
	// invalid anim
	if (!mAnimEvaluator)
		return;

	// calculate current local transformations
	mAnimEvaluator->Evaluate(pTime);

	// and update all node transformations with the results
	UpdateTransforms(mRootNode, mAnimEvaluator->GetTransformations());
}

const aiMatrix4x4& SceneAnimator::GetLocalTransform(const aiNode* node) const
{
	NodeMap::const_iterator it = mNodesByName.find(node);
	if (it == mNodesByName.end())
		return mIdentityMatrix;

	return it->second->mLocalTransform;
}

const aiMatrix4x4& SceneAnimator::GetGlobalTransform(const aiNode* node) const
{
	NodeMap::const_iterator it = mNodesByName.find(node);
	if (it == mNodesByName.end())
		return mIdentityMatrix;

	return it->second->mGlobalTransform;
}

const std::vector<aiMatrix4x4>& SceneAnimator::GetBoneMatrices(const aiNode* pNode, size_t pMeshIndex /* = 0 */)
{
	assert(pMeshIndex < pNode->mNumMeshes);
	size_t meshIndex = pNode->mMeshes[pMeshIndex];
	assert(meshIndex < mScene->mNumMeshes);
	const aiMesh* mesh = mScene->mMeshes[meshIndex];

	// resize array and initialise it with identity matrices
	mTransforms.resize(mesh->mNumBones, aiMatrix4x4());

	// calculate the mesh's inverse global transform
	aiMatrix4x4 globalInverseMeshTransform = GetGlobalTransform(pNode);
	globalInverseMeshTransform.Inverse();

	// Bone matrices transform from mesh coordinates in bind pose to mesh coordinates in skinned pose
	// Therefore the formula is offsetMatrix * currentGlobalTransform * inverseCurrentMeshTransform
	for (size_t a = 0; a < mesh->mNumBones; ++a)
	{
		const aiBone* bone = mesh->mBones[a];
		const aiMatrix4x4& currentGlobalTransform = GetGlobalTransform(mBoneNodesByName[bone->mName.data]);
		mTransforms[a] = globalInverseMeshTransform * currentGlobalTransform * bone->mOffsetMatrix;
	}

	// and return the result
	return mTransforms;
}

SceneAnimNode* SceneAnimator::CreateNodeTree(aiNode* pNode, SceneAnimNode* pParent)
{
	// create a node
	SceneAnimNode* internalNode = new SceneAnimNode(pNode->mName.data);
	internalNode->mParent = pParent;
	mNodesByName[pNode] = internalNode;

	// copy its transformation
	internalNode->mLocalTransform = pNode->mTransformation;
	CalculateGlobalTransform(internalNode);

	// find the index of the animation track affecting this node, if any
	if (mCurrentAnimIndex < mScene->mNumAnimations)
	{
		internalNode->mChannelIndex = -1;
		const aiAnimation* currentAnim = mScene->mAnimations[mCurrentAnimIndex];
		for (unsigned int a = 0; a < currentAnim->mNumChannels; a++)
		{
			if (currentAnim->mChannels[a]->mNodeName.data == internalNode->mName)
			{
				internalNode->mChannelIndex = a;
				break;
			}
		}
	}

	// continue for all child nodes and assign the created internal nodes as our children
	for (unsigned int a = 0; a < pNode->mNumChildren; a++)
	{
		SceneAnimNode* childNode = CreateNodeTree(pNode->mChildren[a], internalNode);
		internalNode->mChildren.push_back(childNode);
	}

	return internalNode;
}

void SceneAnimator::UpdateTransforms(SceneAnimNode* pNode, const std::vector<aiMatrix4x4>& pTransforms)
{
	// update node local transform
	if (pNode->mChannelIndex != -1)
	{
		assert(pNode->mChannelIndex < pTransforms.size());
		pNode->mLocalTransform = pTransforms[pNode->mChannelIndex];
	}

	// update global transform as well
	CalculateGlobalTransform(pNode);

	// continue for all children
	for (std::vector<SceneAnimNode*>::iterator it = pNode->mChildren.begin(); it != pNode->mChildren.end(); ++it)
		UpdateTransforms(*it, pTransforms);
}

void SceneAnimator::CalculateGlobalTransform(SceneAnimNode* pInternalNode)
{
	// concatenate all parent transforms to get the global transform for this node
	pInternalNode->mGlobalTransform = pInternalNode->mLocalTransform;
	SceneAnimNode* node = pInternalNode->mParent;
	while (node)
	{
		pInternalNode->mGlobalTransform = node->mLocalTransform * pInternalNode->mGlobalTransform;
		node = node->mParent;
	}
}


//////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////
CAnimateModel::CAnimateModel()
{
	scale = Vector3D(1, 1, 1);

	isPlaying = true;
	isLoop = true;
	isComplete = false;
	animSpeed = 1.0;
	passingTimer = 0;
	scene = NULL;
}

void CAnimateModel::load(const char *modelName)
{
	/*FILE *pFile = NULL;
	fopen_s(&pFile, "_.txt", "r");
	if (pFile == NULL)
	{
		return;
	}

	fclose(pFile);*/
	//////////////////////////////////////////////////////////////////////////
	strcpy(this->modelName, modelName);
	strcpy(pathName, getPathName(modelName));
	
	std::map<std::string, std::pair<CAnimateModel *, int>>::iterator find_iter = AnimateModel::manager.find(modelName);
	if (find_iter == AnimateModel::manager.end()) //没找到
	{
		scene = (aiScene*)aiImportFile(modelName, aiProcessPreset_TargetRealtime_MaxQuality/*|aiProcess_ConvertToLeftHanded*/);

		if (scene == NULL)
			return;


		pMeshes = new SkinMesh *[scene->mNumMeshes];
		for (int i = 0; i < scene->mNumMeshes; i++)
		{
			pMeshes[i] = new SkinMesh;
		}

		//创建着色器
		create_program();
		//创建顶点缓冲区
		build_vbo_ibo();
		//加载纹理
		load_textures();
		//设置材质
		set_material();
		//加载动画列表
		load_animate_list();

		AnimateModel::manager.insert(std::make_pair(modelName, std::make_pair(this, 1)));
	}
	else
	{
		CAnimateModel *orgin_model = find_iter->second.first;
		find_iter->second.second++;

		scene = orgin_model->scene;

		if (scene == NULL)
			return;

		pMeshes = orgin_model->pMeshes;

		mAnimateList = orgin_model->mAnimateList;


		//着色器
		vertexShader = orgin_model->vertexShader;
		fragmentShader = orgin_model->fragmentShader;
		program = orgin_model->program;
	}
	
	//每个模型有自已的动画
	mAnimator = new SceneAnimator(scene);

	calculateBounds(&scene_min, &scene_max);
	scene_center.x = (scene_min.x + scene_max.x) / 2.0f;
	scene_center.y = (scene_min.y + scene_max.y) / 2.0f;
	scene_center.z = (scene_min.z + scene_max.z) / 2.0f;
}

void CAnimateModel::draw(float detlaTime)
{
	if (scene == NULL)
		return;

	/*static double lastPlaying = clock() / double(CLOCKS_PER_SEC);
	double currentPlaying = clock() / double(CLOCKS_PER_SEC);*/
	if (isPlaying)
	{
		//passingTimer += currentPlaying - lastPlaying;
		passingTimer += detlaTime;

		aiAnimation* mAnim = mAnimator->CurrentAnim();
		if (mAnim && mAnim->mDuration > 0.0)
		{
			double tps = mAnim->mTicksPerSecond ? mAnim->mTicksPerSecond : 25.f;

			if (isLoop==false)
			{
				if (passingTimer >= mAnim->mDuration / (animSpeed * tps)) //动画播放完毕
				{
					passingTimer = mAnim->mDuration / (animSpeed * tps);
					isPlaying = false;
					isComplete = true;
					goto LOOP;
				}
			}

			double time = passingTimer;
			if (isLoop==true)
			{
				time = fmod(time, mAnim->mDuration / (animSpeed * tps));
			}
			
			time *= animSpeed;
			mAnimator->Calculate(time);
		}
	}
	//lastPlaying = currentPlaying;

	LOOP:
	if (visible == false)
		return;
	//计算从局部到全局的转换矩阵
	Matrix3D scaleMatrix;
	Matrix3D rotateMatrix_X, rotateMatrix_Y, rotateMatrix_Z;
	Matrix3D transMatrix;

	//放缩
	AnimateModel::Scale(scaleMatrix, scale.x, scale.y, scale.z);
	//水平翻转
	if (flip == true)
		scaleMatrix._11 *= -1;
	//旋转
	AnimateModel::RotateX(rotateMatrix_X, angle.x);
	AnimateModel::RotateY(rotateMatrix_Y, angle.y);
	AnimateModel::RotateZ(rotateMatrix_Z, angle.z);
	


		//平移
		AnimateModel::Translate(transMatrix, pos.x, pos.y, pos.z);
		local_matrix = AnimateModel::Multiply(scaleMatrix, rotateMatrix_X);
		local_matrix = AnimateModel::Multiply(local_matrix,rotateMatrix_Y);
		local_matrix = AnimateModel::Multiply(local_matrix, rotateMatrix_Z);
		local_matrix = AnimateModel::Multiply(local_matrix, transMatrix);
		
		if (parent == NULL)
		{
			world_color = local_color;
			world_matrix = local_matrix;
		}
		else
		{
			sColor col = parent->getWorldColor();
			world_color.r = local_color.r*col.r;
			world_color.g = local_color.g*col.g;
			world_color.b = local_color.b*col.b;
			world_color.a = local_color.a*col.a;
			world_matrix = AnimateModel::Multiply(local_matrix, parent->getWorldMatrix());
		}

		glPushMatrix();
		glMultMatrixf(world_matrix.mat);

		glGetFloatv(GL_MODELVIEW_MATRIX, &transform.a1);	//模型视图矩阵(根骨骼)


		GLboolean texEnabled = glIsEnabled(GL_TEXTURE_2D);

		if (scene->mRootNode)
		{
			glUseProgram(program);
			render_node(scene->mRootNode, transform);
			glUseProgram(NULL);
		}


		if (texEnabled)
			glEnable(GL_TEXTURE_2D);
		else
			glDisable(GL_TEXTURE_2D);

		glPopMatrix();
	
}

//////////////////////////////////////////////////////////////////////////
void CAnimateModel::build_vbo_ibo()
{

	for (unsigned int n = 0; n < scene->mNumMeshes; ++n)
	{
		aiMesh* ai_mesh = scene->mMeshes[n];

		// collect weights on all vertices. Quick and careless
		std::vector<std::vector<aiVertexWeight> > weightsPerVertex(ai_mesh->mNumVertices);
		for (unsigned int a = 0; a < ai_mesh->mNumBones; a++) {
			const aiBone* bone = ai_mesh->mBones[a];
			for (unsigned int b = 0; b < bone->mNumWeights; b++)
				weightsPerVertex[bone->mWeights[b].mVertexId].push_back(aiVertexWeight(a, bone->mWeights[b].mWeight));
		}

		BoneVertex* pVertices = new BoneVertex[ai_mesh->mNumVertices];
		for (unsigned int i = 0; i < ai_mesh->mNumVertices; ++i)
		{
			pVertices[i].position = ai_mesh->mVertices[i];

			if (NULL == ai_mesh->mNormals)
				pVertices[i].normal = aiVector3D(0, 0, 0);
			else
				pVertices[i].normal = ai_mesh->mNormals[i];

			if (ai_mesh->HasVertexColors(0))
			{
				pVertices[i].color = ai_mesh->mColors[0][i];
			}
			else
				pVertices[i].color = aiColor4D(1, 1, 1, 1);


			if (ai_mesh->HasTextureCoords(0))
			{
				pVertices[i].texcoord = aiVector2D(ai_mesh->mTextureCoords[0][i].x,
					-ai_mesh->mTextureCoords[0][i].y); //右手坐标系纹理坐标y取反
			}
			else
				pVertices[i].texcoord = aiVector2D(0, 0);


			// Bone indices and weights
			if (ai_mesh->HasBones())
			{
				unsigned char boneIndices[4] = { 0, 0, 0, 0 };
				float boneWeights[4] = { 0.0f, 0.0f, 0.0f, 0.0f };

				assert(weightsPerVertex[i].size() <= 4);
				for (unsigned int a = 0; a < weightsPerVertex[i].size(); a++)
				{
					boneIndices[a] = weightsPerVertex[i][a].mVertexId;
					boneWeights[a] = weightsPerVertex[i][a].mWeight;
				}
				memcpy(pVertices[i].boneIndices, boneIndices, sizeof(boneIndices));
				memcpy(pVertices[i].boneWeights, boneWeights, sizeof(boneWeights));
			}
			else
			{
				memset(pVertices[i].boneIndices, 0, sizeof(pVertices[i].boneIndices));
				memset(pVertices[i].boneWeights, 0, sizeof(pVertices[i].boneWeights));
			}
		}


		// 创建一个顶点缓存区
		glGenBuffers(1, &pMeshes[n]->nVBO);
		glBindBuffer(GL_ARRAY_BUFFER, pMeshes[n]->nVBO);
		glBufferData(GL_ARRAY_BUFFER, ai_mesh->mNumVertices * sizeof(BoneVertex), pVertices, GL_STATIC_DRAW);
		glBindBuffer(GL_ARRAY_BUFFER, 0);



		int nidx;
		switch (ai_mesh->mPrimitiveTypes)
		{
		case aiPrimitiveType_POINT:
			nidx = 1; break;
		case aiPrimitiveType_LINE:
			nidx = 2; break;
		case aiPrimitiveType_TRIANGLE:
			nidx = 3; break;

		}

		unsigned int *pIndexes = new unsigned int[ai_mesh->mNumFaces * nidx];
		for (unsigned int i = 0; i < ai_mesh->mNumFaces; ++i)
		{
			for (unsigned int j = 0; j < nidx; ++j)
			{
				pIndexes[i*nidx + j] = ai_mesh->mFaces[i].mIndices[j];
			}
		}

		// 创建一个索引缓存区
		glGenBuffers(1, &pMeshes[n]->nIBO);
		glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, pMeshes[n]->nIBO);
		glBufferData(GL_ELEMENT_ARRAY_BUFFER, ai_mesh->mNumFaces * nidx * sizeof(unsigned int), pIndexes, GL_STATIC_DRAW);
		glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, 0);


		delete[]pVertices;
		delete[]pIndexes;
	}
}

//////////////////////////////////////////////////////////////////////////
char *CAnimateModel::getPathName(const char *name)
{
	static char path[100];
	memset(path, 0, 100);
	const char *lp = strrchr(name, '/');
	if (lp == NULL)
		lp = strrchr(name, '\\');

	if (lp != NULL)
	{
		strncpy(path, name, lp - name);
		strcat(path, "/");
	}
	return path;
}

char *CAnimateModel::getFileName(const char *name)
{
	static char file[100];
	memset(file, 0, 100);
	const char *lp = strrchr(name, '/');
	if (lp == NULL)
		lp = strrchr(name, '\\');

	if (lp != NULL)
	{
		strncpy(file, lp + 1, name + strlen(name) - lp);
	}
	else
	{
		strcpy(file, name);
	}
	return file;
}


void CAnimateModel::load_textures()
{
	aiString filename;	// filename
	aiString textureFilename;
	for (int m = 0; m < scene->mNumMaterials; m++)
	{
		if (scene->mMaterials[m]->GetTextureCount(aiTextureType_DIFFUSE) >= 1)
		{
			scene->mMaterials[m]->GetTexture(aiTextureType_DIFFUSE, 0, &filename);
			textureFilename = pathName;
			textureFilename.Append(getFileName(filename.C_Str()));
			CTextureManager::getInstance()->addTexture(textureFilename.C_Str());
		}

	}
}

void CAnimateModel::load_animate_list()
{
	if (0 != scene->mNumAnimations)
	{
		mAnimateList = new std::string[scene->mNumAnimations];
		for (unsigned int i = 0; i < scene->mNumAnimations; ++i)
		{
			mAnimateList[i]=scene->mAnimations[i]->mName.data;
		}
	}
}

//void CModel::generalNormals()
//{
//	
//}

//////////////////////////////////////////////////////////////////////////
void CAnimateModel::render_node(aiNode* node, aiMatrix4x4 &piMatrix)
{
	aiMatrix4x4 aiMe = mAnimator->GetGlobalTransform(node); //子骨骼转变到本地坐标系的矩阵(行矩阵)
	aiMe.Transpose();
	aiMe = aiMe * piMatrix; //子骨骼矩阵*模型视图矩阵(根骨骼/模型视图空间)

	aiMatrix4x4 viewProjection;
	glGetFloatv(GL_PROJECTION_MATRIX, &viewProjection.a1);//获取投影矩阵
	viewProjection=aiMe*viewProjection; //模型视图矩阵*投影矩阵

	aiMatrix4x4 normalMatrix=aiMe;
	normalMatrix.Inverse().Transpose();

	glUniformMatrix4fv(glGetUniformLocation(program, "modelViewMatrix"), 1, false, &aiMe.a1);
	glUniformMatrix4fv(glGetUniformLocation(program, "modelViewProjectionMatrix"), 1, false, &viewProjection.a1);
	glUniformMatrix4fv(glGetUniformLocation(program, "normalMatrix"), 1, false, &normalMatrix.a1); //法线矩阵

	// draw all meshes assigned to this node
	for (unsigned int n = 0; n < node->mNumMeshes; ++n)
	{
		aiMesh* ai_mesh = scene->mMeshes[node->mMeshes[n]];
		SkinMesh* mesh = pMeshes[node->mMeshes[n]];

		if (ai_mesh->HasBones())
		{
			static float matrices[4*4*60]; //4行4列
			float* tempmat = matrices;
			const std::vector<aiMatrix4x4>& boneMats = mAnimator->GetBoneMatrices(node, n);
			assert( boneMats.size() == ai_mesh->mNumBones);

			for( unsigned int a = 0; a < ai_mesh->mNumBones; a++)
			{
				const aiMatrix4x4& mat = boneMats[a]; //行矩阵
				*tempmat++ = mat.a1; *tempmat++ = mat.b1; *tempmat++ = mat.c1; *tempmat++ = mat.d1;
				*tempmat++ = mat.a2; *tempmat++ = mat.b2; *tempmat++ = mat.c2; *tempmat++ = mat.d2;
				*tempmat++ = mat.a3; *tempmat++ = mat.b3; *tempmat++ = mat.c3; *tempmat++ = mat.d3;
				*tempmat++ = mat.a4; *tempmat++ = mat.b4; *tempmat++ = mat.c4; *tempmat++ = mat.d4;
			}

			glUniformMatrix4fv(glGetUniformLocation(program, "boneMatrix"), 60, false, matrices);
		}
		else
		{
			static float matrices[16]={1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 1};
			glUniformMatrix4fv(glGetUniformLocation(program, "boneMatrix"), 1, false, matrices);
		}

// 		if (ai_mesh->mNormals != NULL)
// 		{
// 		}

		
		if (mesh->isUseTexture==true)
		{
			glBindTexture(GL_TEXTURE_2D, mesh->texture);
			glUniform1i(glGetUniformLocation(program, "_MainTex"), 0); //GL_TEXTURE0
		}
		glUniform1i(glGetUniformLocation(program,"useTexture"),mesh->isUseTexture);


		//设置材质
		/*glUniform4fv(glGetUniformLocation(program,"ambientColor"),1,&mesh->vAmbientColor.r);
		glUniform4fv(glGetUniformLocation(program,"diffuseColor"),1,&mesh->vDiffuseColor.r);
		glUniform4fv(glGetUniformLocation(program,"specularColor"),1,&mesh->vSpecularColor.r);
		glUniform4fv(glGetUniformLocation(program,"emissiveColor"),1,&mesh->vEmissiveColor.r);
		glUniform1f(glGetUniformLocation(program,"shininess"),mesh->fShininess);
		glUniform1f(glGetUniformLocation(program,"specularStrength"),mesh->fSpecularStrength);*/


		glMaterialfv(GL_FRONT_AND_BACK, GL_AMBIENT, &mesh->vAmbientColor.r);
		glMaterialfv(GL_FRONT_AND_BACK, GL_DIFFUSE, &mesh->vDiffuseColor.r);
		glMaterialfv(GL_FRONT_AND_BACK, GL_SPECULAR, &mesh->vSpecularColor.r);
		glMaterialfv(GL_FRONT_AND_BACK, GL_EMISSION, &mesh->vEmissiveColor.r);
		glMaterialf(GL_FRONT_AND_BACK, GL_SHININESS, mesh->fShininess);


		glBindBuffer(GL_ARRAY_BUFFER,mesh->nVBO);
		glBindBuffer(GL_ELEMENT_ARRAY_BUFFER,mesh->nIBO);

		glEnableVertexAttribArray(BoneVertex::FVF::Position);
		glEnableVertexAttribArray(BoneVertex::FVF::Normal);
		glEnableVertexAttribArray(BoneVertex::FVF::Texcoord);
		glEnableVertexAttribArray(BoneVertex::FVF::Color);
		glEnableVertexAttribArray(BoneVertex::FVF::BoneIndices);
		glEnableVertexAttribArray(BoneVertex::FVF::BoneWeights);

		glVertexAttribPointer(BoneVertex::FVF::Position, 3, GL_FLOAT, GL_FALSE, sizeof(BoneVertex),(void*)0);
		glVertexAttribPointer(BoneVertex::FVF::Normal, 3, GL_FLOAT, GL_FALSE, sizeof(BoneVertex),(void*)12);
		glVertexAttribPointer(BoneVertex::FVF::Texcoord, 2, GL_FLOAT, GL_FALSE, sizeof(BoneVertex),(void*)24);
		glVertexAttribPointer(BoneVertex::FVF::Color, 4, GL_FLOAT, GL_FALSE, sizeof(BoneVertex),(void*)32);
		glVertexAttribPointer(BoneVertex::FVF::BoneIndices, 4, GL_UNSIGNED_BYTE, GL_FALSE, sizeof(BoneVertex),(void*)48);
		glVertexAttribPointer(BoneVertex::FVF::BoneWeights, 4, GL_FLOAT, GL_FALSE, sizeof(BoneVertex),(void*)52);

		switch (ai_mesh->mPrimitiveTypes)
		{
		case aiPrimitiveType_POINT:
			glDrawElements(GL_POINTS,ai_mesh->mNumFaces,GL_UNSIGNED_INT,0);
			break;
		case aiPrimitiveType_LINE:
			glDrawElements(GL_LINES,ai_mesh->mNumFaces*2,GL_UNSIGNED_INT,0);
			break;
		case aiPrimitiveType_TRIANGLE:
			glDrawElements(GL_TRIANGLES,ai_mesh->mNumFaces*3,GL_UNSIGNED_INT,0);
			break;
		}

		glDisableVertexAttribArray(BoneVertex::FVF::Position);
		glDisableVertexAttribArray(BoneVertex::FVF::Normal);
		glDisableVertexAttribArray(BoneVertex::FVF::Texcoord);
		glDisableVertexAttribArray(BoneVertex::FVF::Color);
		glDisableVertexAttribArray(BoneVertex::FVF::BoneIndices);
		glDisableVertexAttribArray(BoneVertex::FVF::BoneWeights);

		glBindBuffer(GL_ARRAY_BUFFER,0);
		glBindBuffer(GL_ELEMENT_ARRAY_BUFFER,0);
	}

	// render all child nodes
	for (unsigned int n = 0; n < node->mNumChildren;++n)
		render_node(node->mChildren[n],piMatrix);
}

//////////////////////////////////////////////////////////////////////////
void CAnimateModel::set_material()
{
	aiString filename;
	aiString textureFilename;
	for (unsigned int n = 0; n < scene->mNumMeshes; ++n)
	{
		SkinMesh *mesh=pMeshes[n];
		aiMesh* ai_mesh = scene->mMeshes[n];
		aiMaterial* mtl = scene->mMaterials[ai_mesh->mMaterialIndex];

		if (AI_SUCCESS == mtl->GetTexture(aiTextureType_DIFFUSE, 0, &filename))
		{
			textureFilename = pathName;
			textureFilename.Append(getFileName(filename.C_Str()));
			mesh->texture = CTextureManager::getInstance()->addTexture(textureFilename.C_Str())->getTextureID();
			mesh->isUseTexture=true;
		}
		else
		{
			mesh->texture=0;
			mesh->isUseTexture=false;
		}

		if (AI_SUCCESS != aiGetMaterialColor(mtl, AI_MATKEY_COLOR_AMBIENT, &mesh->vAmbientColor))
		{
			mesh->vAmbientColor=aiColor4D(0.5f, 0.5f, 0.5f, 1.0f);
		}
		else if (mesh->vAmbientColor.a==0 || (mesh->vAmbientColor.r==0 && mesh->vAmbientColor.g==0 && mesh->vAmbientColor.b==0))
		{
			mesh->vAmbientColor=aiColor4D(0.5f, 0.5f, 0.5f, 1.0f);
		}

		if (AI_SUCCESS != aiGetMaterialColor(mtl, AI_MATKEY_COLOR_DIFFUSE, &mesh->vDiffuseColor))
		{
			mesh->vDiffuseColor=aiColor4D(0.8f, 0.8f, 0.8f, 1.0f);
		}
		else if (mesh->vDiffuseColor.a==0 || (mesh->vDiffuseColor.r==0 && mesh->vDiffuseColor.g==0 && mesh->vDiffuseColor.b==0))
		{
			mesh->vDiffuseColor=aiColor4D(0.8f, 0.8f, 0.8f, 1.0f);
		}

		if (AI_SUCCESS != aiGetMaterialColor(mtl, AI_MATKEY_COLOR_SPECULAR, &mesh->vSpecularColor))
		{
			mesh->vSpecularColor=aiColor4D(0.8f, 0.8f, 0.8f, 1.0f);
		}
		else if (mesh->vSpecularColor.a==0 || (mesh->vSpecularColor.r==0 && mesh->vSpecularColor.g==0 && mesh->vSpecularColor.b==0))
		{
			mesh->vSpecularColor=aiColor4D(0.8f, 0.8f, 0.8f, 1.0f);
		}

		if (AI_SUCCESS != aiGetMaterialColor(mtl, AI_MATKEY_COLOR_EMISSIVE, &mesh->vEmissiveColor))
		{
			mesh->vEmissiveColor=aiColor4D(0.1f, 0.1f, 0.1f, 1.0f);
		}
		else if (mesh->vEmissiveColor.a==0 || (mesh->vEmissiveColor.r==0 && mesh->vEmissiveColor.g==0 && mesh->vEmissiveColor.b==0))
		{
			mesh->vEmissiveColor=aiColor4D(0.1f, 0.1f, 0.1f, 1.0f);
		}

		unsigned int max = 1;
		if (AI_SUCCESS != aiGetMaterialFloatArray(mtl, AI_MATKEY_SHININESS, &mesh->fShininess, &max))
		{
			mesh->fShininess=30.0f;
		}
		else if (mesh->fShininess==0)
		{
			mesh->fShininess=30.0f;
		}

	/*	if (AI_SUCCESS != aiGetMaterialFloatArray(mtl, AI_MATKEY_SHININESS_STRENGTH, &mesh->fSpecularStrength, &max))
		{
			mesh->fSpecularStrength=1.0f;
		}*/
	}

}

//////////////////////////////////////////////////////////////////////////
void CAnimateModel::get_bounding_box_for_node(aiNode* node, Vector3D* minv, Vector3D* maxv, aiMatrix4x4 &piMatrix)
{
	aiMatrix4x4 aiMe = node->mTransformation;
	aiMe = piMatrix * aiMe; //父骨骼矩阵(行矩阵)*子骨骼矩阵(行矩阵)(模型视图空间)

	for (int n=0; n < node->mNumMeshes; ++n) 
	{
		aiMesh* ai_mesh = scene->mMeshes[node->mMeshes[n]];
		for (int t = 0; t < ai_mesh->mNumVertices; ++t)
		{
			aiVector3D tmp = ai_mesh->mVertices[t];
			aiTransformVecByMatrix4(&tmp, &aiMe);

			minv->x = min(minv->x, tmp.x);
			minv->y = min(minv->y, tmp.y);
			minv->z = min(minv->z, tmp.z);

			maxv->x = max(maxv->x, tmp.x);
			maxv->y = max(maxv->y, tmp.y);
			maxv->z = max(maxv->z, tmp.z);
		}
	}

	for (int n = 0; n < node->mNumChildren; ++n) {
		get_bounding_box_for_node(node->mChildren[n], minv, maxv, aiMe);
	}
}

void CAnimateModel::calculateBounds(Vector3D *minv, Vector3D *maxv)
{
	Vector3D ai_minv= Vector3D(1e10f,1e10f,1e10f);
	Vector3D ai_maxv= Vector3D(-1e10f,-1e10f,-1e10f);
	//transform为列矩阵,转化为行矩阵
	aiMatrix4x4 piMatrix = transform;
	piMatrix.Transpose();
	get_bounding_box_for_node(scene->mRootNode, &ai_minv, &ai_maxv, piMatrix);

	minv->x=ai_minv.x;minv->y=ai_minv.y;minv->z=ai_minv.z;
	maxv->x=ai_maxv.x;maxv->y=ai_maxv.y;maxv->z=ai_maxv.z;
}

//////////////////////////////////////////////////////////////////////////
void CAnimateModel::create_program()
{
	const char *vertexShaderString=
	{
		"uniform mat4 boneMatrix[60];"
		"uniform mat4 modelViewMatrix;"
		"uniform mat4 modelViewProjectionMatrix;"
		"uniform mat4 normalMatrix;"


		"attribute vec3 in_position;"
		"attribute vec3 in_normal;"
		"attribute vec2 in_texcoord;"
		"attribute vec4 in_color;"
		"attribute vec4 in_boneIndices;"
		"attribute vec4 in_boneWeights;"
		
		"varying vec4 _position;"
		"varying vec3 _normal;"
		"varying vec2 _texcoord;"
		"varying vec4 _color;"		//顶点颜色
		

		"void main()"
		"{"
		"   vec4 weights = in_boneWeights;"
		"   weights.w = 1.0f-dot(weights.xyz,vec3(1, 1, 1));"
		"   vec4 localPos = vec4(in_position, 1.0f);"
		"   vec3 objPos = ((mat4x3)boneMatrix[int(in_boneIndices.x)]*localPos)*weights.x;"
		"        objPos+= ((mat4x3)boneMatrix[int(in_boneIndices.y)]*localPos)*weights.y;"
		"        objPos+= ((mat4x3)boneMatrix[int(in_boneIndices.z)]*localPos)*weights.z;"
		"        objPos+= ((mat4x3)boneMatrix[int(in_boneIndices.w)]*localPos)*weights.w;"

		"   gl_Position=modelViewProjectionMatrix*vec4(objPos,1);"
		"   _position=modelViewMatrix * vec4(objPos,1);"
		"   _normal=normalize((mat3)normalMatrix*in_normal);"
		"   _texcoord=in_texcoord;"
		"   _color=in_color;"
		"}"
	};

	const char *fragmentShaderString =
	{
		"uniform bool useTexture;"
		"uniform sampler2D _MainTex;"

		"varying vec4 _position;"
		"varying vec3 _normal;"
		"varying vec2 _texcoord;"
		"varying vec4 _color;"		//顶点颜色

		"void main()"
		"{"
		"	  vec3 L = normalize(gl_LightSource[0].position.xyz - _position.xyz);"
		"     vec4 dstColor=gl_FrontLightProduct[0].ambient+gl_FrontMaterial.emission;"
		"     float NdotL = max(dot(_normal,L), 0.0);"
		"     if (NdotL>0.0f)"
		"     {"
		"        vec3 E = normalize(-_position.xyz);"
		"		 vec3 R = normalize(-reflect(L,_normal));"
		"        vec4 Idiff = gl_FrontLightProduct[0].diffuse * NdotL;"
		"        vec4 Ispec = gl_FrontLightProduct[0].specular * pow(max(dot(R,E),0.0),gl_FrontMaterial.shininess);"
		"        dstColor+=Idiff+Ispec;"
		"     }"
		"	  vec4 texColor=vec4(1,1,1,1);"
		"     if(useTexture==true)"
		"		 texColor=texture2D(_MainTex, _texcoord)*_color;"
		"     if(texColor.a < 0.1)"
		"        discard;"
		"     gl_FragColor=vec4(texColor.xyz*dstColor.xyz,texColor.w);"
		"}"
	};

	glewInit();

	vertexShader = glCreateShader(GL_VERTEX_SHADER);
	fragmentShader = glCreateShader(GL_FRAGMENT_SHADER);

	glShaderSource(vertexShader, 1, &vertexShaderString, NULL);
	glShaderSource(fragmentShader, 1, &fragmentShaderString, NULL);

	glCompileShader(vertexShader);
	glCompileShader(fragmentShader);

	program = glCreateProgram();

	glAttachShader(program, vertexShader);
	glAttachShader(program, fragmentShader);

	glBindAttribLocation (program, BoneVertex::FVF::Position, "in_position");
	glBindAttribLocation (program, BoneVertex::FVF::Normal, "in_normal");
	glBindAttribLocation (program, BoneVertex::FVF::Texcoord, "in_texcoord");
	glBindAttribLocation (program, BoneVertex::FVF::Color, "in_color");
	glBindAttribLocation (program, BoneVertex::FVF::BoneIndices, "in_boneIndices");
	glBindAttribLocation (program, BoneVertex::FVF::BoneWeights, "in_boneWeights");

	glLinkProgram(program);

}

void CAnimateModel::setColor(float r, float g, float b, float a)
{
	for (unsigned int n = 0; n < scene->mNumMeshes; ++n)
	{
		aiMesh* ai_mesh = scene->mMeshes[n];
		glBindBuffer(GL_ARRAY_BUFFER, pMeshes[n]->nVBO);
		BoneVertex* ptr = (BoneVertex*)glMapBuffer(GL_ARRAY_BUFFER, GL_WRITE_ONLY);
		for (unsigned int i = 0; i < ai_mesh->mNumVertices; ++i)
		{
			ptr[i].color=aiColor4D(r,g,b,a);
		}
		glUnmapBuffer(GL_ARRAY_BUFFER);
		glBindBuffer(GL_ARRAY_BUFFER, 0);
	}
}

//void CAnimateModel::setPosition(float x, float y, float z)
//{
//	position.x = x;
//	position.y = y;
//	position.z = z;
//}
//
//void CAnimateModel::setRotate(float xrot, float yrot, float zrot)
//{
//	rotate.x = xrot;
//	rotate.y = yrot;
//	rotate.z = zrot;
//}
//
//void CAnimateModel::setScale(float sx, float sy, float sz)
//{
//	scale.x = sx;
//	scale.y = sy;
//	scale.z = sz;
//}

void CAnimateModel::setAnimSpeed(float speed)
{
	animSpeed = speed;
}

void CAnimateModel::setRepeat(bool loop)
{
	isLoop = loop;
}

bool CAnimateModel::isPlayComplete()
{
	return isComplete;
}

void CAnimateModel::play()
{
	isPlaying = true;
}

void CAnimateModel::stop()
{
	isPlaying = false;
}

//////////////////////////////////////////////////////////////////////////
void CAnimateModel::setAnimate(int index)
{
	if (NULL!=scene && 0 != scene->mNumAnimations)
	{
		mAnimator->SetAnimIndex(index);
		isPlaying=true;
		isComplete=false;
		passingTimer=0.0;
	}
}

void CAnimateModel::setAnimate(const char*name)
{
	if (NULL != scene && 0 != scene->mNumAnimations)
	{
		for (unsigned int i = 0; i < scene->mNumAnimations; ++i)
		{
			if (mAnimateList[i].compare(name)==0)
			{
				mAnimator->SetAnimIndex(i);
				isPlaying=true;
				isComplete=false;
				passingTimer=0.0;
				break;
			}
		}
	}
}

void CAnimateModel::getAnimateList(std::string **animates, int &number)
{
	assert(NULL != scene && 0 != scene->mNumAnimations);
	number = scene->mNumAnimations;
	*animates = new std::string[number];
	for (unsigned int i = 0; i < number; ++i)
	{
		(*animates)[i] = mAnimateList[i];
	}
}

bool CAnimateModel::isPlayingOver()
{
	return isPlaying;
}

CAnimateModel::~CAnimateModel()
{
	if (AnimateModel::manager.empty())
		return;

	std::map<std::string, std::pair<CAnimateModel *, int>>::iterator find_iter = AnimateModel::manager.find(modelName);
	if (find_iter != AnimateModel::manager.end())
	{
		CAnimateModel *orgin_model = find_iter->second.first;
		find_iter->second.second--;

		if (find_iter->second.second <= 0)
		{
			AnimateModel::manager.erase(find_iter);

			if (scene == NULL)
				return;

			for (unsigned int i = 0; i < scene->mNumMeshes; ++i)
			{
				delete pMeshes[i];
			}
			delete[]pMeshes;
			delete[]mAnimateList;
			delete mAnimator;

			aiReleaseImport(scene);
			glDeleteShader(vertexShader);
			glDeleteShader(fragmentShader);
			glDeleteProgram(program);
		}
	}
}

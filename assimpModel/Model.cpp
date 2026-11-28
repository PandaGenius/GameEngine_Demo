#include "Model.h"

namespace Model
{
	std::map<std::string, std::pair<CModel *,int>> manager;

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
				c.m[i][j] = a.m[i][0]* b.m[0][j] + a.m[i][1]*b.m[1][j] + a.m[i][2]*b.m[2][j] + a.m[i][3]*b.m[3][j];
			}
		}
		return c;
	}
}

void modelQuadTree::creat(modelQuadTree *&tree_root, aiScene*current_ai_scene)
{

}


modelQuadTree::modelQuadTree()
{
	for (int i = 0;i < 4;++i)
	{
		child[i] = NULL;
	}

}





modelQuadTree::~modelQuadTree()
{
	for (int i = 0;i < 4;++i)
	{
		if (child[i] != NULL)
		{
			delete child[i];
			child[i] = NULL;
		}
	}
}

CModel::CModel()
{
	scale = Vector3D(1, 1, 1);
	scene = NULL;
}

void CModel::load(const char *modelName)
{
	/*FILE *pFile = NULL;
	fopen_s(&pFile, "_.txt", "r");
	if (pFile == NULL)
	{
		return;
	}fclose(pFile);*/
	//////////////////////////////////////////////////////////////////////////
	strcpy(this->modelName,modelName);
	strcpy(pathName, getPathName(modelName));

	std::map<std::string, std::pair<CModel *, int>>::iterator find_iter = Model::manager.find(modelName);
	if (find_iter == Model::manager.end()) //没找到
	{
		scene = (aiScene*)aiImportFile(modelName, aiProcessPreset_TargetRealtime_MaxQuality|
			aiProcess_LimitBoneWeights|
			aiProcess_SplitByBoneCount|
			aiProcess_GenSmoothNormals|
			aiProcess_SplitLargeMeshes|
			aiProcess_Triangulate/*|aiProcess_ConvertToLeftHanded*/);

		if (scene == NULL)
			return;


		pMeshes = new Mesh *[scene->mNumMeshes];
		for (int i = 0; i < scene->mNumMeshes; i++)
		{
			pMeshes[i] = new Mesh;
		}

		//创建着色器
		create_program();
		//创建顶点缓冲区
		build_vbo_ibo();
		//加载纹理
		load_textures();
		//设置材质
		set_material();

		Model::manager.insert(std::make_pair(modelName, std::make_pair(this,1)));
	}
	else
	{
		CModel *orgin_model = find_iter->second.first;
		find_iter->second.second++;

		scene = orgin_model->scene;

		if (scene == NULL)
			return;

		pMeshes = orgin_model->pMeshes;

		//着色器
		vertexShader = orgin_model->vertexShader;
		fragmentShader = orgin_model->fragmentShader;
		program = orgin_model->program;
	}
	
	calculateBounds(&scene_min, &scene_max);
	scene_center.x = (scene_min.x + scene_max.x) / 2.0f;
	scene_center.y = (scene_min.y + scene_max.y) / 2.0f;
	scene_center.z = (scene_min.z + scene_max.z) / 2.0f;
}

void CModel::draw(float detlaTime)
{
	if (scene == NULL)
		return;
	
	if (visible == false)
		return;
	//计算从局部到全局的转换矩阵
	Matrix3D scaleMatrix;
	Matrix3D rotateMatrix_X, rotateMatrix_Y, rotateMatrix_Z;
	Matrix3D transMatrix;

	//放缩
	Model::Scale(scaleMatrix,scale.x, scale.y, scale.z);
	//水平翻转
	if (flip == true)
		scaleMatrix._11 *= -1;
	//旋转
	Model::RotateX(rotateMatrix_X, angle.x);
	Model::RotateY(rotateMatrix_Y, angle.y);
	Model::RotateZ(rotateMatrix_Z, angle.z);
	//平移
	Model::Translate(transMatrix,pos.x, pos.y, pos.z);
	local_matrix = Model::Multiply(scaleMatrix, rotateMatrix_Y);
	local_matrix = Model::Multiply(local_matrix, rotateMatrix_X);
	local_matrix = Model::Multiply(local_matrix, rotateMatrix_Z);
	local_matrix = Model::Multiply(local_matrix, transMatrix);
	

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
		world_matrix = Model::Multiply(local_matrix,parent->getWorldMatrix());
	}

	glPushMatrix();
	glColor4fv(world_color.color);
	glMultMatrixf(world_matrix.mat);

	glGetFloatv(GL_MODELVIEW_MATRIX, &transform.a1);	//模型视图矩阵(根骨骼)

	
	GLboolean texEnabled = glIsEnabled(GL_TEXTURE_2D);

	if (scene->mRootNode)
	{
		glUseProgram(program);
		/*GLfloat material_Ka[] = { 0.5f, 0.5f, 0.5f, 1.0f };
		GLfloat material_Kd[] = { 0.5f, 0.5f, 0.5f, 1.0f };
		GLfloat material_Ks[] = { 0.8f, 0.8f, 0.8f, 1.0f };
		GLfloat material_Ke[] = { 0.0f, 0.0f, 0.0f, 0.0f };
		GLfloat material_Se = 20.0f;

		glMaterialfv(GL_FRONT_AND_BACK, GL_AMBIENT, material_Ka);
		glMaterialfv(GL_FRONT_AND_BACK, GL_DIFFUSE, material_Kd);
		glMaterialfv(GL_FRONT_AND_BACK, GL_SPECULAR, material_Ks);
		glMaterialfv(GL_FRONT_AND_BACK, GL_EMISSION, material_Ke);
		glMaterialf(GL_FRONT_AND_BACK, GL_SHININESS, material_Se);*/
	
		render_node(scene->mRootNode,transform);
		//glutSolidTeapot(1.0);
		glUseProgram(NULL);
	}


	if (texEnabled)
		glEnable(GL_TEXTURE_2D);
	else
		glDisable(GL_TEXTURE_2D);


	glColor4f(1, 1, 1, 1);
	glPopMatrix();

}


//////////////////////////////////////////////////////////////////////////
void CModel::build_vbo_ibo()
{
	for (unsigned int n = 0; n < scene->mNumMeshes; ++n)
	{ 
		aiMesh* ai_mesh = scene->mMeshes[n];
		Vertex* pVertices = new Vertex[ai_mesh->mNumVertices];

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
													ai_mesh->mTextureCoords[0][i].y);
			}
			else
				pVertices[i].texcoord = aiVector2D(0, 0);

		}



		// 创建一个顶点缓存区
		glGenBuffers(1, &pMeshes[n]->nVBO);
		glBindBuffer(GL_ARRAY_BUFFER, pMeshes[n]->nVBO);
		glBufferData(GL_ARRAY_BUFFER, ai_mesh->mNumVertices * sizeof(Vertex), pVertices, GL_STATIC_DRAW);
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
				pIndexes[i*nidx+j]= ai_mesh->mFaces[i].mIndices[j];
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
char *CModel::getPathName(const char *name)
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

char *CModel::getFileName(const char *name)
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

void CModel::load_textures()
{
	aiString filename;	// filename
	aiString textureFilename;
	for (int m = 0; m < scene->mNumMaterials; m++)
	{
		if (scene->mMaterials[m]->GetTextureCount(aiTextureType_DIFFUSE)>=1)
		{
			scene->mMaterials[m]->GetTexture(aiTextureType_DIFFUSE, 0, &filename);
			textureFilename = pathName;
			textureFilename.Append(getFileName(filename.C_Str()));
			CTextureManager::getInstance()->addTexture(textureFilename.C_Str());
		}
		
	}
}

//void CModel::generalNormals()
//{
//	
//}

//////////////////////////////////////////////////////////////////////////
void CModel::render_node(aiNode* node,aiMatrix4x4 &piMatrix)
{
	// draw all meshes assigned to this node
	for (unsigned int n = 0; n < node->mNumMeshes; ++n) 
	{
		aiMesh* ai_mesh = scene->mMeshes[node->mMeshes[n]];
		Mesh* mesh = pMeshes[node->mMeshes[n]];

// 		if (ai_mesh->HasBones())
// 		{
// 		}
		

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

		glEnableVertexAttribArray(Vertex::FVF::Position);
		glEnableVertexAttribArray(Vertex::FVF::Normal);
		glEnableVertexAttribArray(Vertex::FVF::Texcoord);
		glEnableVertexAttribArray(Vertex::FVF::Color);

		glVertexAttribPointer(Vertex::FVF::Position, 3, GL_FLOAT, GL_FALSE, sizeof(Vertex),(void*)0);
		glVertexAttribPointer(Vertex::FVF::Normal, 3, GL_FLOAT, GL_FALSE, sizeof(Vertex),(void*)12);
		glVertexAttribPointer(Vertex::FVF::Texcoord, 2, GL_FLOAT, GL_FALSE, sizeof(Vertex),(void*)24);
		glVertexAttribPointer(Vertex::FVF::Color, 4, GL_FLOAT, GL_FALSE, sizeof(Vertex),(void*)32);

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
		
		glDisableVertexAttribArray(Vertex::FVF::Position);
		glDisableVertexAttribArray(Vertex::FVF::Normal);
		glDisableVertexAttribArray(Vertex::FVF::Texcoord);
		glDisableVertexAttribArray(Vertex::FVF::Color);

		glBindBuffer(GL_ARRAY_BUFFER,0);
		glBindBuffer(GL_ELEMENT_ARRAY_BUFFER,0);

		
	}

	// render all child nodes
	for (unsigned int n = 0; n < node->mNumChildren;++n)
		render_node(node->mChildren[n],piMatrix);

}
//////////////////////////////////////////////////////////////////////////
void CModel::set_material()
{
	aiString filename;
	aiString textureFilename;
	for (unsigned int n = 0; n < scene->mNumMeshes; ++n)
	{
		Mesh *mesh=pMeshes[n];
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

		/*if (AI_SUCCESS != aiGetMaterialFloatArray(mtl, AI_MATKEY_SHININESS_STRENGTH, &mesh->fSpecularStrength, &max))
		{
			mesh->fSpecularStrength=1.0f;
		}*/
	}

}


//////////////////////////////////////////////////////////////////////////
void CModel::get_bounding_box_for_node(aiNode* node, Vector3D* minv, Vector3D* maxv, aiMatrix4x4 &piMatrix)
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

void CModel::calculateBounds(Vector3D *minv, Vector3D *maxv)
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
void CModel::create_program()
{
	const char *vertexShaderString =
	{
		"varying vec4 _position;"
		"varying vec3 _normal;"
		"varying vec2 _texcoord;"
		"varying vec4 _color;"		//顶点颜色

		"varying float fogFactor;"      //雾的权重
		"const float LOG2 = 0.442695;"

		"void main()"
		"{"
		"   _position=gl_ModelViewMatrix * gl_Vertex;"
		"   _normal=normalize(gl_NormalMatrix*gl_Normal);"
		"   _texcoord=gl_MultiTexCoord0.st;"
		"   _color=gl_Color;"
		"   gl_Position=gl_ModelViewProjectionMatrix * gl_Vertex;"
		//"gl_FogFragCoord = abs(gl_Position.z);"                                     //这样获得距离效率较高
		//"fogFactor = exp2(-gl_Fog.density * gl_Fog.density * gl_FogFragCoord * gl_FogFragCoord * LOG2);"   //计算雾的权重
		//"fogFactor = clamp(fogFactor, 0.0, 1.0);"       //越界处理

		"float dist = abs(_position.z);"
		"fogFactor = (gl_Fog.end - dist) / (gl_Fog.end - gl_Fog.start);"
		"fogFactor*=exp2(-gl_Fog.density * gl_Fog.density*LOG2);"
		"fogFactor = clamp(fogFactor, 0.0, 1.0);"
	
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
			"varying float fogFactor;"      //雾的权重
	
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
			"	  vec4 texColor=_color;"
			"     if(useTexture==true)"
			"		 texColor=texture2D(_MainTex, _texcoord)*_color;"
			"     if(texColor.a < 0.1)"
			"        discard;"
			"     gl_FragColor=mix(gl_Fog.color, vec4(texColor.xyz*dstColor.xyz,texColor.w),fogFactor);"
			//"     gl_FragColor= vec4(texColor.xyz*dstColor.xyz,texColor.w);"
			"}"
		};


	//const char *vertexShaderString =
	//{
	//	"varying vec4 _position;"
	//	"varying vec3 _normal;"
	//	"varying vec2 _texcoord;"
	//	"varying vec4 _color;"		//顶点颜色

	//	"void main()"
	//	"{"
	//	"   _position=gl_ModelViewMatrix * gl_Vertex;"
	//	"   _normal=normalize(gl_NormalMatrix*gl_Normal);"
	//	"   _texcoord=gl_MultiTexCoord0.st;"
	//	"   _color=gl_Color;"
	//	"   gl_Position=gl_ModelViewProjectionMatrix * gl_Vertex;"
	//	"}"
	//};

	//const char *fragmentShaderString =
	//{
	//	"uniform bool useTexture;"
	//	"uniform sampler2D _MainTex;"

	//	"varying vec4 _position;"
	//	"varying vec3 _normal;"
	//	"varying vec2 _texcoord;"
	//	"varying vec4 _color;"		//顶点颜色

	//	"void main()"
	//	"{"
	//	"	  vec3 L = normalize(gl_LightSource[0].position.xyz - _position.xyz);"
	//	"     vec4 dstColor=gl_FrontLightProduct[0].ambient+gl_FrontMaterial.emission;"
	//	"     float NdotL = max(dot(_normal,L), 0.0);"
	//	"     if (NdotL>0.0f)"
	//	"     {"
	//	"        vec3 E = normalize(-_position.xyz);"
	//	"		 vec3 R = normalize(-reflect(L,_normal));"
	//	"        vec4 Idiff = gl_FrontLightProduct[0].diffuse * NdotL;"
	//	"        vec4 Ispec = gl_FrontLightProduct[0].specular * pow(max(dot(R,E),0.0),gl_FrontMaterial.shininess);"
	//	"        dstColor+=Idiff+Ispec;"
	//	"     }"
	//	"	  vec4 texColor=vec4(1,1,1,1);"
	//	"     if(useTexture==true)"
	//	"		 texColor=texture2D(_MainTex, _texcoord)*_color;"
	//	"     if(texColor.a < 0.1)"
	//	"        discard;"
	//	"     gl_FragColor=vec4(texColor.xyz*dstColor.xyz,texColor.w);"
	//	"}"
	//};
	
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

	/*glBindAttribLocation(program, Vertex::FVF::Position, "in_position");
	glBindAttribLocation(program, Vertex::FVF::Normal, "in_normal");
	glBindAttribLocation(program, Vertex::FVF::Texcoord, "in_texcoord");
	glBindAttribLocation(program, Vertex::FVF::Color, "in_color");*/

	glLinkProgram(program);
	
}

//////////////////////////////////////////////////////////////////////////
void CModel::setColor(float r, float g, float b, float a)
{
	for (unsigned int n = 0; n < scene->mNumMeshes; ++n)
	{
		aiMesh* ai_mesh = scene->mMeshes[n];
		glBindBuffer(GL_ARRAY_BUFFER, pMeshes[n]->nVBO);
		Vertex* ptr = (Vertex*)glMapBuffer(GL_ARRAY_BUFFER, GL_WRITE_ONLY);
		for (unsigned int i = 0; i < ai_mesh->mNumVertices; ++i)
		{
			ptr[i].color=aiColor4D(r,g,b,a);
		}
		glUnmapBuffer(GL_ARRAY_BUFFER);
		glBindBuffer(GL_ARRAY_BUFFER, 0);
	}
}

//void CModel::setPosition(float x, float y, float z)
//{
//	position.x = x;
//	position.y = y;
//	position.z = z;
//}
//
//void CModel::setRotate(float xrot, float yrot, float zrot)
//{
//	rotate.x = xrot;
//	rotate.y = yrot;
//	rotate.z = zrot;
//}
//
//void CModel::setScale(float sx, float sy, float sz)
//{
//	scale.x = sx;
//	scale.y = sy;
//	scale.z = sz;
//}

void CModel::setModelCount(int c)
{
	std::map<std::string, std::pair<CModel *, int>>::iterator find_iter = Model::manager.find(modelName);
	if (find_iter != Model::manager.end())
	{
		CModel *orgin_model = find_iter->second.first;
		find_iter->second.second=c;
	}
}

int CModel::getModelCount()
{
	std::map<std::string, std::pair<CModel *, int>>::iterator find_iter = Model::manager.find(modelName);
	if (find_iter != Model::manager.end())
	{
		CModel *orgin_model = find_iter->second.first;
		return find_iter->second.second;
	}
	return 0;
}

void CModel::addModelCount(int c)
{
	std::map<std::string, std::pair<CModel *, int>>::iterator find_iter = Model::manager.find(modelName);
	if (find_iter != Model::manager.end())
	{
		CModel *orgin_model = find_iter->second.first;
		find_iter->second.second+=c;
	}
}


CModel::~CModel()
{
	if (Model::manager.empty())
		return;

	std::map<std::string, std::pair<CModel *, int>>::iterator find_iter = Model::manager.find(modelName);
	if (find_iter != Model::manager.end())
	{
		CModel *orgin_model = find_iter->second.first;
		find_iter->second.second--;

		if (find_iter->second.second <= 0)
		{
			Model::manager.erase(find_iter);

			if (scene == NULL)
				return;

			for (unsigned int i = 0; i < scene->mNumMeshes; ++i)
			{
				delete pMeshes[i];
			}
			delete[]pMeshes;
			aiReleaseImport(scene);
			glDeleteShader(vertexShader);
			glDeleteShader(fragmentShader);
			glDeleteProgram(program);
		}
	}
}
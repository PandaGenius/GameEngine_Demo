#include "Engine.h"

CFbxModel::CFbxModel()
{	
	pManager = NULL;
	pScene = NULL;
	pManager = FbxManager::Create();
	if (!pManager)
	{
		//出错处理
		MessageBox(CPlateForm::getInstance()->getHwnd(), L"初始化出错", L"错误", NULL);
	}
	iOS = FbxIOSettings::Create(pManager, IOSROOT);
	pManager->SetIOSettings(iOS);
	pScene = FbxScene::Create(pManager, "My Scene");
}



bool CFbxModel::LoadScene(FbxManager* pManager, FbxDocument* pScene, const char* pFilename)
{
	bool lStatus;
	// Create an importer. 
	FbxImporter* lImporter = FbxImporter::Create(pManager, "");
	//Initialize the importer by providing a filename. 
	const bool lImportStatus = lImporter->Initialize(pFilename, -1, pManager->GetIOSettings());
	if (!lImportStatus)
	{
		//出错处理
		MessageBox(CPlateForm::getInstance()->getHwnd(), L"载入失败", L"错误", NULL);
	}
	// Import the scene.
	lStatus = lImporter->Import(pScene);
	// Destroy the importer.
	lImporter->Destroy();
	return lStatus;
}


//1.递归处理根节点
//获得根结点：KFbxNode* root = scene->GetRootNode();
//递归处理每个结点：
void CFbxModel::ProcessNode(FbxNode* pNode)
{
	this->pNode = pNode;
	if (pNode->GetNodeAttribute())
	{
		switch (pNode->GetNodeAttribute()->GetAttributeType())
		{
		case FbxNodeAttribute::eMarker: break;
		case FbxNodeAttribute::eSkeleton: break;
		case FbxNodeAttribute::eMesh :/*ProcessMesh(nodeAtt)*/ break;
		case FbxNodeAttribute::eCamera: break;
		case FbxNodeAttribute::eLight: break;
		case FbxNodeAttribute::eBoundary: break;
		case FbxNodeAttribute::eOpticalMarker: break;
		case FbxNodeAttribute::eOpticalReference: break;
		case FbxNodeAttribute::eCameraSwitcher: break;
		case FbxNodeAttribute::eNull: break;
		case FbxNodeAttribute::ePatch: break;
		case FbxNodeAttribute::eNurbsSurface: break;
		case FbxNodeAttribute::eNurbsCurve: break;
		case FbxNodeAttribute::eTrimNurbsSurface: break;
		}
	}
	for (int i = 0; i < pNode->GetChildCount(); ++i)
	{
		ProcessNode(pNode->GetChild(i));
	}
}


void CFbxModel::ProcessMesh(FbxNode* pNode)
{
	FbxMesh* pMesh = pNode->GetMesh();
	if (pMesh == NULL) { return; }

	Vector3D vertex[3];
	sColor color[3];
	Vector3D normal[3];
	Vector3D tangent[3];
	Vector2 uv[3][2];

	int triangleCount = pMesh->GetPolygonCount();
	int vertexCounter = 0;

	for (int i = 0; i < triangleCount; ++i)
	{
		for (int j = 0; j < 3; ++j)
		{
			int ctrlPointIndex = pMesh->GetPolygonVertex(i, j);
			// Read the vertex 
			//FbxNode
			//readvertex(pMesh, ctrlPointIndex, &vertex[j]);

			// Read the color of each vertex 

			//ReadColor(pMesh, ctrlPointIndex, vertexCounter, &color[j]);

			// Read the UV of each vertex 

			for (int k = 0; k < 2; ++k)

			{

				//ReadUV(pMesh, ctrlPointIndex, pMesh->GetTextureUVIndex(i, j), k, &(uv[j][k]));
			}

			// Read the normal of each vertex 

			//ReadNormal(pMesh, ctrlPointIndex, vertexCounter, &normal[j]);

			// Read the tangent of each vertex 

			//ReadTangent(pMesh, ctrlPointIndex, vertexCounter, &tangent[j]);

			vertexCounter++;

		}
		// 根据读入的信息组装三角形，并以某种方式使用即可，比如存入到列表中、保存到文件等...
	}
}

CFbxModel::~CFbxModel()
{

}

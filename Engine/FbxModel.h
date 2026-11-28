#pragma once

class CFbxModel
{
private:
	FbxManager* pManager;
	FbxScene* pScene;
	FbxIOSettings* iOS;
	FbxNode *pNode;

public:
	bool LoadScene(FbxManager* pManager, FbxDocument* pScene, const char* pFilename);
	void ProcessNode(FbxNode* pNode);
	void ProcessMesh(FbxNode* pNode);
	CFbxModel();
	~CFbxModel();
};
#include "Engine.h"



namespace U3D
{

	CNode::CNode()
	{
		scale = Vector3D(1.0,1.0,1.0);
		anchor = Vector3D(0.5f,0.5f,0.5f);
		pos = Vector3D(0,0,0);
		visible = true;
		flip = false;
		angle = Vector3D{ 0,0,0 };
		parent = NULL;
		//GetCurrentDirectoryA(1000, DirectoryPath);//获取当前工作目录的函数
	}

	void CNode::BuildVBOs(Vector3D *pVertices, Vector2 *pTexCoord)
	{
		this->pVertices = pVertices;
		this->pTexCoords = pTexCoord;
		m_nVBOVertices = 0;
		m_nVBOTexCoords = 0;
		glewInit(); //好像是为了使用ARB
		glGenBuffersARB(1, &m_nVBOVertices);// 创建一个顶点缓存，并把顶点数据绑定到缓存	
		glBindBufferARB(GL_ARRAY_BUFFER_ARB, m_nVBOVertices);//把对应的名字绑定上
		glBufferDataARB(GL_ARRAY_BUFFER_ARB, nVertexCount*3 * sizeof(float), pVertices, GL_STATIC_DRAW_ARB);//给顶点的数量，数据和模式
		
		glGenBuffersARB(1, &m_nVBOTexCoords); // 创建一个纹理缓存，并把纹理数据绑定到缓存
		glBindBufferARB(GL_ARRAY_BUFFER_ARB, m_nVBOTexCoords);//把对应的名字绑定上
		glBufferDataARB(GL_ARRAY_BUFFER_ARB, nVertexCount*2 * sizeof(float), pTexCoord, GL_STATIC_DRAW_ARB);//给顶点的数量，数据和模式

		// 删除分配的内存
		delete[] pVertices; pVertices = NULL;
		delete[] pTexCoord; pTexCoord = NULL;
	}
}


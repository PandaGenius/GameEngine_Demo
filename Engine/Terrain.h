#pragma once

namespace U3D
{		
	//顶点结构体
	struct VSVERTEX
	{
		Vector3D Position;			//位置
		Vector3D Normal;			//法线朝哪
		Vector2  TexCoord;			//大图纹理坐标
		Vector2  TexCoord_map;		//混合图的纹理坐标
	};


	class CTerrain:public Cobject
	{
	private:
		static int CurrentTex;//通过小键盘控制纹理1：草地 2：沙子 3：岩石
		CUI_Label *label;
		int  index;
		GLfloat step_wid;
		GLfloat step_len;
		static GLuint map_width;	//地图宽等价于pixel_width；
		static GLuint map_length;	////地图长等价于pixel_len;
		static GLuint pixel_width;	 //地图像素宽//单位应该是米
		static GLuint pixel_length; //地图像素长//单位应该是米
		static GLuint vertx_nums;	//地图的水平顶点数
		static GLuint verty_nums;	//地图的垂直顶点数
		static bool exist;
		static GLfloat height_ratio; //高度缩放比例
		static CCTexture *heightMap;	// 保存高度数据
		GLuint terrain_tex;		//地面纹理ID

		CCTexture *terrain_bw;		//黑白纹理
		//0:grass 1:sand 2:sandNight;
		CCTexture *terrain_brush[4];//4个画刷纹理

	private:
		int TileNum;								//图块数量
		CCTexture *m_TexTile;						//图块数组
		CCTexture *resultTexture;					//结果图

	private:
		GLAABB3D *AABBMATRIX;//AABB矩阵(摄像机剪裁)
		VSVERTEX *m_VerTexs;//所有的顶点数
		

	public:
		CTerrain(char *file, GLuint wid, GLuint len);
		void buildVBOs();      //构建所有顶点
		void texGen();					//初始化混合纹理
		void draw(float deltaTime);					//画
		void drawDebug();
		void update();
		static float getHeight(int x,int z);//直接获取高度图上的高度点
		static float getFilpHeightX(int x,int z);//获取X翻转后的高度图上的高度点
		static float getPixelHeight(int x, int z);//获取像素里的高度点
		float _getHeight(float x,float y);//用线性插值算出的精度更高的高度点
		void LoadTerrainTile(CCTexture a[], int num);
		void brush_CircleFill(GLubyte *alphaTexData, int xc, int yc, int r);
		void erase_CircleFill(GLubyte *alphaTexData, int xc, int yc, int r);

		////////////////////地形2.0函数///////////////////////////////////////////////////
		void createAABBMATRIX();
		void cullQuatNode(int iX, int iZ, int iEdgeVertNum, GLPlane *pPlanes);
		void setAABBMATRIX(int iX,int iY,GLAABB3D &aabb);
		GLAABB3D* getAABBMATRIX(int iX,int iY);
		VSVERTEX *getRealData(int x, int z);
		static bool getIsCunzai() { return exist;}
		
		//3.0版本函数
		bool getVertex(float px, float pz, Vector3D * vertexs);//判断人是不是在地形上

		CTerrain();
		~CTerrain();
	};

}

//delete m_TexTile;
//delete heightMap;
//delete resultTexture;
//
//for(int i=0;i<(vertx_nums-1)*(verty_nums-1);++i)
//{ 
//	delete &m_pVertices[i];
//	delete &m_pTexCoords[i];
//	delete &m_pNormals[i];
//}

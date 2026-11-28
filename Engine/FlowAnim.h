#pragma once
//#include <d3dx9.h>
//#include <math.h>
//
////////////////////////////////////////////////////////////////////////////
////渐进圆
////////////////////////////////////////////////////////////////////////////
//class DX_CircleAnim
//{
//private:
//	LPDIRECT3DVERTEXBUFFER9 m_pVertexBuffer;
//	LPDIRECT3DTEXTURE9 m_pTextures;
//	LPDIRECT3DDEVICE9 m_pd3dDevice;
//	struct CUSTOMVERTEX_RHW
//	{
//		FLOAT x, y, z,rhw;      // The untransformed, 3D position for the vertex
//		DWORD color;        // The vertex color
//		FLOAT tu,tv;
//		enum FVF
//		{
//			FVF_Flags =D3DFVF_XYZRHW|D3DFVF_DIFFUSE|D3DFVF_TEX1
//		};
//	};
//
//	DWORD verticeNum;		//所有顶点
//	float verticePerRad;    //每个顶点对应的弧度
//	float totalTimer;
//	float curTimer;
//	bool isPlaying;
//	float curVertice;
//public:
//	DX_CircleAnim(LPDIRECT3DDEVICE9 pd3dDevice,int dstX,int dstY,float radius,DWORD color=0xffffffff,char* strFilename=NULL);
//	void setTotalTimer(float timer);
//	void play();
//	void stop();
//	void update(float durTime);
//	~DX_CircleAnim(void);
//};
//
//void DX_CircleAnim::setTotalTimer(float timer)
//{
//	totalTimer=timer;
//}
//
//void DX_CircleAnim::play()
//{
//	isPlaying=true;
//	curTimer=0;
//	curVertice=0;
//}
//void DX_CircleAnim::stop()
//{
//	isPlaying=false;
//}
//DX_CircleAnim::DX_CircleAnim(LPDIRECT3DDEVICE9 pd3dDevice,int dstX,int dstY,float radius,DWORD color,char* strFilename)
//{
//	setTotalTimer(1);
//	m_pd3dDevice=pd3dDevice;
//	m_pTextures=NULL;
//	if (strFilename!=NULL)
//	{
//		D3DXCreateTextureFromFile(pd3dDevice,strFilename,&m_pTextures);
//	}
//
//	verticePerRad=1.0f/radius;
//	verticeNum=(DWORD)(2*D3DX_PI/verticePerRad)+2;
//
//	pd3dDevice->CreateVertexBuffer(verticeNum*sizeof(CUSTOMVERTEX_RHW),
//		D3DUSAGE_WRITEONLY,CUSTOMVERTEX_RHW::FVF_Flags,D3DPOOL_MANAGED,&m_pVertexBuffer,NULL);
//
//	CUSTOMVERTEX_RHW *pVertices;
//	m_pVertexBuffer->Lock(0,verticeNum*sizeof(CUSTOMVERTEX_RHW),(void **)&pVertices,0);
//	pVertices[0].tu=0.5f;
//	pVertices[0].tv=0.5f;
//	pVertices[0].color=color;
//	pVertices[0].x=(float)dstX;
//	pVertices[0].y=(float)dstY;
//	pVertices[0].z=0.0f;
//	pVertices[0].rhw=1.0f;
//	for (DWORD i=1;i<verticeNum;i++)
//	{
//		float beta=(i-1)*verticePerRad;
//		pVertices[i].tu=0.5f*(sin(beta)+1.0f);
//		pVertices[i].tv=0.5f*(1.0f-cos(beta));
//
//		pVertices[i].color = color;
//		pVertices[i].x = radius*sin(beta)+dstX;
//		pVertices[i].y = dstY-radius*cos(beta);
//		pVertices[i].z = 0.0f;
//		pVertices[i].rhw = 1.0f;
//	}
//
//	m_pVertexBuffer->Unlock();
//}
//
//
//void DX_CircleAnim::update(float durTime)
//{
//	if (isPlaying==true)
//	{
//		curTimer+=durTime;
//		curVertice=(curTimer/totalTimer)*(verticeNum-2);
//		if (curVertice>verticeNum-2)
//		{
//			curVertice=verticeNum-2;
//			stop();
//		}
//	}
//		
//
//
//	m_pd3dDevice->SetRenderState(D3DRS_ALPHABLENDENABLE, TRUE);
//	m_pd3dDevice->SetRenderState(D3DRS_SRCBLEND, D3DBLEND_SRCALPHA);
//	m_pd3dDevice->SetRenderState(D3DRS_DESTBLEND, D3DBLEND_INVSRCALPHA);
//
//	if (m_pTextures!=NULL)
//	{
//		m_pd3dDevice->SetTexture(0,m_pTextures);
//
//		m_pd3dDevice->SetTextureStageState( 0, D3DTSS_COLOROP,   D3DTOP_MODULATE );
//		m_pd3dDevice->SetTextureStageState( 0, D3DTSS_COLORARG1, D3DTA_TEXTURE );
//		m_pd3dDevice->SetTextureStageState( 0, D3DTSS_COLORARG2, D3DTA_DIFFUSE );
//
//		m_pd3dDevice->SetTextureStageState( 0, D3DTSS_ALPHAOP,   D3DTOP_MODULATE );
//		m_pd3dDevice->SetTextureStageState( 0, D3DTSS_ALPHAARG1, D3DTA_TEXTURE );
//		m_pd3dDevice->SetTextureStageState( 0, D3DTSS_ALPHAARG2, D3DTA_DIFFUSE );
//
//	}
//	else
//	{
//		m_pd3dDevice->SetTextureStageState( 0, D3DTSS_COLOROP,   D3DTOP_SELECTARG1 );
//		m_pd3dDevice->SetTextureStageState( 0, D3DTSS_COLORARG1, D3DTA_DIFFUSE );
//
//		m_pd3dDevice->SetTextureStageState( 0, D3DTSS_ALPHAOP,   D3DTOP_SELECTARG1 );
//		m_pd3dDevice->SetTextureStageState( 0, D3DTSS_ALPHAARG1, D3DTA_DIFFUSE );
//	}
//
//	m_pd3dDevice->SetStreamSource(0,m_pVertexBuffer,0,sizeof(CUSTOMVERTEX_RHW));
//	m_pd3dDevice->SetFVF(CUSTOMVERTEX_RHW::FVF_Flags);
//	m_pd3dDevice->DrawPrimitive(D3DPT_TRIANGLEFAN,0,curVertice);
//
//	m_pd3dDevice->SetRenderState(D3DRS_ALPHABLENDENABLE, FALSE);
//	m_pd3dDevice->SetTextureStageState( 0, D3DTSS_ALPHAOP,   D3DTOP_DISABLE );
//}
//DX_CircleAnim::~DX_CircleAnim(void)
//{
//	m_pVertexBuffer->Release();
//	if (m_pTextures!=NULL)
//		m_pTextures->Release();
//}
//
//
////////////////////////////////////////////////////////////////////////////
////渐进矩形
////////////////////////////////////////////////////////////////////////////
//class DX_RectangleAnim
//{
//private:
//	LPDIRECT3DVERTEXBUFFER9 m_pVertexBuffer;
//	LPDIRECT3DTEXTURE9 m_pTextures;
//	LPDIRECT3DDEVICE9 m_pd3dDevice;
//	struct CUSTOMVERTEX_RHW
//	{
//		FLOAT x, y, z,rhw;      // The untransformed, 3D position for the vertex
//		DWORD color;        // The vertex color
//		FLOAT tu,tv;
//		enum FVF
//		{
//			FVF_Flags =D3DFVF_XYZRHW|D3DFVF_DIFFUSE|D3DFVF_TEX1
//		};
//	};
//
//	DWORD verticeNum;		//所有顶点
//	float totalTimer;
//	float curTimer;
//	bool isPlaying;
//	float curVertice;
//public:
//	DX_RectangleAnim(LPDIRECT3DDEVICE9 pd3dDevice,int dstX,int dstY,int wid,int hei,DWORD color=0xffffffff,char* strFilename=NULL);
//	void setTotalTimer(float timer);
//	void play();
//	void stop();
//	void update(float durTime);
//	~DX_RectangleAnim(void);
//};
//
//void DX_RectangleAnim::setTotalTimer(float timer)
//{
//	totalTimer=timer;
//}
//
//void DX_RectangleAnim::play()
//{
//	isPlaying=true;
//	curTimer=0;
//	curVertice=0;
//}
//void DX_RectangleAnim::stop()
//{
//	isPlaying=false;
//}
//DX_RectangleAnim::DX_RectangleAnim(LPDIRECT3DDEVICE9 pd3dDevice,int dstX,int dstY,int wid,int hei,DWORD color,char* strFilename)
//{
//	setTotalTimer(1);
//	m_pd3dDevice=pd3dDevice;
//	m_pTextures=NULL;
//	if (strFilename!=NULL)
//	{
//		D3DXCreateTextureFromFile(pd3dDevice,strFilename,&m_pTextures);
//	}
//
//
//	//上边右一半
//	DWORD vecNum1=(DWORD)((wid+2)/2.0);
//	//右边
//	DWORD vecNum2=(DWORD)hei;
//	//下边
//	DWORD vecNum3=(DWORD)wid;
//	//左边
//	DWORD vecNum4=(DWORD)hei;
//	//上边左一半
//	DWORD vecNum5=wid+1-vecNum1-1;
//
//	verticeNum=vecNum1+vecNum2+vecNum3+vecNum4+vecNum5+2;
//
//	pd3dDevice->CreateVertexBuffer(verticeNum*sizeof(CUSTOMVERTEX_RHW),
//		D3DUSAGE_WRITEONLY,CUSTOMVERTEX_RHW::FVF_Flags,D3DPOOL_MANAGED,&m_pVertexBuffer,NULL);
//
//	DWORD iNums=0;
//
//	CUSTOMVERTEX_RHW *pVertices;
//	m_pVertexBuffer->Lock(0,verticeNum*sizeof(CUSTOMVERTEX_RHW),(void **)&pVertices,0);
//	//中心点
//	pVertices[iNums].tu=0.5f;
//	pVertices[iNums].tv=0.5f;
//	pVertices[iNums].color=color;
//	pVertices[iNums].x=(float)dstX;
//	pVertices[iNums].y=(float)dstY;
//	pVertices[iNums].z=0.0f;
//	pVertices[iNums].rhw=1.0f;
//	++iNums;
//	//上边右一半
//	for (DWORD i=0;i<vecNum1;i++)
//	{
//		pVertices[iNums].tu=(i+(wid+1-vecNum1))/(float)wid;
//		pVertices[iNums].tv=0;
//
//		pVertices[iNums].color = color;
//		pVertices[iNums].x = i+dstX;
//		pVertices[iNums].y = dstY-hei/2.0;
//		pVertices[iNums].z = 0.0f;
//		pVertices[iNums].rhw = 1.0f;
//		++iNums;
//	}
//	//右边
//	for (DWORD i=0;i<vecNum2;i++)
//	{
//		pVertices[iNums].tu=1;
//		pVertices[iNums].tv=(i+1)/(float)hei;
//
//		pVertices[iNums].color = color;
//		pVertices[iNums].x = wid/2.0+dstX;
//		pVertices[iNums].y = dstY-hei/2.0+(i+1);
//		pVertices[iNums].z = 0.0f;
//		pVertices[iNums].rhw = 1.0f;
//		++iNums;
//	}
//	//下边
//	for (DWORD i=0;i<vecNum3;i++)
//	{
//		pVertices[iNums].tu=(wid-i-1)/(float)wid;
//		pVertices[iNums].tv=1;
//
//		pVertices[iNums].color = color;
//		pVertices[iNums].x = wid/2.0+dstX-(i+1);
//		pVertices[iNums].y = dstY+hei/2.0;
//		pVertices[iNums].z = 0.0f;
//		pVertices[iNums].rhw = 1.0f;
//		++iNums;
//	}
//	//左边
//	for (DWORD i=0;i<vecNum4;i++)
//	{
//		pVertices[iNums].tu=0;
//		pVertices[iNums].tv=(hei-i-1)/(float)hei;
//
//		pVertices[iNums].color = color;
//		pVertices[iNums].x = dstX-wid/2.0;
//		pVertices[iNums].y = dstY+hei/2.0-(i+1);
//		pVertices[iNums].z = 0.0f;
//		pVertices[iNums].rhw = 1.0f;
//		++iNums;
//	}
//	//上边左一半
//	for (DWORD i=0;i<vecNum5+1;i++)
//	{
//		pVertices[iNums].tu=(i+1)/(float)wid;
//		pVertices[iNums].tv=0;
//
//		pVertices[iNums].color = color;
//		pVertices[iNums].x = dstX-wid/2.0+(i+1);
//		pVertices[iNums].y = dstY-hei/2.0;
//		pVertices[iNums].z = 0.0f;
//		pVertices[iNums].rhw = 1.0f;
//		++iNums;
//	}
//
//	m_pVertexBuffer->Unlock();
//}
//
//
//void DX_RectangleAnim::update(float durTime)
//{
//	if (isPlaying==true)
//	{
//		curTimer+=durTime;
//		curVertice=(curTimer/totalTimer)*(verticeNum-2);
//		if (curVertice>verticeNum-2)
//		{
//			curVertice=verticeNum-2;
//			stop();
//		}
//	}
//
//
//
//	m_pd3dDevice->SetRenderState(D3DRS_ALPHABLENDENABLE, TRUE);
//	m_pd3dDevice->SetRenderState(D3DRS_SRCBLEND, D3DBLEND_SRCALPHA);
//	m_pd3dDevice->SetRenderState(D3DRS_DESTBLEND, D3DBLEND_INVSRCALPHA);
//
//	if (m_pTextures!=NULL)
//	{
//		m_pd3dDevice->SetTexture(0,m_pTextures);
//
//		m_pd3dDevice->SetTextureStageState( 0, D3DTSS_COLOROP,   D3DTOP_MODULATE );
//		m_pd3dDevice->SetTextureStageState( 0, D3DTSS_COLORARG1, D3DTA_TEXTURE );
//		m_pd3dDevice->SetTextureStageState( 0, D3DTSS_COLORARG2, D3DTA_DIFFUSE );
//
//		m_pd3dDevice->SetTextureStageState( 0, D3DTSS_ALPHAOP,   D3DTOP_MODULATE );
//		m_pd3dDevice->SetTextureStageState( 0, D3DTSS_ALPHAARG1, D3DTA_TEXTURE );
//		m_pd3dDevice->SetTextureStageState( 0, D3DTSS_ALPHAARG2, D3DTA_DIFFUSE );
//
//	}
//	else
//	{
//		m_pd3dDevice->SetTextureStageState( 0, D3DTSS_COLOROP,   D3DTOP_SELECTARG1 );
//		m_pd3dDevice->SetTextureStageState( 0, D3DTSS_COLORARG1, D3DTA_DIFFUSE );
//
//		m_pd3dDevice->SetTextureStageState( 0, D3DTSS_ALPHAOP,   D3DTOP_SELECTARG1 );
//		m_pd3dDevice->SetTextureStageState( 0, D3DTSS_ALPHAARG1, D3DTA_DIFFUSE );
//	}
//
//	m_pd3dDevice->SetStreamSource(0,m_pVertexBuffer,0,sizeof(CUSTOMVERTEX_RHW));
//	m_pd3dDevice->SetFVF(CUSTOMVERTEX_RHW::FVF_Flags);
//	m_pd3dDevice->DrawPrimitive(D3DPT_TRIANGLEFAN,0,curVertice);
//
//	m_pd3dDevice->SetRenderState(D3DRS_ALPHABLENDENABLE, FALSE);
//	m_pd3dDevice->SetTextureStageState( 0, D3DTSS_ALPHAOP,   D3DTOP_DISABLE );
//}
//DX_RectangleAnim::~DX_RectangleAnim(void)
//{
//	m_pVertexBuffer->Release();
//	if (m_pTextures!=NULL)
//		m_pTextures->Release();
//}
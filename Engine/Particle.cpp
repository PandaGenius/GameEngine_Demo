#include "Engine.h"


CParticleSystem::CParticleSystem()
{
	glewInit();
	m_dwType = EMITTERTYPE_PLANAR_ROUND;//发射器类型:面型.圆
	m_EmitWidth = 50.0f; //发射宽度
	m_EmitHeight = 50.0f; //发射高度
	m_EmitVel = 100.0f; //发射速度
	m_EmitRate = 64; //发射率
	m_EmitAngle = GL_PI*0.02f; //发射角度

	m_fTime = 0.0f; //总的运行时间
	m_fGravity = -9.8f; // 引力 Y为-
	m_fAccele = 0.0f; //运动加速度
	m_fParticleLife = 3.0f; //粒子生命
	m_fParticleFade = 2.0f; // 衰减
	m_fParticleSize = 16.0f; //大小

	m_dwParticles = 0;
	m_dwParticlesLim = 4096; //粒子最大总量


	m_dwFlush = 512;				//小块粒子
	m_dwDiscard = m_dwFlush * 2;	//缓冲区大小
	m_dwBase = m_dwDiscard;		//缓冲区的起始位置

	pos = Vector3D(0, 0, 0); //世界坐标的位置

	m_vDirection = Vector3D(0, 0, 1);//发射器的初始方向

	m_HollowEllipsoidNum = 0;

	m_clrEmit = 0xFFFF8040; //发射颜色
	m_clrFade = 0x018080FF; //衰减色

	m_blendType = SBT_OPAQUE;

	visible = false;
	m_once = false;
	m_shootState = false;

	m_lastParticle = NULL;
	m_dwParticlesTol = 0;

	SetYawPitch(0, -90.0f); //设置XY角度

	m_pParticles = NULL;
	m_pParticlesFree = NULL;
	m_pVB = 0;
	
	RestoreDeviceObjects();  //创建顶点缓冲
}


//-----------------------------------------------------------------------------
// Summ:	更新粒子链表
// Desc:	更新粒子链表
//-----------------------------------------------------------------------------
HRESULT CParticleSystem::Update(float fElapsedTime)
{
	PARTICLE *pParticle, **ppParticle;
	Vector3D vDirLocal;   //粒子的本地坐标
	Vector3D vAccLocal;   //粒子的加速度
	Vector3D vPosLocal;	

	DWORD vColorLocal; //颜色

	if(fElapsedTime>1.0) return S_OK;

	m_fTime += fElapsedTime; // 加上运行时间,下一步的运行时间

	ppParticle = &m_pParticles; //得到链表

	//更新粒子状态
	while( *ppParticle )
	{    pParticle = *ppParticle; //指向一个结点
	// 计算新位置
	float fT = m_fTime - pParticle->m_fTime0; // 得到当前粒子的运行时间

	//设置加速度

	//落下时
	//衰减
	pParticle->m_fFade -= fElapsedTime; //计算衰减

	pParticle->m_vPos    = pParticle->m_vVel0 * fT +(pParticle->m_vAccel0 * 0.5f) * (fT * fT) + pParticle->m_vPos0; //计算位置
	pParticle->m_vPos.y += (0.5f * m_fGravity) * (fT * fT); //计算重力,加1/2at*t
	pParticle->m_vVel.y  = pParticle->m_vVel0.y + m_fGravity * fT; // 计算重力加速度


	//删除旧粒子（一个粒子生命结束）//链表结构越向后，粒子的生命期越长，全部被删
	if( /*pParticle->m_vPos.y <0 ||*/ m_fTime - pParticle->m_fTime0 > m_fParticleLife )// m_fRadius)
	{
		//删除这个粒子,把它加入到消亡链表，m_pParticles一直指向链表的首节点
		*ppParticle = pParticle->m_pNext;		
		pParticle->m_pNext = m_pParticlesFree;
		m_pParticlesFree = pParticle;

		m_dwParticles--;//活动粒子减1

		if (m_once && m_lastParticle==pParticle)
		{
			m_lastParticle=NULL;
			visible=false;
			m_dwParticlesTol=0;
		}
	}
	else
	{  //移动到下一个结点
		ppParticle = &pParticle->m_pNext;
	}
	}

	//不再增加新粒子
	if(m_once && m_dwParticlesTol==m_dwParticlesLim)
		return S_OK;

	//发射新粒子,每次至少发射一个粒子
	//DWORD dwParticlesEmit = m_dwParticles+
	//	DWORD(m_EmitRate>=1?m_EmitRate:	//发射率算出来的数量大于1
	//fmodf(m_fTime,1/m_EmitRate)<fSecsPerFrame?1:0);			//波形分析,t2=t%T2<T1时,应该发射一个粒（根据发射周期）

	DWORD dwParticlesEmit;
	switch (m_dwType)
	{
	case EMITTERTYPE_POINT:
		dwParticlesEmit=m_dwParticles+m_EmitRate;
		break;
	case EMITTERTYPE_PLANAR_ROUND:
		dwParticlesEmit=m_dwParticles+m_EmitRate;
		break;
	case EMITTERTYPE_LINE_ELLIPSE:
		dwParticlesEmit=m_dwParticles+m_EmitRate;
		break;
	}


	//达到最大粒子数时，没有消亡的粒子，则会产生中间断开的效果(粒子少，生命长)
	//达到最大粒子之前时，有消亡的粒子，则可以产生连续不断的效果(粒子多，生命短)
	while(visible && m_dwParticles < m_dwParticlesLim && m_dwParticles < dwParticlesEmit )
	{
		if( m_pParticlesFree )	//如果消亡粒子链表里有,就从消亡链表里取出一个节点
		{
			pParticle = m_pParticlesFree;//m_pParticlesFree一直指向链表的首节点
			m_pParticlesFree = pParticle->m_pNext;
		}
		else					//如果没有,就再创建
		{
			if( NULL == ( pParticle = new PARTICLE ) )
				return E_OUTOFMEMORY;
		}

		pParticle->m_pNext = m_pParticles;	//加入到活动链表,m_pParticles一直指向链表的首节点
		m_pParticles = pParticle;
		m_dwParticles++;

		//累计增加的粒子数
		if (m_once && ++m_dwParticlesTol>=m_dwParticlesLim)
		{
			m_lastParticle=m_pParticles;
			m_dwParticlesTol=m_dwParticlesLim;
		}
		//
		switch (m_dwType)
		{
		case EMITTERTYPE_POINT:
			{
				FLOAT fRand1 = ((FLOAT)rand()/(FLOAT)RAND_MAX) * GL_PI * 2.0f;
				FLOAT fRand2 = ((FLOAT)rand()/(FLOAT)RAND_MAX) * m_EmitAngle*0.5f;	//	m_EmitAngle锥形角度,所以是一半

				FLOAT Speed  = ((FLOAT)rand()/(FLOAT)RAND_MAX*0.2f+0.8f) * m_EmitVel; //初始速度在0.82*100~0.98*100之间
				FLOAT Accele = ((FLOAT)rand()/(FLOAT)RAND_MAX*0.2f+0.8f) * m_fAccele; //加速度范围

				vDirLocal.x=Speed *	cosf(fRand1) * sinf(fRand2); //fRand2相位
				vDirLocal.y=Speed *	sinf(fRand1) * sinf(fRand2);
				vDirLocal.z=Speed *	cosf(fRand2);

				vAccLocal.x=Accele* cosf(fRand1)*sinf(fRand2);//x方向加速度
				vAccLocal.y=Accele* sinf(fRand1)*sinf(fRand2);//y方向加速度
				vAccLocal.z=Accele* cosf(fRand2);			 //z方向加速度

				vDirLocal=Vec3TransformNormal(m_mDir,vDirLocal); //转换到本地坐标系,在世界坐标上的初始速度方向
				vAccLocal= Vec3TransformNormal(m_mDir,vAccLocal);

				vPosLocal.x=0; 
				vPosLocal.y=0;
				vPosLocal.z=0; 

				vColorLocal=m_clrEmit;
				//烟花
				/*vColorLocal=(m_clrEmit&0x00FFFFFF)*((FLOAT)rand()/(FLOAT)RAND_MAX);
				vColorLocal|=0xFF000000;*/
			}
			break;
		case EMITTERTYPE_PLANAR_ROUND:
			{
				FLOAT fRand1 = ((FLOAT)rand()/(FLOAT)RAND_MAX) * GL_PI * 2.0f;
				FLOAT fRand2 = ((FLOAT)rand()/(FLOAT)RAND_MAX) * m_EmitAngle*0.5f;	//	m_EmitAngle锥形角度,所以是一半

				FLOAT Speed  = ((FLOAT)rand()/(FLOAT)RAND_MAX*0.2f+0.8f) * m_EmitVel; //初始速度在0.82*100~0.98*100之间
				FLOAT Accele = ((FLOAT)rand()/(FLOAT)RAND_MAX*0.2f+0.8f) * m_fAccele; //加速度范围

				vDirLocal.x=Speed *	cosf(fRand1) * sinf(fRand2); //fRand2相位
				vDirLocal.y=Speed *	sinf(fRand1) * sinf(fRand2);
				vDirLocal.z=Speed *	cosf(fRand2);

				vAccLocal.x=Accele* cosf(fRand1)*sinf(fRand2);//x方向加速度
				vAccLocal.y=Accele* sinf(fRand1)*sinf(fRand2);//y方向加速度
				vAccLocal.z=Accele* cosf(fRand2);			 //z方向加速度

				vDirLocal= Vec3TransformNormal(m_mDir,vDirLocal); //转换到本地坐标系,在世界坐标上的初始速度方向
				vAccLocal= Vec3TransformNormal(m_mDir,vAccLocal);

				FLOAT fRandAngle=((FLOAT)rand()/(FLOAT)RAND_MAX) * GL_PI * 2.0f;
				FLOAT fRandRadius=((FLOAT)rand()/(FLOAT)RAND_MAX);

				vPosLocal.x=m_EmitWidth/2.0f*fRandRadius*sinf(fRandAngle);
				vPosLocal.y=0.0f;
				vPosLocal.z=m_EmitWidth/2.0f*fRandRadius*cosf(fRandAngle);

				vColorLocal=m_clrEmit;
			}
			break;
		case EMITTERTYPE_LINE_ELLIPSE:
			{
				FLOAT fRand0 = ((FLOAT)rand()/(FLOAT)RAND_MAX) * GL_PI * 2.0f;
				FLOAT fRand1 = ((FLOAT)rand()/(FLOAT)RAND_MAX) * GL_PI * 2.0f;
				FLOAT fRand2 = ((FLOAT)rand()/(FLOAT)RAND_MAX) * m_EmitAngle*0.5f;

				FLOAT Speed  = ((FLOAT)rand()/(FLOAT)RAND_MAX*0.2f+0.8f) * m_EmitVel; //初始速度在0.82*100~0.98*100之间
				FLOAT Accele = ((FLOAT)rand()/(FLOAT)RAND_MAX*0.2f+0.8f) * m_fAccele; //加速度范围

				vDirLocal.x=Speed * cosf(fRand1) * sinf(fRand2); //fRand2相位
				vDirLocal.y=Speed * sinf(fRand1) * sinf(fRand2);
				vDirLocal.z=Speed * cosf(fRand2);

				vAccLocal.x=Accele* cosf(fRand1)*sinf(fRand2);//x方向加速度
				vAccLocal.y=Accele* sinf(fRand1)*sinf(fRand2);//y方向加速度
				vAccLocal.z=Accele* cosf(fRand2);			 //z方向加速度

				Matrix3D mat,rotMat;
				rotMat=MatrixRotationY(fRand0);
				mat=m_mDir * rotMat;
				//D3DXMatrixMultiply(&mat,&m_mDir,&rotMat);

				vDirLocal= Vec3TransformNormal(mat,vDirLocal);
				vAccLocal= Vec3TransformNormal(mat,vAccLocal);

				vPosLocal.x=m_EmitWidth/2.0f*sinf(fRand0);
				vPosLocal.y=0.0f;
				vPosLocal.z=m_EmitHeight/2.0f*cosf(fRand0);

				vColorLocal=m_clrEmit;
			}
			break;
		}
		//// Emit new particle
		//FLOAT fRand1 = ((FLOAT)rand()/(FLOAT)RAND_MAX) * D3DX_PI * 2.0f;
		//FLOAT fRand2 = ((FLOAT)rand()/(FLOAT)RAND_MAX) * m_EmitAngle*0.5f;	//	m_EmitAngle锥形角度,所以是一半
		//FLOAT Speed  = ((FLOAT)rand()/(FLOAT)RAND_MAX*0.2f+0.8f) * m_EmitVel; //初始速度在0.82*100~0.98*100之间
		//FLOAT Accele = ((FLOAT)rand()/(FLOAT)RAND_MAX*0.2f+0.8f) * m_fAccele; //加速度范围
		////初始化新加入的粒子
		////计算运动方向和步长,以Z轴向里作为锥形的中心轴
		//vDirLocal.x=Speed*	cosf(fRand1) * sinf(fRand2); //fRand2相位
		//vDirLocal.y=Speed*	sinf(fRand1) * sinf(fRand2);
		//vDirLocal.z=Speed*	cosf(fRand2);

		////计算三方向的加速度
		//vAccLocal.x=Accele* cosf(fRand1)*sinf(fRand2);//x方向加速度
		//vAccLocal.y=Accele* sinf(fRand1)*sinf(fRand2);//y方向加速度
		//vAccLocal.z=Accele* cosf(fRand2);			 //z方向加速度

		//D3DXVec3TransformCoord(&vDirLocal,&vDirLocal,&m_mDir); //转换到本地坐标系,在世界坐标上的初始速度方向
		//D3DXVec3TransformCoord(&vAccLocal,&vAccLocal,&m_mDir);

		//fRand1=((FLOAT)rand()/((FLOAT)RAND_MAX))-0.5f;//正负
		//fRand2=((FLOAT)rand()/((FLOAT)RAND_MAX))-0.5f;


		//float u,v,w;

		//switch(m_dwType) //粒子形态类型
		//{
		//case EMITTERTYPE_PLANAR_QUADRATE: //方形
		//	u=fRand1;
		//	w=fRand2;
		//	v=0;
		//	break;
		//case EMITTERTYPE_PLANAR_ROUND: //圆形
		//	u=fRand1*sinf(fRand2*D3DX_PI/2);
		//	w=fRand1*cosf(fRand2*D3DX_PI/2);
		//	v=0;
		//	break;
		//default:
		//	u=0;
		//	w=0;
		//	v=0;
		//	break;
		//}

		//发射器内的坐标分布
		/*vPosLocal.x=m_EmitWidth*u; 
		vPosLocal.y=m_EmitWidth*v;
		vPosLocal.z=m_EmitWidth*w; */

		pParticle->m_vVel0 = vDirLocal;  //初始速度
		if (parent != NULL)
		{ 
			pParticle->m_vPos0 = Vec3TransformCoord(parent->getWorldMatrix(), pos+vPosLocal);
			SetYawPitch(parent->getAngle().y+m_yaw, m_pitch);

		}
		else
			pParticle->m_vPos0 = pos + vPosLocal; //初始位置,将局部坐标转为世界坐标

		pParticle->m_vAccel0= vAccLocal; //运动加速度

		pParticle->m_vPos = pParticle->m_vPos0; //当前位置 = 初始位置
		pParticle->m_vVel = pParticle->m_vVel0; //当前速度 = 初始速度

		pParticle->m_clrEmit=vColorLocal; //初始颜色
		pParticle->m_clrFade=m_clrFade; //衰减颜色

		pParticle->m_fFade      = m_fParticleFade;  //粒子衰减系数
		pParticle->m_fTime0     = m_fTime; //创建时间
	}

	return S_OK;

}


//-----------------------------------------------------------------------------
// Name: Render()
// Desc: Renders the particle system using either pointsprites (if supported)
//       or using 4 vertices per particle
//-----------------------------------------------------------------------------

HRESULT CParticleSystem::Render(float fElapsedTime)
{
	if (!visible)
		return S_OK;

	Update(fElapsedTime); //更新动画桢

	//粒子的m_Pos已为世界坐标，不需经过世界坐标变换，此处代码无用
	glPushMatrix();
	//glTranslatef(m_vPosition.x,m_vPosition.y,m_vPosition.z);
	
	glDepthMask(GL_FALSE);//深度写入关闭
	glDisable(GL_LIGHTING);//灯光关闭
	glEnable(GL_TEXTURE_2D);//启用纹理

	glBindTexture(GL_TEXTURE_2D, m_pTexture->getTextureID());

	switch (m_blendType)
	{
	case SBT_OPAQUE:
		glDisable(GL_BLEND);
		break;
	case SBT_ADD_COLOR:
		glEnable(GL_BLEND);
		glBlendFunc(GL_ONE, GL_ONE);
		break;
	case SBT_ADD_ALPHA_TEX:
		glEnable(GL_BLEND);
		glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
		glTexEnvi(GL_TEXTURE_ENV, GL_TEXTURE_ENV_MODE, GL_COMBINE);

		glTexEnvi(GL_TEXTURE_ENV, GL_COMBINE_RGB, GL_MODULATE);
		glTexEnvi(GL_TEXTURE_ENV, GL_SOURCE0_RGB, GL_TEXTURE);
		glTexEnvi(GL_TEXTURE_ENV, GL_SOURCE1_RGB, GL_PRIMARY_COLOR);

		glTexEnvi(GL_TEXTURE_ENV, GL_COMBINE_ALPHA, GL_REPLACE);
		glTexEnvi(GL_TEXTURE_ENV, GL_SOURCE0_ALPHA, GL_TEXTURE);
		break;
	case SBT_ADD_ALPHA_DIFF:
		glEnable(GL_BLEND);
		glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
		break;
	}

	
	// Set the render states for using point sprites
	glEnable(GL_POINT_SPRITE);
	float quadratic[] = { 0.0f, 0.0f, 0.000002f };
	glPointParameterfv(GL_POINT_DISTANCE_ATTENUATION, quadratic);
	glPointParameterf(GL_POINT_SIZE_MIN, 0);
	//glPointParameterf( GL_POINT_SIZE_MAX, 100 );
	//glPointParameterf(GL_POINT_FADE_THRESHOLD_SIZE, 60.0f);
	glTexEnvf(GL_POINT_SPRITE, GL_COORD_REPLACE, GL_TRUE); //使用纹理
	glPointSize(m_fParticleSize);	//设置粒子大小


	// 使用顶点，片段颜色数组
	glEnableVertexAttribArray(POINTVERTEX::FVF::Position);
	glEnableVertexAttribArray(POINTVERTEX::FVF::Color);
	glBindBuffer(GL_ARRAY_BUFFER, m_pVB);

	glVertexAttribPointer(POINTVERTEX::FVF::Position, 3, GL_FLOAT, GL_FALSE, sizeof(POINTVERTEX), (void*)0);
	glVertexAttribPointer(POINTVERTEX::FVF::Color, 4, GL_FLOAT, GL_FALSE, sizeof(POINTVERTEX), (void*)12);

	PARTICLE*    pParticle = m_pParticles;//活动粒子的首地址
	POINTVERTEX* pVertices; //顶点指针
	DWORD        dwNumParticlesToRender = 0;//已经渲染的顶点个数

	// Lock the vertex buffer.  We fill the vertex buffer in small
	// chunks, using D3DLOCK_NOOVERWRITE.  When we are done filling
	// each chunk, we call DrawPrim, and lock the next chunk.  When
	// we run out of space in the vertex buffer, we start over at
	// the beginning, using D3DLOCK_DISCARD.

	//锁定顶点缓冲区,以小块填充,如果所有的小块都填充了,就绘制它们,然后再锁定下一个块,
	//如果空间用完了,就从头开始,使用DISCARD方式销毁（并返回一个新内存块）

	m_dwBase += m_dwFlush;

	if(m_dwBase >= m_dwDiscard)
		m_dwBase = 0;

	//dwBase开始是没有使用的缓冲区, 要使用m_dwFlush个顶点
	pVertices=(POINTVERTEX*)glMapBufferRange(GL_ARRAY_BUFFER,m_dwBase * sizeof(POINTVERTEX), m_dwFlush * sizeof(POINTVERTEX),
											m_dwBase ? GL_MAP_WRITE_BIT | GL_MAP_INVALIDATE_RANGE_BIT | GL_MAP_UNSYNCHRONIZED_BIT:
											GL_MAP_WRITE_BIT | GL_MAP_INVALIDATE_BUFFER_BIT | GL_MAP_UNSYNCHRONIZED_BIT);

	//	借助 D3DLOCK_NOOVERWRITE 对 VB 进行 Lock （锁定）。这告知 Direct3D 和驱动程序，
	//	您将要添加顶点，而并不修改您先前批处理过的顶点。 因此，如果当时正在进行一项 DMA 
	//	操作，则并不中断该操作.

	// Render each particle
	while( pParticle )
	{
		//m_pDevice->SetTexture(0,m_pTexture); 
		Vector3D vPos(pParticle->m_vPos); //得到当前位置
		Vector3D vVel(pParticle->m_vVel); //得到当前速度
		//FLOAT       fLengthSq = D3DXVec3LengthSq(&vVel);
		//UINT        dwSteps;

		//m_fFade表示相对于总时间的衰减时间(递加)，当m_fParticleFade总衰减时间<=生命周期时，衰减颜色才有效
		DWORD dwDiffuse=ColorLerp(pParticle->m_clrEmit, 
			pParticle->m_clrFade,
			1-pParticle->m_fFade/(m_fParticleFade)); //通过线性插值得到系数,计算各衰减度时的颜色值

		// Render each particle a bunch of times to get a blurring effect
		// 向顶点缓冲区中填充顶点数据
		pVertices->position     = vPos; //设置位置
		pVertices->color = dwDiffuse; //设置颜色
		pVertices++; //设置下一个

		if( ++dwNumParticlesToRender == m_dwFlush ) //已经设置到该位置
		{
			// Done filling this chunk of the vertex buffer.  Lets unlock and
			// draw this portion so we can begin filling the next chunk.

			glUnmapBuffer(GL_ARRAY_BUFFER); //解锁

			//绘制
			glDrawArrays(GL_POINTS, m_dwBase, dwNumParticlesToRender);

			// Lock the next chunk of the vertex buffer.  If we are at the 
			// end of the vertex buffer, DISCARD the vertex buffer and start
			// at the beginning.  Otherwise, specify NOOVERWRITE, so we can
			// continue filling the VB while the previous chunk is drawing.
			m_dwBase += m_dwFlush; //加上长度

			if(m_dwBase >= m_dwDiscard)
				m_dwBase = 0;

			//一部分粒子在渲染的同时，另一部分缓冲区在写入粒子的顶点数据，总的活动链表中粒子已经更新了属性
			pVertices=(POINTVERTEX*)glMapBufferRange(GL_ARRAY_BUFFER,m_dwBase * sizeof(POINTVERTEX), m_dwFlush * sizeof(POINTVERTEX),
													m_dwBase ? GL_MAP_WRITE_BIT | GL_MAP_INVALIDATE_RANGE_BIT | GL_MAP_UNSYNCHRONIZED_BIT:
													GL_MAP_WRITE_BIT | GL_MAP_INVALIDATE_BUFFER_BIT | GL_MAP_UNSYNCHRONIZED_BIT);

			dwNumParticlesToRender = 0;
		}

		pParticle = pParticle->m_pNext;
	}

	// Unlock the vertex buffer
	// 活动链表中没有粒子
	glUnmapBuffer(GL_ARRAY_BUFFER); //解锁

	// Render any remaining particles
	// 处理当粒子数不足m_dwFlush的情况，直接渲染
	if( dwNumParticlesToRender )
	{
		//绘制
		glDrawArrays(GL_POINTS, m_dwBase, dwNumParticlesToRender);
	}


	glDisableVertexAttribArray(POINTVERTEX::FVF::Position);
	glDisableVertexAttribArray(POINTVERTEX::FVF::Color);

	glPopMatrix();

	
	// Reset render states
	glTexEnvi(GL_TEXTURE_ENV, GL_TEXTURE_ENV_MODE, GL_MODULATE);//纹理颜色*漫反射颜色
	glDepthMask(GL_TRUE);
	glDisable(GL_POINT_SPRITE);
	glDisable(GL_TEXTURE_2D);
	glDisable(GL_BLEND);
	glDisable(GL_LIGHTING);

	return S_OK;

}


//从文件中读取配置
HRESULT CParticleSystem::LoadFromFile(char* strFile,char *strSection)
{
#define STRTEMP_SIZE 128

	char	strTemp[STRTEMP_SIZE];
	float	fTemp;
	DWORD	dwTemp;

	/*DWORD GetPrivateProfileString(
	LPCTSTR lpAppName, //会话段
	LPCTSTR lpKeyName, //关键字
	LPCTSTR lpDefault, //默认值
	LPTSTR lpReturnedString, //存放的位置
	DWORD nSize, // 长度
	LPCTSTR lpFileName //文件名
	);*/

	//只发射一次
	GetPrivateProfileStringA(strSection,"Once","0",strTemp,STRTEMP_SIZE,strFile);
	m_once=(bool)atoi(strTemp);

	//读取重力加速度
	GetPrivateProfileStringA(strSection,"GravityField","0",strTemp,STRTEMP_SIZE,strFile);
	fTemp=(float)atof(strTemp);  
	m_fGravity=fTemp;

	//读取运动加速度
	GetPrivateProfileStringA(strSection,"AcceleField","0",strTemp,STRTEMP_SIZE,strFile);
	fTemp=(float)atof(strTemp);  
	m_fAccele=fTemp;

	//发射的宽度
	GetPrivateProfileStringA(strSection,"EmitWidth","0",strTemp,STRTEMP_SIZE,strFile);
	fTemp=(float)atof(strTemp);  
	m_EmitWidth=fTemp;

	//发射的高度
	GetPrivateProfileStringA(strSection,"EmitHeight","0",strTemp,STRTEMP_SIZE,strFile);
	fTemp=(float)atof(strTemp);  
	m_EmitHeight=fTemp;

	//发射角度
	GetPrivateProfileStringA(strSection,"EmitAngle","0",strTemp,STRTEMP_SIZE,strFile);
	fTemp=(float)atof(strTemp);  
	m_EmitAngle=fTemp*GL_PI/180;

	//发射频率
	GetPrivateProfileStringA(strSection,"EmitRate","0",strTemp,STRTEMP_SIZE,strFile);
	fTemp=(float)atof(strTemp);  
	if(fTemp>0) m_EmitRate=fTemp;

	//发射速率
	GetPrivateProfileStringA(strSection,"EmitVel","0",strTemp,STRTEMP_SIZE,strFile);
	fTemp=(float)atof(strTemp);  
	if(fTemp>0) m_EmitVel=fTemp;

	//读取发射颜色
	GetPrivateProfileStringA(strSection,"EmitColor","0",strTemp,STRTEMP_SIZE,strFile);
	m_clrEmit=strtoul (strTemp,0,0);  

	//读取衰减色
	GetPrivateProfileStringA(strSection,"FadeColor","0",strTemp,STRTEMP_SIZE,strFile);
	m_clrFade=strtoul (strTemp,0,0);  

	//发射类型
	GetPrivateProfileStringA(strSection,"EmitType","0",strTemp,STRTEMP_SIZE,strFile);
	m_dwType=strtoul (strTemp,0,0);  

	//发射方向
	float yaw,pitch; //Y和X,yaw:左右　pitch:上下
	GetPrivateProfileStringA(strSection,"EmitYaw","0",strTemp,STRTEMP_SIZE,strFile);
	yaw=atof(strTemp);
	GetPrivateProfileStringA(strSection,"EmitPitch","0",strTemp,STRTEMP_SIZE,strFile);
	pitch=atof(strTemp);
	SetYawPitch(yaw,pitch);
	m_yaw = yaw;
	m_pitch = pitch;

	//粒子大小
	GetPrivateProfileStringA(strSection,"ParticleSize","0",strTemp,STRTEMP_SIZE,strFile);
	fTemp=(float)atof(strTemp);  
	if(fTemp>0) m_fParticleSize=fTemp;

	//粒子生命周期
	GetPrivateProfileStringA(strSection,"ParticleLife","0",strTemp,STRTEMP_SIZE,strFile);
	fTemp=(float)atof(strTemp);  
	if(fTemp>0) m_fParticleLife=fTemp;

	//粒子衰减度
	GetPrivateProfileStringA(strSection,"ParticleFade","0",strTemp,STRTEMP_SIZE,strFile);
	fTemp=(float)atof(strTemp);  
	if(fTemp>0) m_fParticleFade=fTemp;


	//粒子数量上限
	GetPrivateProfileStringA(strSection,"ParticlesLimit","0",strTemp,STRTEMP_SIZE,strFile);
	dwTemp=atol(strTemp);  
	/*if(dwTemp>0) */m_dwParticlesLim=dwTemp;


	//读取混合模式
	GetPrivateProfileStringA(strSection,"BlendType","0",strTemp,STRTEMP_SIZE,strFile);
	m_blendType=strtoul (strTemp,0,0); 

	//读取纹理
	GetPrivateProfileStringA(strSection,"ParticleTexture","\0",strTemp,STRTEMP_SIZE,strFile);

	if(strTemp[0]!=0)
	{
		//		SAFE_RELEASE(m_pTexture);
		m_pTexture = CTextureManager::getInstance()->addTexture(strTemp);
	}

	return S_OK;
}

//-----------------------------------------------------------------------------
// Name:
// Desc:
//-----------------------------------------------------------------------------
HRESULT CParticleSystem::RestoreDeviceObjects()
{

	// Create a vertex buffer for the particle system.  The size of this buffer
	// does not relate to the number of particles that exist.  Rather, the
	// buffer is used as a communication channel with the device.. we fill in 
	// a bit, and tell the device to draw.  While the device is drawing, we
	// fill in the next bit using NOOVERWRITE.  We continue doing this until 
	// we run out of vertex buffer space, and are forced to DISCARD the buffer
	// and start over at the beginning.

	// 创建一个顶点缓存，并把顶点数据绑定到缓存
	glGenBuffers(1, &m_pVB);
	glBindBuffer(GL_ARRAY_BUFFER, m_pVB);
	glBufferData(GL_ARRAY_BUFFER, m_dwDiscard * sizeof(POINTVERTEX), 0, GL_DYNAMIC_DRAW);

	return S_OK;
}

//-----------------------------------------------------------------------------
// Name:
// Desc:
//-----------------------------------------------------------------------------
HRESULT CParticleSystem::InvalidateDeviceObjects()
{
	PARTICLE *temp=m_pParticles;
	while (temp!=NULL)
	{
		PARTICLE *next=temp->m_pNext;
		delete temp;
		temp=next;
	}
	temp=m_pParticlesFree;
	while(temp!=NULL)
	{
		PARTICLE* next=temp->m_pNext;
		delete temp;
		temp=next;
	}
	glDeleteBuffers(1, &m_pVB);
	return S_OK;
}


//设置XY轴旋转,yaw:左右　pitch:上下
void CParticleSystem::SetYawPitch(float yaw, float pitch)
{
	m_mDir=MatrixRotationYawPitchRoll(yaw*GL_PI/180, pitch*GL_PI/180, 0);//y,x,z

	m_vDirection= Vec3TransformNormal(m_mDir,Vector3D(0,0,1));

	//m_vDirection= 
	//	D3DXVECTOR3(cosf(pitch)*sinf(yaw),
	//				sinf(pitch),
	//				cosf(pitch)*cosf(yaw)); //得到向量,求出以欧拉角为向量的坐标


	//D3DXVECTOR3	vNormal=D3DXVECTOR3(1,0,0);  //法向量
	//if(abs(D3DXVec3Dot(&vNormal,&m_vDirection))<1.0e-6) //如果夹角小于一定程度（1 * 10^-6）,表示为钝角
	//{
	//	vNormal=D3DXVECTOR3(0,0,1); //直接往Z向发射
	//}
	//
	//memset(m_mDir,0,sizeof(m_mDir)); //初始化粒子系统坐标系转换矩阵

	//
	//m_mDir._44=1.0f;
	//memcpy(&m_mDir._21,m_vDirection,sizeof(m_vDirection));
	//D3DXVec3Cross((D3DXVECTOR3*)&m_mDir._31,&vNormal,&m_vDirection);  
	//D3DXVec3Cross((D3DXVECTOR3*)&m_mDir._11,
	//	(D3DXVECTOR3*)&m_mDir._21,
	//	(D3DXVECTOR3*)&m_mDir._31);
	//
	////M1_1、左向量　M2_1、方向向量　M3_1、上向量
}

//color1:基色 color2:衰减色
DWORD	CParticleSystem::ColorLerp(DWORD color1, DWORD color2, float fWeight) //颜色的线性插值
{
	DWORD Weight=(BYTE)(fWeight*0x100);
	if(fWeight<=0.0f) return color1;
	else if(fWeight>=1) return color2; 
	else
	{	
		DWORD IWeight=Weight^0xFF; //必须为^255,结果为255－Weight
		DWORD dwTemp=0;
		dwTemp =(((0xFF00FF00&color1)>>8)*IWeight+ 
			((0xFF00FF00&color2)>>8)*Weight
			)&0xFF00FF00;

		dwTemp|=(((0x00FF00FF&color1)*IWeight+
			(0x00FF00FF&color2)*Weight
			)&0xFF00FF00)>>8; 
		return dwTemp;
	}
	return 0;
}


void CParticleSystem::SetHollowEllipsoid()
{
	float dtheta0 = m_EmitRate/360.0 * GL_PI*2.0f;  
	float theta = 0.0;

	float a=m_EmitWidth/2.0f;
	float b=m_EmitHeight/2.0f;

	for(;;)  
	{   
		float dtheta = b * dtheta0 / sqrt( a *a * sin(theta) * sin(theta) + b * b * cos(theta) * cos(theta) );   
		float fx = a * cos(theta);   
		float fy = b * sin(theta);

		if(theta >= GL_PI*2.0f ) break;

		m_pHollowEllipsoid[m_HollowEllipsoidNum]=Vector3D(fx,0.0f,fy);

		m_HollowEllipsoidNum++;

		theta += dtheta;   
		if(theta > GL_PI*2.0f ) theta = GL_PI*2.0f;
	}
	if (m_dwParticlesLim==0)
		m_dwParticlesLim=m_HollowEllipsoidNum;
}

void CParticleSystem::draw(float deltaTime)
{
	Render(0.02f);
}

CParticleSystem::~CParticleSystem()
{
	InvalidateDeviceObjects();	
}

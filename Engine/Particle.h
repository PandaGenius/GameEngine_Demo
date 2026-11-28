#pragma once


#define EMITTERTYPE_POINT				0x0001
#define EMITTERTYPE_LINE				0x0002
#define EMITTERTYPE_LINE_ELLIPSE		0x0011
#define	EMITTERTYPE_PLANAR_QUADRATE		0x0021
#define	EMITTERTYPE_PLANAR_ROUND		0x0022
#define	EMITTERTYPE_CUBE				0x0031
#define	EMITTERTYPE_BALL				0x0032
#define EMITTERTYPE_POINTLIST			0x0041
#define	EMITTERTYPE_TRIANGLELIST		0x0042
#define EMITTERTYPE_CUSTOM				0xF001

#define PARTICLETYPE_SINGLE				0x0001
#define PARTICLETYPE_STRIP				0x0002


#define SBT_OPAQUE						0x001 //不透明
#define SBT_ADD_COLOR					0x002 //与场景颜色相加
#define SBT_ADD_ALPHA_TEX				0x003 //与场景ALAPH相加,纹理自身
#define SBT_ADD_ALPHA_DIFF				0x004 //包含漫反射

//-----------------------------------------------------------------------------
// Name:
// Desc:
//-----------------------------------------------------------------------------
class CParticleSystem:public U3D::CElement 
{
protected:

	struct POINTVERTEX
	{
		Vector3D	position;	//坐标
		sColor		color;		//颜色
		enum FVF
		{
			Position,
			Color=3,
		};
		
	};

	struct PARTICLE
	{
		Vector3D	m_vPos;       // 当前位置
		Vector3D	m_vVel;       // 当前速度

		Vector3D	m_vPos0;      // 初始位置
		Vector3D	m_vVel0;      // 初始速度

		Vector3D	m_vAccel0;	  //运动加速度

		FLOAT       m_fTime0;     // 创建时间
		FLOAT       m_fFade;      // 衰减
		DWORD		m_clrEmit;	  // 发射颜色
		DWORD		m_clrFade;	  // 衰减颜色
		PARTICLE*   m_pNext;      // 下一个粒子

	};

protected:
	float	  m_fGravity;	//重力加速度
	float	  m_fAccele;     //运动加速度
	float	  m_fParticleLife;//生命周期
	float	  m_fParticleFade;//衰减度
	float	  m_EmitRate;	//发射频率
	float	  m_EmitVel;	//初始速度
	float	  m_EmitAngle;	//发射的角度
	float	  m_EmitWidth; //发射的宽度,圆型即为半径
	float     m_EmitHeight; //发射高度

	float	  m_fParticleSize; //粒子大小
	float	  m_fTime; //运行时间

	DWORD	  m_dwType;		//发射器类型

	DWORD     m_dwBase;		//当前使用的是缓冲区中的第几个顶点
	DWORD     m_dwFlush;	//顶点小块的大小,每次渲染这一小块
	DWORD     m_dwDiscard;	//顶点数量

	DWORD     m_dwParticles;	//活动粒子数量
	DWORD     m_dwParticlesLim;	//粒子数量限制

	DWORD		m_clrEmit;
	DWORD		m_clrFade;

	Vector3D	 m_vDirection;	//方向
	Matrix3D	 m_mDir;			//引导方向,M1_1、左向量　M2_1、方向向量　M3_1、上向量

	PARTICLE* m_pParticles;		//活动粒子链表
	PARTICLE* m_pParticlesFree;	//消亡粒子链表  //注，都为链表的首个节点的地址

	DWORD m_dwParticlesTol;
	PARTICLE* m_lastParticle;

	Vector3D	 m_pHollowEllipsoid[4096];//所有的椭圆点
	int m_HollowEllipsoidNum;
	// Geometry
	unsigned int	 m_pVB;	//顶点缓冲区指针
	CCTexture	*m_pTexture;	//纹理
	
	DWORD m_blendType; //粒子渲染模式

	BOOL m_shootState; //发射状态

	BOOL m_once;	//只发射一次

	float m_yaw, m_pitch;
public:
	CParticleSystem();

	~CParticleSystem();

	HRESULT RestoreDeviceObjects();
	HRESULT InvalidateDeviceObjects();
	HRESULT Update(float fElapsedTime);
	HRESULT Render(float fElapsedTime);
	void SetYawPitch(float yaw, float pitch);//yaw:左右　pitch:上下[角度]

	void SetHollowEllipsoid();
	HRESULT LoadFromFile(char* strFile, char *strSection);

	DWORD	ColorLerp(DWORD color1, DWORD color2, float fWeight);

	inline void shootState(bool shoot)
	{
		m_shootState = shoot;
	}
	virtual void draw(float deltaTime);
	virtual GLAABB3D getBoundBox() {
		return GLAABB3D(Vector3D(-999, -999, -999), Vector3D(999, 999, 999));
	}	
};


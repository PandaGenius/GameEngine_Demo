#pragma once


namespace U3D
{
	struct Vertex
	{
		Vector3D pos;     //顶点坐标
						  //Vector3 normal; //法线向量
		Vector2 uv1;	  //纹理坐标
		Vector2 uv2;
		float cnt;

	};

	class CWater :public Cobject
	{
		CCTexture *water;
		CCTexture *sky;
		CCTexture *waterNight;
		CCTexture *skyNight;

		GLuint pixel_width;	 //水面像素宽
		GLuint pixel_length; //水面像素长

		GLuint vertx_nums;	//水面的水平顶点数
		GLuint verty_nums;	//水面的垂直顶点数

		Vertex **waterVertex;
		float waveSpeed;		 //波速
		float waveAmplitude;     //振幅

		GLuint  waterTexture;			//水纹理
		GLuint  envTexture;				//环境纹理

	public:
		void update();
		void draw(float deltaTime);
		void create(GLuint wid, GLuint len, GLuint xnum, GLuint ynum, float waveSpeed, float waveAmplitude);

		CWater();
		~CWater();
	};

}
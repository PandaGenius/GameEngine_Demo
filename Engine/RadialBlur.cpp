#include <Windows.h>
#include <glew.h>
#include <glut.h>
#include <glaux.h>
#include <math.h>

namespace RadialBlur
{
	GLuint fboId=0;
	GLuint rboDepthId;
	GLuint srcTexture;
	GLuint viewWidth;
	GLuint viewHeight;

	GLint blurRadius=15;					// 径向范围
	GLfloat blurPower=20;					// 径向强度
	GLfloat centerPosX=0.5f;				// 径向中心X
	GLfloat centerPosY=0.5f;				// 径向中心Y

	GLuint fragmentShader;
	GLuint program;

	void createTexture(int width,int height,GLuint *texId)
	{
		glGenTextures(1, texId);
		glBindTexture(GL_TEXTURE_2D, *texId);

		glTexParameteri(GL_TEXTURE_2D,GL_TEXTURE_MIN_FILTER,GL_LINEAR);	// 线形滤波
		glTexParameteri(GL_TEXTURE_2D,GL_TEXTURE_MAG_FILTER,GL_LINEAR);	// 线形滤波
		glTexParameterf(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
		glTexParameterf(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);

		glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB8, width, height, //生成纹理
								0, GL_RGB, GL_UNSIGNED_BYTE, 0);
		
	}


	void showPassTexture()
	{
		glMatrixMode(GL_PROJECTION);
		glPushMatrix();
		glLoadIdentity();
		glOrtho(0.0f, viewWidth, viewHeight, 0.0f, -1.0f, 1.0f);
		glMatrixMode(GL_MODELVIEW);
		glPushMatrix();
		glLoadIdentity();

		glDisable(GL_LIGHTING);
		glEnable(GL_TEXTURE_2D);
		glColor3f(1,1,1);
		glBindTexture(GL_TEXTURE_2D, srcTexture);

		glBegin(GL_QUADS);
		glTexCoord2f(0.0f, 1.0f); glVertex2f(viewWidth-256, viewHeight-256);
		glTexCoord2f(0.0f, 0.0f); glVertex2f(viewWidth-256, viewHeight);
		glTexCoord2f(1.0f, 0.0f); glVertex2f(viewWidth, viewHeight);
		glTexCoord2f(1.0f, 1.0f); glVertex2f(viewWidth, viewHeight-256);
		glEnd();

		glMatrixMode(GL_PROJECTION);
		glPopMatrix();
		glMatrixMode(GL_MODELVIEW);
		glPopMatrix();
	}

	void createProgram()
	{
		const char *fragmentShaderString =
		{
			"uniform vec2 centerPos;"
			"uniform int blurRadius;"
			"uniform float blurPower;"
			"uniform sampler2D srcTexture;"

			"void main()"
			"{"
			"	  vec4 sum = vec4(0);"
			"	  int count = 0;"
			"	  float x1,y1;"
			"	  vec2 texCoord = gl_TexCoord[0].st;"
			"	  for(int j=1;j<=blurRadius;j++)"
			"     {"
			"			if(centerPos.x-texCoord.x==0)"
			"			{"
			"				x1 = texCoord.x;"
			"				y1 = texCoord.y + (centerPos.y - texCoord.y) * j / (blurPower * blurRadius);"
			"			}"
			"			else"
			"			{"
			"				float k = (centerPos.y - texCoord.y) / (centerPos.x - texCoord.x);"
			"				x1 = texCoord.x + (centerPos.x - texCoord.x) * j / (blurPower * blurRadius);"
			"				y1 = centerPos.y - (centerPos.x - x1) * k;"
			"				if (x1 < 0 || y1 < 0 || x1 > 1 || y1 > 1)"
			"					continue;"
			"			}"
			"			sum += texture2D(srcTexture, vec2(x1, y1));"
			"			count += 1;"
			"	   }"
			"	   sum /= count;"
			"      gl_FragColor=vec4(sum.xyz,1);"
			"}"
		};

		fragmentShader = glCreateShader(GL_FRAGMENT_SHADER);
		glShaderSource(fragmentShader, 1, &fragmentShaderString, NULL);
		glCompileShader(fragmentShader);
		program = glCreateProgram();
		glAttachShader(program, fragmentShader);
		glLinkProgram(program);
	}

	void beginPass()
	{
		if (fboId==0)
		{
			glewInit();
			createTexture(512,512,&srcTexture);

			glGenFramebuffers(1, &fboId);
			glBindFramebuffer(GL_FRAMEBUFFER, fboId);

			glGenRenderbuffers(1, &rboDepthId); 
			glBindRenderbuffer(GL_RENDERBUFFER, rboDepthId);
			glRenderbufferStorage(GL_RENDERBUFFER, GL_DEPTH_COMPONENT, 512, 512);

			//附着纹理
			glFramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_TEXTURE_2D, srcTexture, 0);
			//附着渲染缓冲对象(深度)
			glFramebufferRenderbuffer(GL_FRAMEBUFFER,GL_DEPTH_ATTACHMENT,GL_RENDERBUFFER,rboDepthId);

			glBindRenderbuffer(GL_RENDERBUFFER, 0);
			glBindFramebuffer(GL_FRAMEBUFFER, 0);

			GLint viewport[4]; 
			glGetIntegerv(GL_VIEWPORT, viewport);
			viewWidth=viewport[2];
			viewHeight=viewport[3];
			createProgram();
		}

		
		glBindFramebuffer(GL_FRAMEBUFFER, fboId);
		glFramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_TEXTURE_2D, srcTexture, 0);
		glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
		glViewport(0,0,512,512);
	}

	void endPass()
	{
		glBindFramebuffer(GL_FRAMEBUFFER, 0);
		glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
		glViewport(0,0,viewWidth,viewHeight);
		glMatrixMode(GL_PROJECTION);
		glPushMatrix();
		glLoadIdentity();
		glOrtho(0.0f, viewWidth, viewHeight, 0.0f, -1.0f, 1.0f);
		glMatrixMode(GL_MODELVIEW);
		glPushMatrix();
		glLoadIdentity();

		glUseProgram(program);
		glBindTexture(GL_TEXTURE_2D, srcTexture);
		glUniform1i(glGetUniformLocation(program, "srcTexture"), 0);
		glUniform2f(glGetUniformLocation(program,"centerPos"),centerPosX,centerPosY);
		glUniform1i(glGetUniformLocation(program,"blurRadius"),blurRadius);
		glUniform1f(glGetUniformLocation(program,"blurPower"),blurPower);

		glBegin(GL_QUADS);
		glTexCoord2f(0.0f, 1.0f); glVertex2f(0, 0);
		glTexCoord2f(0.0f, 0.0f); glVertex2f(0, viewHeight);
		glTexCoord2f(1.0f, 0.0f); glVertex2f(viewWidth, viewHeight);
		glTexCoord2f(1.0f, 1.0f); glVertex2f(viewWidth, 0);
		glEnd();
		glUseProgram(NULL);


		glMatrixMode(GL_PROJECTION);
		glPopMatrix();
		glMatrixMode(GL_MODELVIEW);
		glPopMatrix();
	}
}
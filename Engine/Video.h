#pragma once

#define  VIDEO_WID 512		//这里的定义必须是2~n次方
#define  VIDEO_HEI 512		

class CVideo
{
	int			next;												// Used For Animation
	int			frame = 0;											// Frame Counter
	long				lastframe;									// Last Frame Of The Stream
	int					width;										// Video Width
	int					height;										// Video Height
	char				*pdata;										// Pointer To Texture Data
	int					mpf;										// Will Hold Rough Milliseconds Per Frame
	unsigned char* data = NULL;										// Pointer To Our Resized Image
	AVISTREAMINFO		psi;										// Pointer To A Structure Containing Stream Info
	PAVISTREAM			pavi;										// Handle To An Open Stream
	PGETFRAME			pgf;										// Pointer To A GetFrame Object
	BITMAPINFOHEADER	bmih;										// Header Information For DrawDibDraw Decoding
	HDRAWDIB hdd;													// Handle For Our Dib
	HBITMAP hBitmap;												// Handle To A Device Dependant Bitmap
	HDC hdc ;								// Creates A Compatible Device Context
	GLuint texID;
	bool isRepeat = true;												//是否循环播放		
	void OpenAVI(char *szFile);

public:
	void flipIt(void* buffer);										// Flips The Red And Blue Bytes (256x256)
	void GrabAVIFrame(int frame);									// Grabs A Frame From The Stream
	void CloseAVI();												// Properly Closes The Avi File
	void update();
	void _draw2D(float x=640,float y=480,float wid=1280,float hei=960);
	void _draw3D(float x =0, float y =0,float z=0,float wid =2, float hei=2);
	BOOL openAvi(char *path);


	void setRepeat(bool R) { this->isRepeat = R;}
	bool getRepeat() { return isRepeat;}
	CVideo();
	~CVideo();
};


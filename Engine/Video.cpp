#include "Engine.h"


CVideo::CVideo()
{
	hdc = CreateCompatibleDC(0);
	//hdc = auxGetHDC();
}


void CVideo::flipIt(void* buffer)										// Flips The Red And Blue Bytes (256x256)
{
	void* b = buffer;											// Pointer To The Buffer
	__asm														// Assembler Code To Follow
	{
		mov ecx, 256 * 256										// Counter Set To Dimensions Of Our Memory Block
		mov ebx, b												// Points ebx To Our Data (b)
		label :													// Label Used For Looping
		mov al, [ebx + 0]										// Loads Value At ebx Into al
			mov ah, [ebx + 2]										// Loads Value At ebx+2 Into ah
			mov[ebx + 2], al										// Stores Value In al At ebx+2
			mov[ebx + 0], ah										// Stores Value In ah At ebx

			add ebx, 3											// Moves Through The Data By 3 Bytes
			dec ecx												// Decreases Our Loop Counter
			jnz label											// If Not Zero Jump Back To Label
	}
}

void CVideo::OpenAVI(char *szFile)										// Opens An AVI File (szFile)
{
	TCHAR	title[100];											// Will Hold The Modified Window Title
	AVIFileInit();												// Opens The AVIFile Library
	if (AVIStreamOpenFromFileA(&pavi, szFile, streamtypeVIDEO, 0, OF_READ, NULL) != 0)
	{
		char temp[256];
		sprintf(temp, "AVI文件:%s打开失败", szFile);
		MessageBoxA(HWND_DESKTOP, temp, "错误", MB_OK | MB_ICONEXCLAMATION);
		return;
	}
	AVIStreamInfo(pavi, &psi, sizeof(psi));						// Reads Information About The Stream Into psi
	width = psi.rcFrame.right - psi.rcFrame.left;					// Width Is Right Side Of Frame Minus Left
	height = psi.rcFrame.bottom - psi.rcFrame.top;					// Height Is Bottom Of Frame Minus Top
	lastframe = AVIStreamLength(pavi);							// The Last Frame Of The Stream
	mpf = AVIStreamSampleToTime(pavi, lastframe) / lastframe;		// Calculate Rough Milliseconds Per Frame
	bmih.biSize = sizeof(BITMAPINFOHEADER);					// Size Of The BitmapInfoHeader
	bmih.biPlanes = 1;											// Bitplanes	
	bmih.biBitCount = 24;										// Bits Format We Want (24 Bit, 3 Bytes)
	bmih.biWidth = 256;											// Width We Want (256 Pixels)
	bmih.biHeight = 256;										// Height We Want (256 Pixels)
	bmih.biCompression = BI_RGB;								// Requested Mode = RGB
	hBitmap = CreateDIBSection(hdc, (BITMAPINFO*)(&bmih), DIB_RGB_COLORS,(void**)(&data),NULL, NULL);
	SelectObject(hdc, hBitmap);								// Select hBitmap Into Our Device Context (hdc)

	pgf = AVIStreamGetFrameOpen(pavi, NULL);						// Create The PGETFRAME	Using Our Request Mode
	if (pgf == NULL)
	{
		// An Error Occurred Opening The Frame
		MessageBoxA(HWND_DESKTOP, "不能打开AVI帧", "错误", MB_OK | MB_ICONEXCLAMATION);
	}
}

void CVideo::GrabAVIFrame(int frame)									// Grabs A Frame From The Stream
{
	LPBITMAPINFOHEADER lpbi;									// Holds The Bitmap Header Information
	lpbi = (LPBITMAPINFOHEADER)AVIStreamGetFrame(pgf, frame);	// Grab Data From The AVI Stream
	pdata = (char *)lpbi + lpbi->biSize + lpbi->biClrUsed * sizeof(RGBQUAD);	// Pointer To Data Returned By AVIStreamGetFrame

	DrawDibDraw(hdd, hdc, 0,0,256,256, lpbi, pdata, 0, 0, width, height, 0);		//用微软的函数在画

	flipIt(data);												// Swap The Red And Blue Bytes (GL Compatability)
																// Update The Texture
	glTexSubImage2D(GL_TEXTURE_2D, 0, 0, 0, 256, 256, GL_RGB, GL_UNSIGNED_BYTE, data);
}


void CVideo::CloseAVI()												// Properly Closes The Avi File
{
	DeleteObject(hBitmap);										// Delete The Device Dependant Bitmap Object
	DrawDibClose(hdd);											// Closes The DrawDib Device Context
	AVIStreamGetFrameClose(pgf);								// Deallocates The GetFrame Resources
	AVIStreamRelease(pavi);										// Release The Stream
	AVIFileExit();												// Release The File
}


void CVideo::update()								// Perform Motion Updates Here
{
	next +=20;											// Increase next Based On The Timer
	frame = next / mpf;												// Calculate The Current Frame

	if (frame >= lastframe)										// Are We At Or Past The Last Frame?
	{
		if (isRepeat)
		{
			frame = 0;												// Reset The Frame Back To Zero (Start Of Video)
			next = 0;													// Reset The Animation Timer (next)
		}
		else if (!isRepeat)
		{
			frame = lastframe;
		}
	}
}

void CVideo::_draw2D(float x, float y , float wid , float hei)												// Draw Our Scene
{
	GrabAVIFrame(frame);										// Grab A Frame From The AVI

	glPushMatrix();
	glLoadIdentity();
	glEnable(GL_TEXTURE_2D);
	glBindTexture(GL_TEXTURE_2D, texID);
	glBegin(GL_QUADS);										// Begin Drawing The Background (One Quad)
	glTexCoord2f(1.0f, 1.0f); glVertex2f(x+wid*0.5f,y-hei*0.5f);
	glTexCoord2f(0.0f, 1.0f); glVertex2f(x-wid*0.5f, y - hei*0.5f);
	glTexCoord2f(0.0f, 0.0f); glVertex2f(x-wid*0.5f,y+hei*0.5f);
	glTexCoord2f(1.0f, 0.0f); glVertex2f(x+wid*0.5f, y + hei*0.5f);
	glEnd();												
	glDisable(GL_TEXTURE_2D);
	glPopMatrix();
}

void CVideo::_draw3D(float x, float y,float z,float wid , float hei)
{
	GrabAVIFrame(frame);										// Grab A Frame From The AVI

	glPushMatrix();
	glLoadIdentity();
	glEnable(GL_TEXTURE_2D);
	glBindTexture(GL_TEXTURE_2D, texID);
	glBegin(GL_QUADS);										// Begin Drawing The Background (One Quad)
	glTexCoord2f(1.0f, 1.0f); glVertex3f(x + wid*0.5f, y - hei*0.5f,z);
	glTexCoord2f(0.0f, 1.0f); glVertex3f(x - wid*0.5f, y - hei*0.5f,z);
	glTexCoord2f(0.0f, 0.0f); glVertex3f(x - wid*0.5f, y + hei*0.5f,z);
	glTexCoord2f(1.0f, 0.0f); glVertex3f(x + wid*0.5f, y + hei*0.5f,z);
	glEnd();
	glDisable(GL_TEXTURE_2D);
	glPopMatrix();

}


BOOL CVideo::openAvi(char *path)					// Any GL Init Code & User Initialiazation Goes Here
{
	hdd = DrawDibOpen();										// Grab A Device Context For Our Dib
	OpenAVI(path);									// Open The AVI File

	glEnable(GL_TEXTURE_2D);									// Enable Texture Mapping
	glGenTextures(1,(GLuint*)&texID);
	glBindTexture(GL_TEXTURE_2D, texID);
	glTexParameterf(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);	// Set Texture Max Filter
	glTexParameterf(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);	// Set Texture Min Filter
	glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB, 256,256, 0, GL_RGB, GL_UNSIGNED_BYTE, data);// Create The Texture
	return TRUE;		
}


CVideo::~CVideo()
{
}

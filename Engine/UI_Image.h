#pragma once


namespace U2D {
	class CUI_Image :public CUI
	{
	protected:
		CCTexture *texture;
	public:

		CUI_Image(char *imageName);
		void draw();
		void drawDebug() {};
		CUI_Image();
		~CUI_Image();
	};
}
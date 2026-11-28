#pragma once

namespace U3D
{
	class CPlant :public Cobject
	{
	private:
		U3D::CBoard *board;

	public:
		CPlant(char*flieName, float wid, float hei, float s);
		CPlant();
		void update();
		~CPlant();
	};
}

#pragma once

namespace U3D
{
	class CModelTree:public Cobject
	{
	private:
		CModel *tree;
		int timer=0;		//大树倒下的时间
		bool isDelete = false;//要删除吗
		int fallenAngle = 0;//坠落角度
		Vector3D firstRight;//记录树被砍倒时的右向量
		bool isSaveRight = false;//树被砍倒时的右向量有没有保存
		Vector3D minPoint;
		Vector3D maxPoint;

	public:
		CModelTree();
		CModelTree(const char *fileName);

		void update();

		~CModelTree();
	};
}
 
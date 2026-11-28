#pragma once


class mySelf 
{
private:
	U3D::CUI_Label* info;
	CCTexture *timeHand;
	bool *isOpenBag;
	static mySelf *instance;

	bool axeHandState;
	bool knifeHandState;
	bool WoodenBowHandState;
	bool WoodenBowHandFireState;
	bool TorchHandState;

	U3D::Button *deadLater[3];//0:Restart 1:Quit 2:backTitleScene

public:
	static mySelf*getInstance();
	void myDraw();
	void myUpdate();
	void myMsgProc(HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam);
	void lookWatch();

	void setAxeHandState(bool s){axeHandState=s;}
	void setKnifeHandState(bool k){knifeHandState=k;}
	void setWoodenBowHandState(bool w){WoodenBowHandState=w;}
	void setWoodenBowHandFireState(bool w) {WoodenBowHandFireState = w;}
	void setTorchHandState(bool t){TorchHandState=t;}
	void hideAllHand();

	void Restart(U3D::CUI*ui);
	void Quit(U3D::CUI*ui);
	void backTitleScene(U3D::CUI*ui);

	mySelf();
	~mySelf();
};


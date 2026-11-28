#pragma once


	class Callback
	{
		//event_selector current;
		static Callback*insrance;
	public:
		static Callback*getInstance();


		void addHungerCallBack(U3D::CUI*ui);


		Callback();
		~Callback();
	};


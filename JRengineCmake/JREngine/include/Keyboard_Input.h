#pragma once
#include <array>
#include <string>
#include <map>

namespace JR {
	enum  Keys {
		W, 
		A , 
		S, 
		D 
	};
	class Keyboard_Input
	{
	public:
		Keyboard_Input();
		~Keyboard_Input();

		void Update();
		bool isKeyPressed(Keys key);
		bool isKeyDown(Keys key);
		bool isKeyReleased(Keys key);

		void setAction(Keys key,std::string actionName);
		bool checkAction(std::string actionName);


	private:
		std::map<std::string,Keys> actions;

	};

}


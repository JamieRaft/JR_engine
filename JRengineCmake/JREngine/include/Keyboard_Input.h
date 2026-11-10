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
	enum ActionType {
		Press,
		Hold,
		Release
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
		bool checkAction(std::string actionName,ActionType actiontype);


	private:
		std::map<std::string,Keys,ActionType> actions;
		std::array<bool, 512> previousKeystate_{ };

	};

}


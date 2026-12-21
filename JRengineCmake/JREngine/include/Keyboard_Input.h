#pragma once
#include <array>
#include <string>
#include <map>


namespace JR {
	enum  Keys {
		Q, W, E, R, T, Y, U, I, O, P, A, S, D, F, G, H, J, K, L, Z, X, C, V, B, N, M, RightArrow, UpArrow, DownArrow, LeftArrow, SpaceBar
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
		bool isKeyPressed(Keys key, const bool* current);
		bool isKeyDown(Keys key,const bool* current);
		bool isKeyReleased(Keys key, const bool* current);

		void setAction(Keys key,std::string actionName);
		bool checkAction(std::string actionName,ActionType actiontype);


	private:
		// map the stores all the names and representing keys for each action
		std::map<std::string,Keys> actions;
		// array that stores the state of each of the sdl keys
		std::array<bool, 512> previousKeystate_{ };

	};

}


#include "Keyboard_Input.h"  
#include <SDL3/SDL.h>
namespace JR {
	SDL_Scancode ToScancode(JR::Keys key)
	{
		switch (key)
		{
			//Sets the enum key class to sdl keys
		case JR::Keys::W:   return SDL_SCANCODE_W;
		case JR::Keys::Q:   return SDL_SCANCODE_Q;
		case JR::Keys::E:   return SDL_SCANCODE_E;
		case JR::Keys::R:   return SDL_SCANCODE_R;
		case JR::Keys::T:   return SDL_SCANCODE_T;
		case JR::Keys::Y:   return SDL_SCANCODE_Y;
		case JR::Keys::U:   return SDL_SCANCODE_U;
		case JR::Keys::I:   return SDL_SCANCODE_I;
		case JR::Keys::O:   return SDL_SCANCODE_O;
		case JR::Keys::P:   return SDL_SCANCODE_P;
		case JR::Keys::A:   return SDL_SCANCODE_A;
		case JR::Keys::S:   return SDL_SCANCODE_S;
		case JR::Keys::D:   return SDL_SCANCODE_D;
		case JR::Keys::F:   return SDL_SCANCODE_F;
		case JR::Keys::G:   return SDL_SCANCODE_G;
		case JR::Keys::H:   return SDL_SCANCODE_H;
		case JR::Keys::J:   return SDL_SCANCODE_J;
		case JR::Keys::K:   return SDL_SCANCODE_K;
		case JR::Keys::L:   return SDL_SCANCODE_L;
		case JR::Keys::Z:   return SDL_SCANCODE_Z;
		case JR::Keys::X:   return SDL_SCANCODE_X;
		case JR::Keys::C:   return SDL_SCANCODE_C;
		case JR::Keys::V:   return SDL_SCANCODE_V;
		case JR::Keys::B:   return SDL_SCANCODE_B;
		case JR::Keys::N:   return SDL_SCANCODE_N;
		case JR::Keys::M:   return SDL_SCANCODE_M;
		case JR::Keys::RightArrow:   return SDL_SCANCODE_RIGHT;
		case JR::Keys::LeftArrow:   return SDL_SCANCODE_LEFT;
		case JR::Keys::UpArrow:   return SDL_SCANCODE_UP;
		case JR::Keys::DownArrow:   return SDL_SCANCODE_DOWN;
		case JR::Keys::SpaceBar:   return SDL_SCANCODE_SPACE;
		}

		return SDL_SCANCODE_UNKNOWN;
	}
	Keyboard_Input::Keyboard_Input()
	{

	}
	Keyboard_Input::~Keyboard_Input()
	{
	}
	
	bool Keyboard_Input::isKeyDown(Keys key) {
		// checks if the current key is down
		const bool* current = SDL_GetKeyboardState(nullptr);

		return current[ToScancode(key)];
	}
	bool Keyboard_Input::isKeyReleased(Keys key) {
		//checks if the key is currently up and if last frame it was down
		const bool* current = SDL_GetKeyboardState(nullptr);
		return !current[ToScancode(key)] &&previousKeystate_[ToScancode(key)];
	}
	bool Keyboard_Input::isKeyPressed(Keys key) {
		//checks if key is currently down and if last frame it was up
		const bool* current = SDL_GetKeyboardState(nullptr);

		return current[ToScancode(key)] &&!previousKeystate_[ToScancode(key)];
	
	}
	
	void Keyboard_Input::Update() {
		// checks all the state of all the sdl codes and sets them to the previous state
		const bool* current = SDL_GetKeyboardState(nullptr);
	
		for (int i = 0; i < SDL_SCANCODE_COUNT; ++i)
			previousKeystate_[i] = current[i];
	}
	  
	void Keyboard_Input::setAction(Keys key, std::string actionName) {
		// sets the same of the desired action to the desired key
		actions[actionName] = key;
	}
	bool Keyboard_Input::checkAction(std::string actionName,ActionType actiontype) {
		// checks if the action exists then checks if the action is happening based of the key type
		auto it = actions.find(actionName);
		if (it != actions.end()) {
			switch (actiontype)
			{
			case JR::Press:
				return isKeyPressed(it->second);
				break;
			case JR::Hold:
				return isKeyDown(it->second);
				break;
			case JR::Release:
				return isKeyReleased(it->second);
				break;
			default:
				break;
			}
			
		}
		return false;
	}
}


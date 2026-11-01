#include "Keyboard_Input.h"
#include "Keyboard_Input.h"
#include <SDL3/SDL.h>
namespace JR {
	SDL_Scancode ToScancode(JR::Keys key)
	{
		switch (key)
		{
		case JR::Keys::A:   return SDL_SCANCODE_A;
		case JR::Keys::W:  return SDL_SCANCODE_W;
		case JR::Keys::S:     return SDL_SCANCODE_S;
		case JR::Keys::D:   return SDL_SCANCODE_D;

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
		const bool* current = SDL_GetKeyboardState(nullptr);

		return current[ToScancode(key)];
	}
	bool Keyboard_Input::isKeyReleased(Keys key) {
		const bool* current = SDL_GetKeyboardState(nullptr);
		return !current[ToScancode(key)] /*&&previousKeystate_[ToScancode(key)]*/;
	}
	bool Keyboard_Input::isKeyPressed(Keys key) {
		const bool* current = SDL_GetKeyboardState(nullptr);

		return current[ToScancode(key)] /*&&!previousKeystate_[ToScancode(key)]*/;
		return false;
	}
	
	void Keyboard_Input::Update() {

	}
	
	void Keyboard_Input::setAction(Keys key, std::string actionName) {
		
		actions[actionName] = key;
	}
	bool Keyboard_Input::checkAction(std::string actionName) {
		auto it = actions.find(actionName);
		if (it != actions.end()) {
			return isKeyDown(it->second);
		}
		return false;
	}
}


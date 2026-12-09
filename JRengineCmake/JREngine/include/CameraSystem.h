#pragma once 
#include <vector>
#include "SDL3/SDl.h"

namespace JR {
	struct Camera {
		SDL_FPoint position;
		SDL_FPoint dimensions;

	};
	class CameraSystem {
	
	public:
		void SetScreenDimensions(SDL_FPoint screensize);
	private:
		Camera camera;
		int World_Width = 2000;
		int World_Height = 1000;
};


}
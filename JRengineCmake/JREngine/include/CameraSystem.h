#pragma once 
#include <vector>
#include <SDL3/SDl.h>


namespace JR {
	enum CameraType
	{
		AutoScroller,
		PlayerLock
	};
	struct Camera {
		SDL_FPoint position;
		SDL_FPoint ViewportDimensions;
		SDL_FPoint WorldDimensions;
		CameraType type;
		SDL_FPoint velocity = { 0 };



	};
	class CameraSystem {
	
	public:

		
		void SetScreenDimensions(float screensizex, float screensizey);
		void SetLevelDimensions(float worldsizex, float worldsizey);
		void SetCameraType(CameraType newType);
		void SetScrollVelocity(float vel);
		void setCameraPosition(float posx, float posy);

		// Pass delta time (seconds) and the player's current world-space center
		void Update(float dt, SDL_FPoint playerCenter);

		SDL_FPoint GetPosition() const { return camera.position; }
		SDL_FPoint GetViewportDimensions() const { return camera.ViewportDimensions; }
		CameraType GetCameraType() const { return camera.type; }
	private:
		Camera camera;
	
};


}
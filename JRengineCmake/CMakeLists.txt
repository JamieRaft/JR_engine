# CMakeList.txt : Top-level CMake project file, do global configuration
# and include sub-projects here.
#
cmake_minimum_required (VERSION 3.24)

# Enable Hot Reload for MSVC compilers if supported.


project ("JRengineCmake")


include(FetchContent)

set(SDL_SHARED ON CACHE BOOL "Build shared SDL3" FORCE)

set(SDL_STATIC OFF CACHE BOOL "Do not build static SDL3" FORCE)

set(SDL_TEST_LIBRARY OFF CACHE BOOL "Do not build SDL3 test support" FORCE)

set(SDL_TESTS OFF CACHE BOOL "Do not build SDL3 tests" FORCE)

set(SDL_EXAMPLES OFF CACHE BOOL "Do not build SDL3 examples" FORCE)


FetchContent_Declare(
	SDL3
	GIT_REPOSITORY https://github.com/libsdl-org/SDL.git
	GIT_TAG release-3.4.16
	GIT_SHALLOW TRUE
	OVERRIDE_FIND_PACKAGE
)


 

FetchContent_MakeAvailable(SDL3)



set(SDLIMAGE_AVIF OFF CACHE BOOL "" FORCE)
set(SDLIMAGE_JPG OFF CACHE BOOL "" FORCE)
set(SDLIMAGE_WEBP OFF CACHE BOOL "" FORCE)
set(SDLIMAGE_TIF OFF CACHE BOOL "" FORCE)
set(SDLIMAGE_JXL OFF CACHE BOOL "" FORCE)
set(SDLIMAGE_PNG ON CACHE BOOL "" FORCE)
set(SDLIMAGE_BACKEND_STB ON CACHE BOOL "" FORCE)
set(SDLIMAGE_VENDORED OFF CACHE BOOL "" FORCE)
FetchContent_Declare(SDL3_image
    GIT_REPOSITORY https://github.com/libsdl-org/SDL_image.git
    GIT_TAG release-3.2.6
    GIT_SHALLOW TRUE
    GIT_SUBMODULES ""
)
FetchContent_MakeAvailable(SDL3_image)
set(SDLMIXER_VENDORED ON CACHE BOOL "Use vendored third-party libraries" FORCE)
set(SDLMIXER_EXAMPLES OFF CACHE BOOL "" FORCE)
set(SDLMIXER_TESTS OFF CACHE BOOL "" FORCE)




FetchContent_Declare(
    SDL3_mixer
    GIT_REPOSITORY https://github.com/libsdl-org/SDL_mixer
    GIT_TAG        release-3.2.6 
    GIT_SHALLOW    TRUE
)
FetchContent_MakeAvailable(SDL3_mixer)

set(BOX2D_BUILD_UNIT_TESTS OFF CACHE INTERNAL "")
set(BOX2D_BUILD_DOCS OFF CACHE INTERNAL "")
FetchContent_Declare(
  box2d
  GIT_REPOSITORY https://github.com/erincatto/box2d
  GIT_TAG        v3.2.0 
)
FetchContent_MakeAvailable(box2d)
FetchContent_Declare(
    nlohmannJSON    
    GIT_REPOSITORY https://github.com/nlohmann/json.git
    GIT_TAG v3.12.0
    GIT_SHALLOW TRUE
)
FetchContent_MakeAvailable(nlohmannJSON)







add_library(JREngine STATIC JREngine/src/JREngine.cpp JREngine/src/TextureSDL.cpp
JREngine/src/Renderer.cpp  JREngine/src/CameraSystem.cpp  
JREngine/src/Keyboard_Input.cpp  JREngine/src/Scene.cpp  JREngine/src/PhysicsSystem.cpp
JREngine/src/GameObject.cpp JREngine/src/AudioSystem.cpp JREngine/src/ResourceManager.cpp)


add_library(Game STATIC Game/src/Game.cpp Game/src/PlayerMovementsystem.cpp   Game/src/SceneSerializer.cpp )








add_executable(GameApp GameApp/src/GameApp.cpp)

target_include_directories(JREngine PUBLIC JREngine/include )

target_include_directories(Game PUBLIC Game/include )






target_link_libraries(Game PUBLIC  JREngine nlohmann_json::nlohmann_json)
target_link_libraries(JREngine PUBLIC SDL3::SDL3  SDL3_image::SDL3_image box2d SDL3_mixer::SDL3_mixer)




target_link_libraries(GameApp PRIVATE Game)







if(WIN32)
	add_custom_target(StageRuntime
		COMMAND ${CMAKE_COMMAND} -E copy_if_different
			$<TARGET_FILE:SDL3::SDL3> $<TARGET_FILE_DIR:GameApp>
            $<TARGET_FILE:SDL3_image::SDL3_image>   $<TARGET_FILE:SDL3_mixer::SDL3_mixer> $<TARGET_FILE_DIR:GameApp>  
			   $<TARGET_FILE:box2d> $<TARGET_FILE_DIR:GameApp>  
		VERBATIM)
	 
		add_custom_command(TARGET GameApp POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_directory
    ${CMAKE_SOURCE_DIR}/Resources $<TARGET_FILE_DIR:GameApp>/Resources)
	add_dependencies(GameApp StageRuntime)

endif()



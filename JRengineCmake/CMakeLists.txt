# CMakeList.txt : Top-level CMake project file, do global configuration
# and include sub-projects here.
#
cmake_minimum_required (VERSION 3.24)

# Enable Hot Reload for MSVC compilers if supported.


project ("JRengineCmake")


include(FetchContent)

set(SDLSHARED ON CACHE BOOL "Build shared SDL3" FORCE)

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






add_library(JREngine STATIC JREngine/src/JREngine.cpp)
add_library(Game STATIC Game/src/Game.cpp )
add_library(Renderer STATIC JREngine/src/Renderer.cpp )
add_library(Texture INTERFACE JREngine/include/Texture.h)
add_library(Components INTERFACE JREngine/include/Components/Components.h)
add_library(TransformComp INTERFACE JREngine/include/Components/TransformComp.h)
add_library(TextureSDL STATIC JREngine/src/TextureSDL.cpp)
add_library(GameObject STATIC JREngine/src/GameObject.cpp)
add_executable(GameApp GameApp/src/GameApp.cpp)

target_include_directories(JREngine PUBLIC JREngine/include)
target_include_directories(Renderer PUBLIC JREngine/include)
target_include_directories(TextureSDL PUBLIC JREngine/include)
target_include_directories(GameObject PUBLIC JREngine/include)




target_include_directories(Game PUBLIC Game/include)
target_link_libraries(Game PUBLIC JREngine)
target_link_libraries(JREngine PRIVATE SDL3::SDL3)
target_link_libraries(Renderer PRIVATE SDL3::SDL3)
target_link_libraries(TextureSDL PRIVATE SDL3::SDL3)


target_link_libraries(GameApp PUBLIC JREngine)

target_link_libraries(GameApp PRIVATE Game)
target_link_libraries(GameObject PRIVATE Components)
target_link_libraries(TransformComp INTERFACE Components)
target_link_libraries(JREngine PUBLIC Renderer)
target_link_libraries(Renderer PUBLIC TextureSDL)
target_link_libraries(Renderer PUBLIC Texture)
target_link_libraries(Game PRIVATE Renderer)
target_link_libraries(Game PRIVATE GameObject)

if(WIN32)
	add_custom_target(StageRuntime
		COMMAND ${CMAKE_COMMAND} -E copy_if_different
			$<TARGET_FILE:SDL3::SDL3> $<TARGET_FILE_DIR:GameApp>
		VERBATIM)
		add_custom_command(TARGET GameApp POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_directory
    ${CMAKE_SOURCE_DIR}/Resources $<TARGET_FILE_DIR:GameApp>/Resources)
	add_dependencies(GameApp StageRuntime)

endif()



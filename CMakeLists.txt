cmake_minimum_required(VERSION 3.22..)

include(FetchContent)

project(CivGame)

## GLFW -----------------------------------------------
FetchContent_Declare(glfw
	GIT_REPOSITORY https://github.com/glfw/glfw.git
	GIT_TAG 3.4
	GIT_SHALLOW TRUE
)
set(GLFW_BUILD_EXAMPLES OFF CACHE BOOL "" FORCE)
set(GLFW_BUILD_TESTS OFF CACHE BOOL "" FORCE)
## ----------------------------------------------------

## GLM ------------------------------------------------
FetchContent_Declare(
	glm
	GIT_REPOSITORY	https://github.com/g-truc/glm.git
	GIT_TAG 	0af55ccecd98d4e5a8d1fad7de25ba429d60e863 #refs/tags/1.0.1
	GIT_SHALLOW TRUE
)
## ----------------------------------------------------

FetchContent_MakeAvailable(glfw glm)

add_executable(CivGame)

target_link_libraries(CivGame
	PRIVATE
	glfw
	glm::glm
)

target_sources(CivGame
	PRIVATE
	src/Alignment.cpp
	src/Alignment.h
	src/Button.cpp
	src/Button.h
	src/Camera.cpp
	src/Camera.h
	src/Constraint.cpp
	src/Constraint.h
	src/FontAtlas.cpp
	src/FontAtlas.h
	src/GLFWInstance.cpp
	src/GLFWInstance.h
	src/Game.cpp
	src/Game.h
	src/GameState.cpp
	src/GameState.h
	src/InputListener.cpp
	src/InputListener.h
	src/InputRelay.cpp
	src/InputRelay.h
	src/InputSource.h
	src/LayoutRect.cpp
	src/LayoutRect.h
	src/LayoutRectUser.cpp
	src/LayoutRectUser.h
	src/MainMenuState.cpp
	src/MainMenuState.h
	src/PlayState.cpp
	src/PlayState.h
	src/ResourceProvider.cpp
	src/ResourceProvider.h
	src/Shader.cpp
	src/Shader.h
	src/ShaderFactory.cpp
	src/ShaderFactory.h
	src/ShaderManager.cpp
	src/ShaderManager.h
	src/Text.cpp
	src/Text.h
	src/Texture.cpp
	src/Texture.h
	src/TextureFactory.cpp
	src/TextureFactory.h
	src/TextureManager.cpp
	src/TextureManager.h
	src/Vao.cpp
	src/Vao.h
	src/VaoFactory.cpp
	src/VaoFactory.h
	src/VaoManager.cpp
	src/VaoManager.h
	src/VaoPrimitive.h
	src/Window.cpp
	src/Window.h
	src/files.cpp
	src/files.h
	src/glad
	src/glad/KHR
	src/glad/KHR/khrplatform.h
	src/glad/glad.c
	src/glad/glad.h
	src/glad_and_glfw.h
	src/main.cpp
	src/stb_image.cpp
	src/stb_image.h
)

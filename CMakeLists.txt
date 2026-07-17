cmake_minimum_required(VERSION 3.22..)

include(FetchContent)

project(CivGame)

## GLFW -----------------------------------------------

FetchContent_Declare(
	glfw
	URL https://github.com/glfw/glfw/releases/download/3.4/glfw-3.4.zip
	URL_HASH SHA256=b5ec004b2712fd08e8861dc271428f048775200a2df719ccf575143ba749a3e9
	DOWNLOAD_EXTRACT_TIMESTAMP TRUE
)
set(GLFW_BUILD_WAYLAND OFF CACHE BOOL "Don't use Wayland" FORCE)
set(GLFW_BUILD_EXAMPLES OFF CACHE BOOL "Disable building of GLFW examples" FORCE)
set(GLFW_BUILD_TESTS OFF CACHE BOOL "Disable building of GLFW tests" FORCE)
set(GLFW_BUILD_DOCS OFF CACHE BOOL "Disable building of GLFW documentation" FORCE)
set(GLFW_INSTALL OFF CACHE BOOL "Disable creation of installation rules" FORCE)

## GLM ------------------------------------------------

FetchContent_Declare(
	glm
	URL https://github.com/g-truc/glm/releases/download/1.0.1/glm-1.0.1-light.zip
	URL_HASH SHA256=9a995de4da09723bd33ef194e6b79818950e5a8f2e154792f02e4615277cfb8d
	DOWNLOAD_EXTRACT_TIMESTAMP TRUE
)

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

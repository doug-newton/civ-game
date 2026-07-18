cmake_minimum_required(VERSION 3.22)
include(FetchContent)

project(CivGame)

#---------------------------------------------
# GLAD and STB - use local 3rd party sources |
#---------------------------------------------

# GLAD

add_library(glad)
target_sources(glad PRIVATE 3rdparty/glad/glad.c)
# 3rdparty/glad is required for MSVC.
# It doesn't look for files relative to the current file's directory, and glad.h includes KHR/khrplatform.h.
target_include_directories(glad PUBLIC 3rdparty/ 3rdparty/glad)

# STB

add_library(stb)
target_sources(stb PRIVATE 3rdparty/stb/stb_image.cpp)
target_include_directories(stb PUBLIC 3rdparty/)

#-------------------------------------------------------
# GLFW and GLM - download sources from github releases |
#-------------------------------------------------------

# GLFW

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

# GLM

FetchContent_Declare(
	glm
	URL https://github.com/g-truc/glm/releases/download/1.0.1/glm-1.0.1-light.zip
	URL_HASH SHA256=9a995de4da09723bd33ef194e6b79818950e5a8f2e154792f02e4615277cfb8d
	DOWNLOAD_EXTRACT_TIMESTAMP TRUE
	# The GLM source has no top-level "glm" directory.
	# Therefore download GLM into a subdirectory, so that we can include <glm/glm.hpp> instead of <glm/hpp>.
	SOURCE_DIR "${CMAKE_BINARY_DIR}/_deps/glm/glm"
)

FetchContent_MakeAvailable(glfw glm)

# Set up a dummy library to hold the header root for GLM (see comments in FetchContent_Declare).
add_library(glm_root INTERFACE)
target_include_directories(glm_root INTERFACE "${CMAKE_BINARY_DIR}/_deps/glm")

add_executable(civ_game)

set_target_properties(civ_game
	PROPERTIES
		CXX_STANDARD 17
		CXX_STANDARD_REQUIRED YES
		CXX_EXTENSIONS OFF
)

if(${CMAKE_CXX_COMPILER_ID} STREQUAL GNU)
	target_compile_options(civ_game PRIVATE -pedantic-errors)
endif()

# We don't need 'glm' - only 'glm_root', since we're using GLM as a header-only library.
target_link_libraries(civ_game glad stb glfw glm_root)

target_sources(civ_game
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
		src/glad_and_glfw.h
		src/main.cpp
)

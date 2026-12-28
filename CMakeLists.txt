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

#-----------
# CIV GAME |
#-----------

set(civ_properties
	PROPERTIES
		CXX_STANDARD 17
		CXX_STANDARD_REQUIRED YES
		CXX_EXTENSIONS OFF
)

set(civ_compile_options)

if(${CMAKE_CXX_COMPILER_ID} STREQUAL GNU)
	set(civ_compile_options PRIVATE -Wall -Wextra -Wnon-virtual-dtor -pedantic-errors)
elseif(${CMAKE_CXX_COMPILER_ID} STREQUAL MSVC)
	set(civ_compile_options PRIVATE /W4)
endif()

# ECS

add_library(civ_game_ecs)
set_target_properties(civ_game_ecs ${civ_properties})
target_compile_options(civ_game_ecs ${civ_compile_options})

target_include_directories(civ_game_ecs PRIVATE src/)

target_sources(civ_game_ecs
	PRIVATE
		src/ecs/EntityId.cpp
		src/ecs/EntityRegistry.cpp
)

# LIB

add_library(civ_game_lib)
set_target_properties(civ_game_lib ${civ_properties})
target_compile_options(civ_game_lib ${civ_compile_options})
target_link_libraries(civ_game_lib civ_game_ecs glad stb glfw glm_root)

target_include_directories(civ_game_lib PUBLIC src/)

target_sources(civ_game_lib
	PRIVATE
		src/Alignment.cpp
		src/Button.cpp
		src/Camera.cpp
		src/Constraint.cpp
		src/FontAtlas.cpp
		src/GLFWInstance.cpp
		src/Game.cpp
		src/GameState.cpp
		src/InputPoller.cpp
		src/InputState.cpp
		src/LayoutRect.cpp
		src/LayoutRectUser.cpp
		src/MainMenuState.cpp
		src/PlayState.cpp
		src/ResourceProvider.cpp
		src/Shader.cpp
		src/ShaderFactory.cpp
		src/ShaderManager.cpp
		src/Text.cpp
		src/Texture.cpp
		src/TextureFactory.cpp
		src/TextureManager.cpp
		src/Vao.cpp
		src/VaoFactory.cpp
		src/VaoManager.cpp
		src/VillagerMovementSystem.cpp
		src/VillagerRenderingSystem.cpp
		src/VillagerSelectionSystem.cpp
		src/VillagerTargetingSystem.cpp
		src/Window.cpp
		src/World.cpp
		src/files.cpp
)

# EXE

add_executable(civ_game)
set_target_properties(civ_game ${civ_properties})
target_compile_options(civ_game ${civ_compile_options})
target_link_libraries(civ_game civ_game_lib)

target_sources(civ_game PRIVATE src/main.cpp)

#--------------
# GOOGLE TEST |
#--------------

FetchContent_Declare(
	googletest
	URL https://github.com/google/googletest/archive/refs/tags/v1.18.0.tar.gz
	URL_HASH SHA256=6e3191c1455468b3fc35a417fb565c1c5071aee1b7e7f85e30cf48a98d37d8b5
	DOWNLOAD_EXTRACT_TIMESTAMP TRUE
)
# For Windows: Prevent overriding the parent project's compiler/linker settings
set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)
set(BUILD_GMOCK OFF CACHE BOOL "Builds the googlemock subproject" FORCE)
set(INSTALL_GTEST OFF CACHE BOOL "Enable installation of googletest. (Projects embedding googletest may want to turn this OFF.)" FORCE)

FetchContent_MakeAvailable(googletest)

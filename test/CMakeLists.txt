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

add_executable(civ_game_test)
set_target_properties(civ_game_test ${civ_properties})
target_compile_options(civ_game_test ${civ_compile_options})
target_link_libraries(civ_game_test PRIVATE civ_game_ecs GTest::gtest_main)

target_sources(civ_game_test
	PRIVATE
		ecs/EntityIdTests.cpp
		ecs/EntityRegistryTests.cpp
		ecs/ComponentStoreTests.cpp
)

include(GoogleTest)
gtest_discover_tests(civ_game_test)

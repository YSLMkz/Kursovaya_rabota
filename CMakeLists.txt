cmake_minimum_required(VERSION 3.16)
project(SnowPass LANGUAGES CXX)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(SFML_STATIC_LIBRARIES ON)
find_package(SFML 2.6 COMPONENTS graphics window system QUIET)
if(NOT SFML_FOUND)
    include(FetchContent)
    set(CMAKE_POLICY_VERSION_MINIMUM 3.5)
    set(BUILD_SHARED_LIBS OFF)
    set(SFML_BUILD_NETWORK OFF)
    set(SFML_BUILD_AUDIO OFF)
    FetchContent_Declare(sfml
        GIT_REPOSITORY https://github.com/SFML/SFML.git
        GIT_TAG 2.6.2
        GIT_SHALLOW TRUE)
    FetchContent_MakeAvailable(sfml)
endif()
add_executable(SnowPass main.cpp)
target_link_libraries(SnowPass PRIVATE sfml-graphics sfml-window sfml-system)
if(MSVC)
    target_compile_options(SnowPass PRIVATE /utf-8)
endif()
add_custom_command(TARGET SnowPass POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_directory
    "${CMAKE_CURRENT_SOURCE_DIR}/assets" "$<TARGET_FILE_DIR:SnowPass>/assets")
if(MINGW)
    target_link_options(SnowPass PRIVATE -static -mwindows)
endif()

include(CTest)
if(BUILD_TESTING)
    include(FetchContent)
    set(INSTALL_GTEST OFF)
    set(BUILD_GMOCK OFF)
    set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)
    FetchContent_Declare(googletest
        GIT_REPOSITORY https://github.com/google/googletest.git
        GIT_TAG v1.15.2
        GIT_SHALLOW TRUE)
    FetchContent_MakeAvailable(googletest)
    add_executable(SnowTests tests.cpp)
    target_link_libraries(SnowTests PRIVATE GTest::gtest_main)
    if(MINGW)
        target_link_options(SnowTests PRIVATE -static)
    endif()
    include(GoogleTest)
    gtest_discover_tests(SnowTests)
endif()

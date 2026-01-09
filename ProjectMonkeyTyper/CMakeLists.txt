cmake_minimum_required(VERSION 3.27)
project(ProjectMonkeyTyper)

set(CMAKE_CXX_STANDARD 20)

include(FetchContent)

set(BUILD_SHARED_LIBS FALSE)

FetchContent_Declare(
        SFML
        GIT_REPOSITORY https://github.com/SFML/SFML.git
        GIT_TAG 2.6.1
)

FetchContent_MakeAvailable(SFML)

add_executable(ProjectMonkeyTyper main.cpp)


target_link_libraries(ProjectMonkeyTyper sfml-graphics sfml-audio)



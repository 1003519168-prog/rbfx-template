cmake_minimum_required(VERSION 3.20)
project(OMNIUM LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

include(FetchContent)

FetchContent_Declare(
    rbfx
    GIT_REPOSITORY https://github.com/rbfx/rbfx.git
    GIT_TAG        master
    GIT_SHALLOW    TRUE
)

set(RBFX_SAMPLES OFF CACHE BOOL "" FORCE)
set(RBFX_TOOLS   OFF CACHE BOOL "" FORCE)
set(RBFX_TESTING OFF CACHE BOOL "" FORCE)
set(RBFX_EXTRAS  OFF CACHE BOOL "" FORCE)

FetchContent_MakeAvailable(rbfx)

if(ANDROID)
    add_library(OMNIUM SHARED main.cpp)
else()
    add_executable(OMNIUM WIN32 main.cpp)
endif()

target_link_libraries(OMNIUM PRIVATE Urho3D)

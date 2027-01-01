cmake_minimum_required(VERSION 3.22)
project(horion_port LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

include(FetchContent)
# preloader-android 0.2.3. LeviLauncher ships the runtime library; only link here.
FetchContent_Declare(preloader
    GIT_REPOSITORY https://github.com/LiteLDev/preloader-android.git
    GIT_TAG 92a5b2d49724ff76e66378b7b753373054fd7301)
FetchContent_MakeAvailable(preloader)

add_library(horion_port SHARED src/Main.cpp)
target_compile_options(horion_port PRIVATE -Wall -Wextra -fvisibility=hidden)
target_link_libraries(horion_port PRIVATE preloader log)
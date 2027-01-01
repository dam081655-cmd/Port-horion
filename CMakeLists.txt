cmake_minimum_required(VERSION 3.22)
project(horion_port LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

include(FetchContent)
# Commit pinned by LeviLauncher v1.7.8. Only link here.
FetchContent_Declare(preloader
    GIT_REPOSITORY https://github.com/LiteLDev/preloader-android.git
    GIT_TAG cc08b40a31471d3e2dedb267f5f17b28da2b0604)
FetchContent_MakeAvailable(preloader)

add_library(horion_port SHARED src/Main.cpp)
target_compile_options(horion_port PRIVATE -Wall -Wextra -fvisibility=hidden)
target_link_libraries(horion_port PRIVATE preloader log)
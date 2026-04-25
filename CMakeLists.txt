cmake_minimum_required(VERSION 3.31)
project(Alg)

set(CMAKE_CXX_STANDARD 23)

add_executable(Alg src/main.cpp
        src/BitMap.cpp
        include/CalTime.h
        include/Math.h
        include/StringFunc.h
)

add_executable(Mian src/mian.cpp
        include/CalTime.h
        include/Math.h)

target_include_directories(Alg PUBLIC
        include
)

target_include_directories(Mian PUBLIC
        include
)
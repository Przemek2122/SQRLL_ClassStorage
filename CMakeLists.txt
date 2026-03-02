cmake_minimum_required(VERSION 3.20)
project(SQRLL_ClassStorage)

set(CMAKE_CXX_STANDARD 17)

add_library(${PROJECT_NAME}
    Sources/SQRLLClass.cpp
)

target_compile_features(${PROJECT_NAME} PUBLIC cxx_std_17)

target_include_directories(${PROJECT_NAME} PUBLIC Sources)

set_target_properties(${PROJECT_NAME} PROPERTIES
    POSITION_INDEPENDENT_CODE ON
)

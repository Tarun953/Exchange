cmake_minimum_required(VERSION 3.10)
project(Exchange CXX)

set(CMAKE_CXX_STANDARD 20)

add_library(common
	src/Common/ConfigReader.cpp
	src/Common/Logger.cpp
	src/Common/utils.cpp
)
target_include_directories(common PUBLIC ${CMAKE_SOURCE_DIR}/include)

add_executable(EXCHANGE main.cpp)
target_link_libraries(EXCHANGE PRIVATE common)

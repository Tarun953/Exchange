cmake_minimum_required(VERSION 3.10)
project(Exchange CXX)

set(CMAKE_CXX_STANDARD 20)

add_library(common
	src/Common/ConfigReader.cpp
	src/Common/Logger.cpp
	src/Common/utils.cpp
 "src/OrderBook/Order.cpp")
target_include_directories(common PUBLIC ${CMAKE_SOURCE_DIR}/include)

add_library(orderbook
	src/OrderBook/Level.cpp
	src/OrderBook/Book.cpp
 "src/OrderBook/Order.cpp")
target_include_directories(orderbook PUBLIC ${CMAKE_SOURCE_DIR}/include)

add_executable(EXCHANGE main.cpp "src/OrderBook/Order.cpp")
target_link_libraries(EXCHANGE PRIVATE common)

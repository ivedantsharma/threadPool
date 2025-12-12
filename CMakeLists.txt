cmake_minimum_required(VERSION 3.10)

project(QuantThreadPool)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED True)

add_executable(threadpool_test main.cpp ThreadPool.cpp)

find_package(Threads REQUIRED)
target_link_libraries(threadpool_test Threads::Threads)
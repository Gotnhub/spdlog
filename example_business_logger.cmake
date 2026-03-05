cmake_minimum_required(VERSION 3.10)
project(business_logger_example)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# 添加 spdlog 头文件路径
include_directories(${CMAKE_CURRENT_SOURCE_DIR}/include)

# 创建示例程序可执行文件
add_executable(example_business_logger example_business_logger.cpp)

# 链接线程库
find_package(Threads REQUIRED)
target_link_libraries(example_business_logger Threads::Threads)

# 如果需要编译版本而非仅头文件,取消下面的注释
# add_subdirectory(${CMAKE_CURRENT_SOURCE_DIR})
# target_link_libraries(example_business_logger spdlog::spdlog)

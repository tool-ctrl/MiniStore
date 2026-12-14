
# 最低 CMake 版本
cmake_minimum_required(VERSION 3.20)

# 项目名称
project(MiniStore LANGUAGES CXX)

# 使用 C++17
set(CMAKE_CXX_STANDARD 17)

# 必须支持指定的 C++ 标准
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# 禁止编译器使用非标准扩展
set(CMAKE_CXX_EXTENSIONS OFF)

# 创建可执行程序
add_executable(MiniStore
    main.cpp

    Product.cpp
    ProductManager.cpp
    ProductStorage.cpp

    Order.cpp
    OrderManager.cpp
    OrderStorage.cpp
)

# 指定头文件搜索目录
target_include_directories(MiniStore
    PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}
)

# 编译警告设置
if(MSVC)
    target_compile_options(MiniStore PRIVATE
        /W4
        /utf-8
    )
else()
    target_compile_options(MiniStore PRIVATE
        -Wall
        -Wextra
        -Wpedantic
    )
endif()

# 设置 Visual Studio 调试时的工作目录
set_property(
    TARGET MiniStore
    PROPERTY VS_DEBUGGER_WORKING_DIRECTORY
    "${CMAKE_CURRENT_SOURCE_DIR}"
)

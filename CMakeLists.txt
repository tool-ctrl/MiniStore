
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
    "StoreApp.cpp"
    AppConfig.cpp
    Logger.cpp
    
)

add_executable(selftest
    tests/testcode.cpp
    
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


# ==============================
# GoogleTest
# ==============================

include(FetchContent)

# Windows 下统一运行库配置
set(gtest_force_shared_crt ON CACHE BOOL "" FORCE) 

# 下载 GoogleTest
FetchContent_Declare(
    googletest
    URL https://github.com/google/googletest/archive/03597a01ee50ed33e9dfd640b249b4be3799d395.zip
)

FetchContent_MakeAvailable(googletest)

# 启用测试
enable_testing()

# 创建测试程序
add_executable(MiniStoreTests
    tests/BasicTests.cpp
    tests/ProductTests.cpp
    Product.cpp
    "tests/ProductManagerTests.cpp"
    ProductManager.cpp
    "tests/OrderTests.cpp"
    Order.cpp
    "tests/OrderManagerTests.cpp"
    OrderManager.cpp
    "tests/ProductStorageTests.cpp"
    ProductStorage.cpp 
    "tests/OrderStorageTests.cpp"
    OrderStorage.cpp )

# 设置头文件搜索路径
target_include_directories(MiniStoreTests
    PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}
)

# 链接 GoogleTest
target_link_libraries(MiniStoreTests
    PRIVATE
    GTest::gtest_main
)

# 设置 UTF-8 编码
if(MSVC)
    target_compile_options(MiniStoreTests PRIVATE
        /utf-8
    )
endif()

# 自动发现测试用例
include(GoogleTest)

gtest_discover_tests(MiniStoreTests)
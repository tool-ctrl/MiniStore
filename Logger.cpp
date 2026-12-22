#include "Logger.h"

#include <chrono>
#include <ctime>
#include <filesystem>
#include <iomanip>
#include <iostream>
#include <sstream>
#include <system_error>

// 构造函数
Logger::Logger(const std::string& filePath) {
    std::filesystem::path path(filePath);

    // 自动创建日志目录
    std::error_code ec;

    if (!path.parent_path().empty()) {
        std::filesystem::create_directories(
            path.parent_path(),
            ec
        );
    }

    if (ec) {
        return;
    }

    // 追加模式打开日志文件
    file_.open(
        filePath,
        std::ios::out | std::ios::app
    );
}

// 检查日志文件是否成功打开
bool Logger::isOpen() const noexcept {
    return file_.is_open();
}

// 普通信息
void Logger::info(const std::string& message) {
    write("INFO", message);
}

// 警告信息
void Logger::warning(const std::string& message) {
    write("WARNING", message);
}

// 错误信息
void Logger::error(const std::string& message) {
    write("ERROR", message);
}

// 写入日志
void Logger::write(const std::string& level,const std::string& message) {
    if (!file_.is_open()) {
        return;
    }

    // 加锁，防止多个线程同时写入
    std::lock_guard<std::mutex> lock(mutex_);

    // 获取当前时间
    auto now = std::chrono::system_clock::now();

    std::time_t currentTime =
        std::chrono::system_clock::to_time_t(now);

    std::tm localTime{};

#ifdef _WIN32
    localtime_s(&localTime, &currentTime);
#else
    localtime_r(&currentTime, &localTime);
#endif

    // 格式化时间
    std::ostringstream timeStream;

    timeStream << std::put_time(
        &localTime,
        "%Y-%m-%d %H:%M:%S"
    );

    // 写入日志
    file_ << "["
        << timeStream.str()
        << "] ["
        << level
        << "] "
        << message
        << '\n';

    // 刷新缓冲区
    file_.flush();

    if (!file_) {
        std::cerr << "Failed to write log!"
            << std::endl;
    }
}
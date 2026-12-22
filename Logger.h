#pragma once

#include <fstream>
#include <mutex>
#include <string>

class Logger {
public:
    // 构造函数
    explicit Logger(const std::string& filePath);

    // 检查日志文件是否成功打开
    bool isOpen() const noexcept;

    // 普通信息
    void info(const std::string& message);

    // 警告信息
    void warning(const std::string& message);

    // 错误信息
    void error(const std::string& message);

private:
    // 写入日志
    void write(const std::string& level,
        const std::string& message);

private:
    std::ofstream file_;

    std::mutex mutex_;
};
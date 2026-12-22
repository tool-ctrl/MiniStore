#include "AppConfig.h"

#include <fstream>
#include <string>
#include <utility>

// 去除字符串两端的空白字符
namespace {
    std::string trim(const std::string& text) {
        const auto begin = text.find_first_not_of(" \t\r\n");

        if (begin == std::string::npos) {
            return "";
        }

        const auto end = text.find_last_not_of(" \t\r\n");

        return text.substr(begin, end - begin + 1);
    }
}

// 从配置文件加载参数
bool AppConfig::loadFromFile(const std::string& filePath) {
    std::ifstream file(filePath);

    if (!file.is_open()) {
        return false;
    }

    std::string productPath = productFilePath_;

    std::string orderPath = orderFilePath_;

    std::string line;

    while (std::getline(file, line)) {
        line = trim(line);

        // 跳过空行和注释
        if (line.empty() || line[0] == '#') {
            continue;
        }

        // 查找等号
        const auto delimiter = line.find('=');

        if (delimiter == std::string::npos) {
            return false;
        }

        std::string key = trim(line.substr(0, delimiter));

        std::string value = trim(line.substr(delimiter + 1));

        if (value.empty()) {
            return false;
        }

        if (key == "product_file") {
            productPath = value;
        }
        else if (key == "order_file") {
            orderPath = value;
        }
        else {
            return false;
        }
    }

    if (file.bad()) {
        return false;
    }

    if (productPath.empty() || orderPath.empty()) {
        return false;
    }

    // 所有配置检查通过后，再更新成员变量
    productFilePath_ = std::move(productPath);

    orderFilePath_ = std::move(orderPath);

    return true;
}

// 获取商品数据文件路径
const std::string& AppConfig::getProductFilePath() const noexcept {
    return productFilePath_;
}

// 获取订单数据文件路径
const std::string& AppConfig::getOrderFilePath() const noexcept {
    return orderFilePath_;
}
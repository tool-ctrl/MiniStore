#pragma once

#include <string>

class AppConfig {
public:
    // 从配置文件加载参数
    bool loadFromFile(const std::string& filePath);

    // 获取商品数据文件路径
    const std::string& getProductFilePath() const noexcept;

    // 获取订单数据文件路径
    const std::string& getOrderFilePath() const noexcept;

private:
    std::string productFilePath_{ "data/products.txt" };

    std::string orderFilePath_{ "data/orders.txt" };
};
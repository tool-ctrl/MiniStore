#pragma once

#include <string>
#include <vector>

#include "Product.h"

class ProductStorage {
public:
    // 保存商品数据
    bool saveProducts(const std::vector<Product>& products,
        const std::string& filePath) const;

    // 读取商品数据
    bool loadProducts(const std::string& filePath,
        std::vector<Product>& products) const;
};
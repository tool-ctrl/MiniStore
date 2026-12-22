#pragma once

#include <cstddef>
#include <optional>
#include <unordered_map>
#include <vector>

#include "Product.h"

class ProductManager {
public:
    // 添加商品
    bool addProduct(const Product& product);

    // 删除商品
    bool removeProduct(int id);

    // 查找商品
    Product* findProduct(int id);

    // const 版本的查找
    const Product* findProduct(int id) const;

    // 展示所有商品
    void showAllProducts() const;

    // 按价格排序展示商品
    void showProductsSortedByPrice() const;

    // 删除库存为 0 的商品
    std::size_t removeOutOfStockProducts();

    // 根据商品 ID 查询价格
    std::optional<double> getProductPrice(int id) const;

    // 获取所有商品的快照
    std::vector<Product> getAllProducts() const;
private:
    std::unordered_map<int, Product> products_;
};
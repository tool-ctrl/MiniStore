
#include "ProductManager.h"

#include <iostream>
#include <iomanip>
#include <algorithm>

// 添加商品
bool ProductManager::addProduct(const Product& product) {
    auto result = products_.emplace(product.getId(), product);

    return result.second;
}

// 删除指定 ID 的商品
bool ProductManager::removeProduct(int id) {
    return products_.erase(id) > 0;
}

// 查找商品
Product* ProductManager::findProduct(int id) {
    auto it = products_.find(id);

    if (it == products_.end()) {
        return nullptr;
    }

    return &it->second;
}

// const 版本的查找
const Product* ProductManager::findProduct(int id) const {
    auto it = products_.find(id);

    if (it == products_.end()) {
        return nullptr;
    }

    return &it->second;
}

// 展示所有商品
// Display all products in the store
void ProductManager::showAllProducts() const {
    if (products_.empty()) {
        std::cout << "No products available!" << std::endl;
        return;
    }

    std::cout << "\n========== Product List ==========\n";

    std::cout << std::fixed << std::setprecision(2);

    for (const auto& entry : products_) {
        const auto& product = entry.second;

        std::cout << "ID: " << product.getId()
            << " | Name: " << product.getName()
            << " | Price: " << product.getPrice()
            << " | Stock: " << product.getStock()
            << std::endl;
    }

    std::cout << "==================================\n";
}

// 按价格从低到高排序展示商品
void ProductManager::showProductsSortedByPrice() const {
    std::vector<const Product*> sortedProducts;

    sortedProducts.reserve(products_.size());

    for (const auto& entry : products_) {
        sortedProducts.push_back(&entry.second);
    }

    std::sort(sortedProducts.begin(), sortedProducts.end(), [](const Product* lhs, const Product* rhs) {
        if (lhs->getPrice() != rhs->getPrice()) {
            return lhs->getPrice() < rhs->getPrice();
        }

        return lhs->getId() < rhs->getId();
        });

    std::cout << "\n========== Products Sorted By Price ==========\n";

    for (const auto* product : sortedProducts) {
        std::cout << "ID: " << product->getId()
            << " | Name: " << product->getName()
            << " | Price: " << product->getPrice()
            << " | Stock: " << product->getStock()
            << std::endl;
    }

    std::cout << "===============================================\n";
}

// 删除库存为 0 的商品
std::size_t ProductManager::removeOutOfStockProducts() {
    std::size_t removedCount = 0;

    for (auto it = products_.begin(); it != products_.end();) {
        if (it->second.getStock() == 0) {
            it = products_.erase(it);
            ++removedCount;
        }
        else {
            ++it;
        }
    }

    return removedCount;
}

// 根据商品 ID 查询价格
std::optional<double> ProductManager::getProductPrice(int id) const {
    auto it = products_.find(id);

    if (it == products_.end()) {
        return std::nullopt;
    }

    return it->second.getPrice();
}

// 获取所有商品的快照
std::vector<Product> ProductManager::getAllProducts() const {
    std::vector<Product> result;

    result.reserve(products_.size());

    for (const auto& entry : products_) {
        result.push_back(entry.second);
    }

    return result;
}

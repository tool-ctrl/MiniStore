
#include "ProductStorage.h"

#include <fstream>
#include <iomanip>
#include <limits>
#include <sstream>
#include <unordered_set>
#include <exception>
#include <utility>

// 保存商品数据
bool ProductStorage::saveProducts(const std::vector<Product>& products, const std::string& filePath) const {
    std::ofstream file(filePath, std::ios::out | std::ios::trunc);  //表示以写入模式打开文件，并清空原有内容。

    if (!file.is_open()) {
        return false;
    }

    // 保证 double 数据能够较准确地往返保存
    file << std::setprecision(std::numeric_limits<double>::max_digits10);

    for (const auto& product : products) {
        file << product.getId() << " "
            << product.getPrice() << " "
            << product.getStock() << " "
            << std::quoted(product.getName())   //把字符串按"带引号"的格式写入流，并转义内部特殊字符
            << "\n";

        if (!file) {
            return false;
        }
    }

    file.flush();   //强制输出缓冲区里的数据

    if (!file) {
        return false;
    }

    file.close();

    return !file.fail();
}

// 读取商品数据
bool ProductStorage::loadProducts(const std::string& filePath, std::vector<Product>& products) const {
    std::ifstream file(filePath);

    if (!file.is_open()) {
        return false;
    }

    std::vector<Product> loadedProducts;

    std::unordered_set<int> ids;    //无序、不重复的集合容器，底层是哈希表

    std::string line;

    while (std::getline(file, line)) {
        if (line.find_first_not_of(" \t\r\n") == std::string::npos) {
            continue;
        }

        std::istringstream lineStream(line);

        int id;
        double price;
        int stock;
        std::string name;
        std::string extra;

        // 解析一行数据
        if (!(lineStream >> id >> price >> stock >> std::quoted(name))) {
            return false;
        }

        // 检查是否存在多余字段
        if (lineStream >> extra) {
            return false;
        }

        // 检查商品 ID 是否重复
        if (!ids.insert(id).second) {
            return false;
        }

        try {
            loadedProducts.emplace_back(id, name, price, stock);
        }
        catch (const std::exception&) {
            return false;
        }
    }

    if (file.bad()) {
        return false;
    }

    // 读取全部成功后，再更新外部数据
    products = std::move(loadedProducts);

    return true;
}

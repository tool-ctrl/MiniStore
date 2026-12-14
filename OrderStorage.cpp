
#include "OrderStorage.h"

#include <fstream>
#include <iomanip>
#include <limits>
#include <sstream>
#include <unordered_set>
#include <exception>
#include <utility>

// 保存订单

// 保存订单
bool OrderStorage::saveOrders(
    const std::vector<Order>& orders,
    const std::string& filePath
) const {
    std::ofstream file(filePath, std::ios::out | std::ios::trunc);

    if (!file.is_open()) {
        return false;
    }

    // 写入文件格式版本
    file << "MINISTORE_ORDERS_V2\n";

    file << std::setprecision(
        std::numeric_limits<double>::max_digits10
    );

    for (const auto& order : orders) {
        file << order.getId()
            << " "
            << static_cast<int>(order.getStatus())
            << " "
            << order.getItems().size();

        for (const auto& item : order.getItems()) {
            file << " "
                << item.productId
                << " "
                << item.unitPrice
                << " "
                << item.quantity
                << " "
                << std::quoted(item.productName);
        }

        file << "\n";

        if (!file) {
            return false;
        }
    }

    file.flush();

    if (!file) {
        return false;
    }

    file.close();

    return !file.fail();
}


// 加载订单

// 加载订单
bool OrderStorage::loadOrders(
    const std::string& filePath,
    std::vector<Order>& orders
) const {
    std::ifstream file(filePath);

    if (!file.is_open()) {
        return false;
    }

    std::vector<Order> loadedOrders;

    std::unordered_set<int> orderIds;

    std::string line;

    bool version2 = false;

    bool hasFirstRecord = false;

    // 检查文件版本
    while (std::getline(file, line)) {
        if (line.find_first_not_of(" \t\r\n") == std::string::npos) {
            continue;
        }

        if (line == "MINISTORE_ORDERS_V2") {
            version2 = true;
        }
        else {
            hasFirstRecord = true;
        }

        break;
    }

    while (hasFirstRecord || std::getline(file, line)) {
        hasFirstRecord = false;

        if (line.find_first_not_of(" \t\r\n") == std::string::npos) {
            continue;
        }

        std::istringstream lineStream(line);

        int orderId;
        int statusValue = 0;
        std::size_t itemCount;

        // V2 格式包含状态字段
        if (version2) {
            if (!(lineStream >> orderId
                >> statusValue
                >> itemCount)) {
                return false;
            }
        }
        else {
            // V1 旧格式没有状态字段
            if (!(lineStream >> orderId >> itemCount)) {
                return false;
            }
        }

        if (itemCount == 0 || itemCount > 10000) {
            return false;
        }

        if (statusValue < 0 || statusValue > 1) {
            return false;
        }

        OrderStatus status = static_cast<OrderStatus>(statusValue);

        std::vector<OrderItem> items;

        std::unordered_set<int> productIds;

        for (std::size_t i = 0; i < itemCount; i++) {
            int productId;
            double unitPrice;
            int quantity;
            std::string productName;

            if (!(lineStream >> productId
                >> unitPrice
                >> quantity
                >> std::quoted(productName))) {
                return false;
            }

            if (!productIds.insert(productId).second) {
                return false;
            }

            items.push_back({
                productId,
                productName,
                unitPrice,
                quantity
                });
        }

        // 检查多余字段
        std::string extra;

        if (lineStream >> extra) {
            return false;
        }

        // 检查重复订单 ID
        if (!orderIds.insert(orderId).second) {
            return false;
        }

        try {
            loadedOrders.emplace_back(
                orderId,
                std::move(items),
                status
            );
        }
        catch (const std::exception&) {
            return false;
        }
    }

    if (file.bad()) {
        return false;
    }

    // 全部读取成功后再更新外部数据
    orders = std::move(loadedOrders);

    return true;
}


#pragma once

#include <string>
#include <vector>

#include "Order.h"

class OrderStorage {
public:
    // 保存订单
    bool saveOrders(
        const std::vector<Order>& orders,
        const std::string& filePath
    ) const;

    // 加载订单
    bool loadOrders(
        const std::string& filePath,
        std::vector<Order>& orders
    ) const;
};

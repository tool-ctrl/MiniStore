
#pragma once

#include <vector>
#include <utility>

#include "Order.h"
#include "ProductManager.h"

enum class OrderResult {
    Success,
    EmptyItems,
    InvalidProductId,
    InvalidQuantity,
    ProductNotFound,
    InsufficientStock,
    OrderIdExhausted
};

enum class CancelOrderResult {
    Success,
    OrderNotFound,
    AlreadyCancelled,
    ProductNotFound,
    StockOverflow,
    RestoreFailed
};

class OrderManager {
public:
    // 创建订单
    OrderResult createOrder(
        ProductManager& productManager,
        const std::vector<std::pair<int, int>>& requestedItems
    );

    // 取消订单
    CancelOrderResult cancelOrder(
        ProductManager& productManager,
        int orderId
    );

    // 根据 ID 查询订单
    const Order* findOrder(int orderId) const;

    // 展示所有订单
    void showAllOrders() const;

    // 获取所有订单
    const std::vector<Order>& getAllOrders() const noexcept;

    // 加载历史订单
    bool loadOrders(std::vector<Order> orders);

private:
    std::vector<Order> orders_;

    int nextOrderId_{ 1 };
};

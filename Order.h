
#pragma once

#include <string>
#include <vector>

enum class OrderStatus {
    Created = 0,
    Cancelled = 1
};

struct OrderItem {
    int productId;
    std::string productName;
    double unitPrice;
    int quantity;

    double getSubtotal() const noexcept;
};

class Order {
public:
    Order(
        int id,
        std::vector<OrderItem> items,
        OrderStatus status = OrderStatus::Created
    );

    int getId() const noexcept;

    const std::vector<OrderItem>& getItems() const noexcept;

    double getTotalAmount() const noexcept;

    // 获取订单状态
    OrderStatus getStatus() const noexcept;

    // 将订单标记为已取消
    bool markCancelled() noexcept;

private:
    int id_;

    std::vector<OrderItem> items_;

    double totalAmount_{ 0.0 };

    OrderStatus status_{ OrderStatus::Created };
};

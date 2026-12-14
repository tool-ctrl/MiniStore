
#include "Order.h"

#include <cmath>
#include <stdexcept>
#include <utility>
#include <unordered_set>

// 计算单项商品金额
double OrderItem::getSubtotal() const noexcept {
    return unitPrice * quantity;
}

// 构造函数
Order::Order(
    int id,
    std::vector<OrderItem> items,
    OrderStatus status
) : id_(id),
items_(std::move(items)),
status_(status) {

    if (id_ <= 0) {
        throw std::invalid_argument("Invalid order ID");
    }

    if (items_.empty()) {
        throw std::invalid_argument("Order cannot be empty");
    }

    if (status_ != OrderStatus::Created &&
        status_ != OrderStatus::Cancelled) {
        throw std::invalid_argument("Invalid order status");
    }

    std::unordered_set<int> productIds;

    for (const auto& item : items_) {
        if (item.productId <= 0 ||
            item.productName.empty() ||
            !std::isfinite(item.unitPrice) ||
            item.unitPrice < 0 ||
            item.quantity <= 0) {
            throw std::invalid_argument("Invalid order item");
        }

        // 检查同一订单是否存在重复商品
        if (!productIds.insert(item.productId).second) {
            throw std::invalid_argument("Duplicate product in order");
        }

        totalAmount_ += item.getSubtotal();

        if (!std::isfinite(totalAmount_)) {
            throw std::invalid_argument("Invalid order total");
        }
    }
}

// 获取订单 ID
int Order::getId() const noexcept {
    return id_;
}

// 获取订单商品明细
const std::vector<OrderItem>& Order::getItems() const noexcept {
    return items_;
}

// 获取订单总金额
double Order::getTotalAmount() const noexcept {
    return totalAmount_;
}

// 获取订单状态
OrderStatus Order::getStatus() const noexcept {
    return status_;
}

// 标记订单为已取消
bool Order::markCancelled() noexcept {
    if (status_ == OrderStatus::Cancelled) {
        return false;
    }

    status_ = OrderStatus::Cancelled;

    return true;
}

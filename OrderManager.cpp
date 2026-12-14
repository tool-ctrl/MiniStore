
#include "OrderManager.h"

#include <iostream>
#include <iomanip>
#include <unordered_map>
#include <unordered_set>
#include <limits>
#include <utility>
#include <algorithm>
#include <limits>

// 创建订单
OrderResult OrderManager::createOrder(
    ProductManager& productManager,
    const std::vector<std::pair<int, int>>& requestedItems
) {
    if (requestedItems.empty()) {
        return OrderResult::EmptyItems;
    }

    if (nextOrderId_ <= 0 ||
        nextOrderId_ == std::numeric_limits<int>::max()) {
        return OrderResult::OrderIdExhausted;
    }

    // 第一步：合并重复的商品 ID
    std::vector<std::pair<int, int>> mergedItems;

    std::unordered_map<int, std::size_t> itemIndex;

    for (const auto& requested : requestedItems) {
        int productId = requested.first;
        int quantity = requested.second;

        if (productId <= 0) {
            return OrderResult::InvalidProductId;
        }

        if (quantity <= 0) {
            return OrderResult::InvalidQuantity;
        }

        auto it = itemIndex.find(productId);

        if (it == itemIndex.end()) {
            itemIndex.emplace(productId, mergedItems.size());

            mergedItems.emplace_back(productId, quantity);
        }
        else {
            long long newQuantity =
                static_cast<long long>(mergedItems[it->second].second)
                + quantity;

            if (newQuantity > std::numeric_limits<int>::max()) {
                return OrderResult::InvalidQuantity;
            }

            mergedItems[it->second].second =
                static_cast<int>(newQuantity);
        }
    }

    // 第二步：检查商品和库存，准备订单明细
    std::vector<OrderItem> orderItems;

    std::vector<std::pair<Product*, int>> productsToDeduct;

    for (const auto& requested : mergedItems) {
        int productId = requested.first;
        int quantity = requested.second;

        Product* product = productManager.findProduct(productId);

        if (product == nullptr) {
            return OrderResult::ProductNotFound;
        }

        if (product->getStock() < quantity) {
            return OrderResult::InsufficientStock;
        }

        OrderItem item{
            product->getId(),
            product->getName(),
            product->getPrice(),
            quantity
        };

        orderItems.push_back(std::move(item));

        productsToDeduct.emplace_back(product, quantity);
    }

    // 第三步：创建订单对象
    Order order(nextOrderId_, std::move(orderItems));

    // 先保存订单对象，再修改库存
    // 如果插入订单失败，不会提前扣减库存
    orders_.push_back(std::move(order));

    // 第四步：扣减库存
    std::size_t deductedCount = 0;

    for (const auto& item : productsToDeduct) {
        Product* product = item.first;
        int quantity = item.second;

        if (!product->decreaseStock(quantity)) {
            // 如果扣减失败，恢复之前已经扣减的库存
            for (std::size_t i = 0; i < deductedCount; i++) {
                productsToDeduct[i].first->increaseStock(
                    productsToDeduct[i].second
                );
            }

            orders_.pop_back();

            return OrderResult::InsufficientStock;
        }

        ++deductedCount;
    }

    ++nextOrderId_;

    return OrderResult::Success;
}

// 根据订单 ID 查询订单
const Order* OrderManager::findOrder(int orderId) const {
    auto it = std::find_if(
        orders_.begin(),
        orders_.end(),
        [orderId](const Order& order) {
            return order.getId() == orderId;
        }
    );

    if (it == orders_.end()) {
        return nullptr;
    }

    return &(*it);
}

// 展示所有订单
void OrderManager::showAllOrders() const {
    if (orders_.empty()) {
        std::cout << "No orders available!" << std::endl;
        return;
    }

    std::cout << std::fixed << std::setprecision(2);

    std::cout << "\n========== Order List ==========\n";

    for (const auto& order : orders_) {
        std::string status;

        if (order.getStatus() == OrderStatus::Created) {
            status = "Created";
        }
        else {
            status = "Cancelled";
        }

        std::cout << "\nOrder ID: " << order.getId()
            << " | Status: " << status
            << std::endl;

        for (const auto& item : order.getItems()) {
            std::cout << "Product ID: " << item.productId
                << " | Name: " << item.productName
                << " | Price: " << item.unitPrice
                << " | Quantity: " << item.quantity
                << " | Subtotal: " << item.getSubtotal()
                << std::endl;
        }

        std::cout << "Total Amount: "
            << order.getTotalAmount()
            << std::endl;
    }

    std::cout << "\n================================\n";
}


// 获取所有订单
const std::vector<Order>& OrderManager::getAllOrders() const noexcept {
    return orders_;
}

// 加载历史订单
bool OrderManager::loadOrders(std::vector<Order> orders) {
    std::unordered_set<int> ids;

    int maxId = 0;

    for (const auto& order : orders) {
        int id = order.getId();

        if (id <= 0 ||
            id == std::numeric_limits<int>::max() ||
            !ids.insert(id).second) {
            return false;
        }

        if (id > maxId) {
            maxId = id;
        }
    }

    orders_ = std::move(orders);

    nextOrderId_ = maxId + 1;

    return true;
}



// 取消订单
CancelOrderResult OrderManager::cancelOrder(
    ProductManager& productManager,
    int orderId
) {
    // 第一步：查找订单
    auto orderIt = std::find_if(
        orders_.begin(),
        orders_.end(),
        [orderId](const Order& order) {
            return order.getId() == orderId;
        }
    );

    if (orderIt == orders_.end()) {
        return CancelOrderResult::OrderNotFound;
    }

    Order& order = *orderIt;

    // 第二步：检查订单状态
    if (order.getStatus() == OrderStatus::Cancelled) {
        return CancelOrderResult::AlreadyCancelled;
    }

    // 第三步：检查所有商品，并准备恢复计划
    std::vector<std::pair<Product*, int>> restorePlan;

    for (const auto& item : order.getItems()) {
        Product* product = productManager.findProduct(item.productId);

        if (product == nullptr) {
            return CancelOrderResult::ProductNotFound;
        }

        // 检查库存恢复是否会溢出
        if (item.quantity <= 0 ||
            product->getStock() >
            std::numeric_limits<int>::max() - item.quantity) {
            return CancelOrderResult::StockOverflow;
        }

        restorePlan.emplace_back(product, item.quantity);
    }

    // 第四步：恢复库存
    std::size_t restoredCount = 0;

    for (const auto& item : restorePlan) {
        Product* product = item.first;
        int quantity = item.second;

        if (!product->increaseStock(quantity)) {
            // 恢复失败时，回滚之前已经恢复的库存
            for (std::size_t i = 0; i < restoredCount; i++) {
                restorePlan[i].first->decreaseStock(
                    restorePlan[i].second
                );
            }

            return CancelOrderResult::RestoreFailed;
        }

        ++restoredCount;
    }

    // 第五步：修改订单状态
    if (!order.markCancelled()) {
        // 如果状态修改失败，撤销刚才的库存恢复
        for (std::size_t i = 0; i < restoredCount; i++) {
            restorePlan[i].first->decreaseStock(
                restorePlan[i].second
            );
        }

        return CancelOrderResult::AlreadyCancelled;
    }

    return CancelOrderResult::Success;
}

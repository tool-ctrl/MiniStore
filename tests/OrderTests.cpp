#include <gtest/gtest.h>

#include "Order.h"

#include <limits>
#include <stdexcept>
#include <vector>

// 测试订单商品小计
TEST(OrderItemTest, GetSubtotalWorks) {
    OrderItem item{ 1, "Laptop", 5999.0, 2 };

    EXPECT_DOUBLE_EQ(item.getSubtotal(), 11998.0);
}

// 测试订单构造函数及基本信息
TEST(OrderTest, ConstructorWorks) {
    std::vector<OrderItem> items = {
        { 1, "Laptop", 5999.0, 1 },
        { 2, "Mouse", 99.0, 2 }
    };

    Order order(1, items);

    EXPECT_EQ(order.getId(), 1);
    EXPECT_EQ(order.getStatus(), OrderStatus::Created);
    EXPECT_EQ(order.getItems().size(), 2u);
    EXPECT_DOUBLE_EQ(order.getTotalAmount(), 6197.0);
}

// 测试空订单
TEST(OrderTest, EmptyItemsThrowsException) {
    std::vector<OrderItem> items;

    EXPECT_THROW(Order order(1, items), std::invalid_argument);
}

// 测试非法订单 ID
TEST(OrderTest, InvalidIdThrowsException) {
    std::vector<OrderItem> items = {
        { 1, "Laptop", 5999.0, 1 }
    };

    EXPECT_THROW(Order order(0, items), std::invalid_argument);
}

// 测试非法订单状态
TEST(OrderTest, InvalidStatusThrowsException) {
    std::vector<OrderItem> items = {
        { 1, "Laptop", 5999.0, 1 }
    };

    OrderStatus invalidStatus = static_cast<OrderStatus>(99);

    EXPECT_THROW(
        Order order(1, items, invalidStatus),
        std::invalid_argument
    );
}

// 测试非法商品 ID
TEST(OrderTest, InvalidProductIdThrowsException) {
    std::vector<OrderItem> items = {
        { 0, "Laptop", 5999.0, 1 }
    };

    EXPECT_THROW(Order order(1, items), std::invalid_argument);
}

// 测试商品名称为空
TEST(OrderTest, EmptyProductNameThrowsException) {
    std::vector<OrderItem> items = {
        { 1, "", 5999.0, 1 }
    };

    EXPECT_THROW(Order order(1, items), std::invalid_argument);
}

// 测试商品价格为负数
TEST(OrderTest, NegativePriceThrowsException) {
    std::vector<OrderItem> items = {
        { 1, "Laptop", -100.0, 1 }
    };

    EXPECT_THROW(Order order(1, items), std::invalid_argument);
}

// 测试商品价格不是有限数值
TEST(OrderTest, NonFinitePriceThrowsException) {
    std::vector<OrderItem> items = {
        { 1, "Laptop", std::numeric_limits<double>::infinity(), 1 }
    };

    EXPECT_THROW(Order order(1, items), std::invalid_argument);
}

// 测试商品数量为零
TEST(OrderTest, ZeroQuantityThrowsException) {
    std::vector<OrderItem> items = {
        { 1, "Laptop", 5999.0, 0 }
    };

    EXPECT_THROW(Order order(1, items), std::invalid_argument);
}

// 测试商品数量为负数
TEST(OrderTest, NegativeQuantityThrowsException) {
    std::vector<OrderItem> items = {
        { 1, "Laptop", 5999.0, -1 }
    };

    EXPECT_THROW(Order order(1, items), std::invalid_argument);
}

// 测试同一个订单存在重复商品
TEST(OrderTest, DuplicateProductThrowsException) {
    std::vector<OrderItem> items = {
        { 1, "Laptop", 5999.0, 1 },
        { 1, "Laptop", 5999.0, 2 }
    };

    EXPECT_THROW(Order order(1, items), std::invalid_argument);
}

// 测试订单总金额溢出
TEST(OrderTest, TotalOverflowThrowsException) {
    std::vector<OrderItem> items = {
        { 1, "Laptop", std::numeric_limits<double>::max(), 2 }
    };

    EXPECT_THROW(Order order(1, items), std::invalid_argument);
}

// 测试取消订单
TEST(OrderTest, MarkCancelledWorks) {
    std::vector<OrderItem> items = {
        { 1, "Laptop", 5999.0, 1 }
    };

    Order order(1, items);

    EXPECT_TRUE(order.markCancelled());

    EXPECT_EQ(order.getStatus(), OrderStatus::Cancelled);
}

// 测试重复取消订单
TEST(OrderTest, MarkCancelledTwiceReturnsFalse) {
    std::vector<OrderItem> items = {
        { 1, "Laptop", 5999.0, 1 }
    };

    Order order(1, items);

    EXPECT_TRUE(order.markCancelled());

    EXPECT_FALSE(order.markCancelled());

    EXPECT_EQ(order.getStatus(), OrderStatus::Cancelled);
}

// 测试创建时已经取消的订单
TEST(OrderTest, InitiallyCancelledReturnsFalse) {
    std::vector<OrderItem> items = {
        { 1, "Laptop", 5999.0, 1 }
    };

    Order order(1, items, OrderStatus::Cancelled);

    EXPECT_FALSE(order.markCancelled());

    EXPECT_EQ(order.getStatus(), OrderStatus::Cancelled);
}
#include <gtest/gtest.h>

#include "OrderManager.h"

#include <limits>
#include <utility>
#include <vector>

// 测试创建订单
TEST(OrderManagerTest, CreateOrderWorks) {
    ProductManager productManager;
    OrderManager orderManager;

    Product product(1, "Laptop", 1000.0, 10);

    ASSERT_TRUE(productManager.addProduct(product));

    EXPECT_EQ(
        orderManager.createOrder(productManager, { { 1, 2 } }),
        OrderResult::Success
    );

    const Order* order = orderManager.findOrder(1);

    ASSERT_NE(order, nullptr);

    EXPECT_EQ(order->getId(), 1);
    EXPECT_EQ(order->getStatus(), OrderStatus::Created);
    EXPECT_EQ(order->getItems().size(), 1u);
    EXPECT_DOUBLE_EQ(order->getTotalAmount(), 2000.0);

    EXPECT_EQ(productManager.findProduct(1)->getStock(), 8);
}

// 测试创建包含多个商品的订单
TEST(OrderManagerTest, CreateOrderWithMultipleProductsWorks) {
    ProductManager productManager;
    OrderManager orderManager;

    Product laptop(1, "Laptop", 1000.0, 10);
    Product mouse(2, "Mouse", 50.0, 10);

    productManager.addProduct(laptop);
    productManager.addProduct(mouse);

    EXPECT_EQ(
        orderManager.createOrder(
            productManager,
            { { 1, 2 },{ 2, 3 } }
        ),
        OrderResult::Success
    );

    const Order* order = orderManager.findOrder(1);

    ASSERT_NE(order, nullptr);

    EXPECT_EQ(order->getItems().size(), 2u);
    EXPECT_DOUBLE_EQ(order->getTotalAmount(), 2150.0);

    EXPECT_EQ(productManager.findProduct(1)->getStock(), 8);
    EXPECT_EQ(productManager.findProduct(2)->getStock(), 7);
}

// 测试自动合并重复商品
TEST(OrderManagerTest, CreateOrderMergesDuplicateProductIds) {
    ProductManager productManager;
    OrderManager orderManager;

    Product product(1, "Laptop", 1000.0, 10);

    productManager.addProduct(product);

    EXPECT_EQ(
        orderManager.createOrder(
            productManager,
            { { 1, 2 },{ 1, 3 } }
        ),
        OrderResult::Success
    );

    const Order* order = orderManager.findOrder(1);

    ASSERT_NE(order, nullptr);

    ASSERT_EQ(order->getItems().size(), 1u);

    EXPECT_EQ(order->getItems()[0].quantity, 5);
    EXPECT_DOUBLE_EQ(order->getTotalAmount(), 5000.0);

    EXPECT_EQ(productManager.findProduct(1)->getStock(), 5);
}

// 测试空订单
TEST(OrderManagerTest, EmptyItemsReturnsError) {
    ProductManager productManager;
    OrderManager orderManager;

    EXPECT_EQ(
        orderManager.createOrder(productManager, {}),
        OrderResult::EmptyItems
    );

    EXPECT_TRUE(orderManager.getAllOrders().empty());
}

// 测试非法商品 ID
TEST(OrderManagerTest, InvalidProductIdReturnsError) {
    ProductManager productManager;
    OrderManager orderManager;

    EXPECT_EQ(
        orderManager.createOrder(productManager, { { 0, 1 } }),
        OrderResult::InvalidProductId
    );

    EXPECT_TRUE(orderManager.getAllOrders().empty());
}

// 测试非法商品数量
TEST(OrderManagerTest, InvalidQuantityReturnsError) {
    ProductManager productManager;
    OrderManager orderManager;

    EXPECT_EQ(
        orderManager.createOrder(productManager, { { 1, 0 } }),
        OrderResult::InvalidQuantity
    );

    EXPECT_TRUE(orderManager.getAllOrders().empty());
}

// 测试商品不存在
TEST(OrderManagerTest, ProductNotFoundReturnsError) {
    ProductManager productManager;
    OrderManager orderManager;

    EXPECT_EQ(
        orderManager.createOrder(productManager, { { 999, 1 } }),
        OrderResult::ProductNotFound
    );
}

// 测试库存不足
TEST(OrderManagerTest, InsufficientStockReturnsError) {
    ProductManager productManager;
    OrderManager orderManager;

    Product product(1, "Laptop", 1000.0, 2);

    productManager.addProduct(product);

    EXPECT_EQ(
        orderManager.createOrder(productManager, { { 1, 3 } }),
        OrderResult::InsufficientStock
    );

    EXPECT_EQ(productManager.findProduct(1)->getStock(), 2);

    EXPECT_TRUE(orderManager.getAllOrders().empty());
}

// 测试其中一个商品库存不足时，不扣减其他商品库存
TEST(OrderManagerTest, FailedOrderDoesNotPartiallyDeductStock) {
    ProductManager productManager;
    OrderManager orderManager;

    Product laptop(1, "Laptop", 1000.0, 10);
    Product mouse(2, "Mouse", 50.0, 1);

    productManager.addProduct(laptop);
    productManager.addProduct(mouse);

    EXPECT_EQ(
        orderManager.createOrder(
            productManager,
            { { 1, 2 },{ 2, 2 } }
        ),
        OrderResult::InsufficientStock
    );

    EXPECT_EQ(productManager.findProduct(1)->getStock(), 10);
    EXPECT_EQ(productManager.findProduct(2)->getStock(), 1);

    EXPECT_TRUE(orderManager.getAllOrders().empty());
}

// 测试合并商品数量时发生整数溢出
TEST(OrderManagerTest, MergedQuantityOverflowReturnsError) {
    ProductManager productManager;
    OrderManager orderManager;

    EXPECT_EQ(
        orderManager.createOrder(
            productManager,
            {
                { 1, std::numeric_limits<int>::max() },
                { 1, 1 }
            }
        ),
        OrderResult::InvalidQuantity
    );

    EXPECT_TRUE(orderManager.getAllOrders().empty());
}

// 测试订单 ID 耗尽
TEST(OrderManagerTest, OrderIdExhaustedReturnsError) {
    ProductManager productManager;
    OrderManager orderManager;

    std::vector<Order> orders;

    orders.emplace_back(
        std::numeric_limits<int>::max() - 1,
        std::vector<OrderItem>{
            {1, "Laptop", 1000.0, 1}
    }
    );

    ASSERT_TRUE(orderManager.loadOrders(std::move(orders)));

    EXPECT_EQ(
        orderManager.createOrder(productManager, { { 1, 1 } }),
        OrderResult::OrderIdExhausted
    );
}

// 测试查询订单
TEST(OrderManagerTest, FindOrderWorks) {
    ProductManager productManager;
    OrderManager orderManager;

    Product product(1, "Laptop", 1000.0, 10);

    productManager.addProduct(product);

    ASSERT_EQ(
        orderManager.createOrder(productManager, { { 1, 1 } }),
        OrderResult::Success
    );

    const Order* order = orderManager.findOrder(1);

    ASSERT_NE(order, nullptr);

    EXPECT_EQ(order->getId(), 1);
}

// 测试查询不存在的订单
TEST(OrderManagerTest, FindNonExistingOrderReturnsNullptr) {
    OrderManager orderManager;

    EXPECT_EQ(orderManager.findOrder(999), nullptr);
}

// 测试获取所有订单
TEST(OrderManagerTest, GetAllOrdersWorks) {
    ProductManager productManager;
    OrderManager orderManager;

    Product product(1, "Laptop", 1000.0, 10);

    productManager.addProduct(product);

    ASSERT_EQ(
        orderManager.createOrder(productManager, { { 1, 1 } }),
        OrderResult::Success
    );

    ASSERT_EQ(
        orderManager.createOrder(productManager, { { 1, 1 } }),
        OrderResult::Success
    );

    const auto& orders = orderManager.getAllOrders();

    EXPECT_EQ(orders.size(), 2u);
}

// 测试加载历史订单
TEST(OrderManagerTest, LoadOrdersWorks) {
    OrderManager orderManager;

    std::vector<Order> orders;

    orders.emplace_back(
        5,
        std::vector<OrderItem>{
            {1, "Laptop", 1000.0, 1}
    }
    );

    orders.emplace_back(
        8,
        std::vector<OrderItem>{
            {2, "Mouse", 50.0, 2}
    }
    );

    EXPECT_TRUE(orderManager.loadOrders(std::move(orders)));

    EXPECT_EQ(orderManager.getAllOrders().size(), 2u);

    ProductManager productManager;

    Product keyboard(3, "Keyboard", 200.0, 10);

    productManager.addProduct(keyboard);

    EXPECT_EQ(
        orderManager.createOrder(productManager, { { 3, 1 } }),
        OrderResult::Success
    );

    EXPECT_NE(orderManager.findOrder(9), nullptr);
}

// 测试加载重复 ID 的订单
TEST(OrderManagerTest, LoadDuplicateOrderIdsReturnsFalse) {
    OrderManager orderManager;

    std::vector<Order> orders;

    orders.emplace_back(
        5,
        std::vector<OrderItem>{
            {1, "Laptop", 1000.0, 1}
    }
    );

    orders.emplace_back(
        5,
        std::vector<OrderItem>{
            {2, "Mouse", 50.0, 1}
    }
    );

    EXPECT_FALSE(orderManager.loadOrders(std::move(orders)));

    EXPECT_TRUE(orderManager.getAllOrders().empty());
}

// 测试加载最大整数 ID 的订单
TEST(OrderManagerTest, LoadMaxOrderIdReturnsFalse) {
    OrderManager orderManager;

    std::vector<Order> orders;

    orders.emplace_back(
        std::numeric_limits<int>::max(),
        std::vector<OrderItem>{
            {1, "Laptop", 1000.0, 1}
    }
    );

    EXPECT_FALSE(orderManager.loadOrders(std::move(orders)));

    EXPECT_TRUE(orderManager.getAllOrders().empty());
}

// 测试加载失败不会破坏原有订单
TEST(OrderManagerTest, FailedLoadDoesNotModifyExistingOrders) {
    ProductManager productManager;
    OrderManager orderManager;

    Product product(1, "Laptop", 1000.0, 10);

    productManager.addProduct(product);

    ASSERT_EQ(
        orderManager.createOrder(productManager, { { 1, 1 } }),
        OrderResult::Success
    );

    std::vector<Order> invalidOrders;

    invalidOrders.emplace_back(
        5,
        std::vector<OrderItem>{
            {1, "Laptop", 1000.0, 1}
    }
    );

    invalidOrders.emplace_back(
        5,
        std::vector<OrderItem>{
            {2, "Mouse", 50.0, 1}
    }
    );

    EXPECT_FALSE(orderManager.loadOrders(std::move(invalidOrders)));

    EXPECT_EQ(orderManager.getAllOrders().size(), 1u);

    EXPECT_NE(orderManager.findOrder(1), nullptr);

    EXPECT_EQ(
        orderManager.createOrder(productManager, { { 1, 1 } }),
        OrderResult::Success
    );

    EXPECT_NE(orderManager.findOrder(2), nullptr);
}

// 测试成功取消订单
TEST(OrderManagerTest, CancelOrderWorks) {
    ProductManager productManager;
    OrderManager orderManager;

    Product product(1, "Laptop", 1000.0, 10);

    productManager.addProduct(product);

    ASSERT_EQ(
        orderManager.createOrder(productManager, { { 1, 3 } }),
        OrderResult::Success
    );

    EXPECT_EQ(productManager.findProduct(1)->getStock(), 7);

    EXPECT_EQ(
        orderManager.cancelOrder(productManager, 1),
        CancelOrderResult::Success
    );

    EXPECT_EQ(productManager.findProduct(1)->getStock(), 10);

    const Order* order = orderManager.findOrder(1);

    ASSERT_NE(order, nullptr);

    EXPECT_EQ(order->getStatus(), OrderStatus::Cancelled);
}

// 测试取消不存在的订单
TEST(OrderManagerTest, CancelNonExistingOrderReturnsError) {
    ProductManager productManager;
    OrderManager orderManager;

    EXPECT_EQ(
        orderManager.cancelOrder(productManager, 999),
        CancelOrderResult::OrderNotFound
    );
}

// 测试重复取消订单
TEST(OrderManagerTest, CancelAlreadyCancelledOrderReturnsError) {
    ProductManager productManager;
    OrderManager orderManager;

    Product product(1, "Laptop", 1000.0, 10);

    productManager.addProduct(product);

    ASSERT_EQ(
        orderManager.createOrder(productManager, { { 1, 3 } }),
        OrderResult::Success
    );

    EXPECT_EQ(
        orderManager.cancelOrder(productManager, 1),
        CancelOrderResult::Success
    );

    EXPECT_EQ(
        orderManager.cancelOrder(productManager, 1),
        CancelOrderResult::AlreadyCancelled
    );

    EXPECT_EQ(productManager.findProduct(1)->getStock(), 10);
}

// 测试取消订单时商品不存在
TEST(OrderManagerTest, CancelOrderProductNotFoundReturnsError) {
    ProductManager productManager;
    OrderManager orderManager;

    Product product(1, "Laptop", 1000.0, 10);

    productManager.addProduct(product);

    ASSERT_EQ(
        orderManager.createOrder(productManager, { { 1, 3 } }),
        OrderResult::Success
    );

    ASSERT_TRUE(productManager.removeProduct(1));

    EXPECT_EQ(
        orderManager.cancelOrder(productManager, 1),
        CancelOrderResult::ProductNotFound
    );

    const Order* order = orderManager.findOrder(1);

    ASSERT_NE(order, nullptr);

    EXPECT_EQ(order->getStatus(), OrderStatus::Created);
}

// 测试取消订单时库存恢复发生溢出
TEST(OrderManagerTest, CancelOrderStockOverflowReturnsError) {
    ProductManager productManager;
    OrderManager orderManager;

    const int maxStock = std::numeric_limits<int>::max();

    Product product(1, "Laptop", 1000.0, maxStock - 5);

    productManager.addProduct(product);

    ASSERT_EQ(
        orderManager.createOrder(productManager, { { 1, 3 } }),
        OrderResult::Success
    );

    Product* found = productManager.findProduct(1);

    ASSERT_NE(found, nullptr);

    ASSERT_TRUE(found->increaseStock(6));

    int stockBeforeCancel = found->getStock();

    EXPECT_EQ(
        orderManager.cancelOrder(productManager, 1),
        CancelOrderResult::StockOverflow
    );

    EXPECT_EQ(found->getStock(), stockBeforeCancel);

    const Order* order = orderManager.findOrder(1);

    ASSERT_NE(order, nullptr);

    EXPECT_EQ(order->getStatus(), OrderStatus::Created);
}
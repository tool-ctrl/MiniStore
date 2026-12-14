
#include <iostream>
#include <string>
#include <vector>
#include <utility>
#include <filesystem>

#include "ProductManager.h"
#include "ProductStorage.h"
#include "OrderManager.h"
#include "OrderStorage.h"

int main() {
    ProductManager productManager;

    ProductStorage productStorage;

    OrderManager orderManager;

    OrderStorage orderStorage;

    const std::string productFilePath = "data/products.txt";

    const std::string orderFilePath = "data/orders.txt";

    // 创建数据目录
    std::error_code ec;

    std::filesystem::create_directories("data", ec);

    if (ec) {
        std::cerr << "Failed to create data directory!"
            << std::endl;

        return 1;
    }

    // ==============================
    // 第一步：加载商品数据
    // ==============================

    if (std::filesystem::exists(productFilePath)) {
        std::vector<Product> loadedProducts;

        if (!productStorage.loadProducts(
            productFilePath,
            loadedProducts
        )) {
            std::cerr << "Failed to load products!"
                << std::endl;

            return 1;
        }

        for (const auto& product : loadedProducts) {
            if (!productManager.addProduct(product)) {
                std::cerr << "Duplicate product ID!"
                    << std::endl;

                return 1;
            }
        }

        std::cout << "Loaded "
            << loadedProducts.size()
            << " products."
            << std::endl;
    }
    else {
        std::cout << "No product data found. Creating initial products."
            << std::endl;

        Product keyboard(
            1001,
            "Mechanical Keyboard",
            299.00,
            50
        );

        Product mouse(
            1002,
            "Gaming Mouse",
            159.00,
            100
        );

        Product monitor(
            1003,
            "Gaming Monitor",
            1299.00,
            30
        );

        productManager.addProduct(keyboard);
        productManager.addProduct(mouse);
        productManager.addProduct(monitor);
    }

    // ==============================
    // 第二步：加载历史订单
    // ==============================

    if (std::filesystem::exists(orderFilePath)) {
        std::vector<Order> loadedOrders;

        if (!orderStorage.loadOrders(
            orderFilePath,
            loadedOrders
        )) {
            std::cerr << "Failed to load orders!"
                << std::endl;

            return 1;
        }

        if (!orderManager.loadOrders(std::move(loadedOrders))) {
            std::cerr << "Invalid order data!"
                << std::endl;

            return 1;
        }

        std::cout << "Orders loaded successfully."
            << std::endl;
    }

    // ==============================
    // 第三步：展示商品
    // ==============================

    productManager.showAllProducts();

    // ==============================
    // 第四步：创建订单
    // ==============================

    int itemCount = 0;

    std::cout << "\nEnter number of order items (0 to skip): ";

    if (!(std::cin >> itemCount) ||
        itemCount < 0 ||
        itemCount > 100) {
        std::cerr << "Invalid item count!"
            << std::endl;

        return 1;
    }

    std::vector<std::pair<int, int>> requestedItems;

    for (int i = 0; i < itemCount; i++) {
        int productId = 0;

        int quantity = 0;

        std::cout << "Enter product ID and quantity: ";

        if (!(std::cin >> productId >> quantity)) {
            std::cerr << "Invalid input!"
                << std::endl;

            return 1;
        }

        requestedItems.emplace_back(productId, quantity);
    }

    if (itemCount > 0) {
        OrderResult result = orderManager.createOrder(
            productManager,
            requestedItems
        );

        switch (result) {
        case OrderResult::Success:
            std::cout << "\nOrder created successfully!"
                << std::endl;
            break;

        case OrderResult::EmptyItems:
            std::cout << "Order cannot be empty!"
                << std::endl;
            break;

        case OrderResult::InvalidProductId:
            std::cout << "Invalid product ID!"
                << std::endl;
            break;

        case OrderResult::InvalidQuantity:
            std::cout << "Invalid quantity!"
                << std::endl;
            break;

        case OrderResult::ProductNotFound:
            std::cout << "Product not found!"
                << std::endl;
            break;

        case OrderResult::InsufficientStock:
            std::cout << "Insufficient stock!"
                << std::endl;
            break;

        case OrderResult::OrderIdExhausted:
            std::cout << "Order ID exhausted!"
                << std::endl;
            break;
        }
    }


    // ==============================
    // 取消订单
    // ==============================

    int cancelOrderId = 0;

    std::cout << "\nEnter order ID to cancel (0 to skip): ";

    if (!(std::cin >> cancelOrderId)) {
        std::cerr << "Invalid order ID input!"
            << std::endl;

        return 1;
    }

    if (cancelOrderId != 0) {
        CancelOrderResult result = orderManager.cancelOrder(
            productManager,
            cancelOrderId
        );

        switch (result) {
        case CancelOrderResult::Success:
            std::cout << "Order cancelled successfully!"
                << std::endl;
            break;

        case CancelOrderResult::OrderNotFound:
            std::cout << "Order not found!"
                << std::endl;
            break;

        case CancelOrderResult::AlreadyCancelled:
            std::cout << "Order has already been cancelled!"
                << std::endl;
            break;

        case CancelOrderResult::ProductNotFound:
            std::cout << "Product required for restoration was not found!"
                << std::endl;
            break;

        case CancelOrderResult::StockOverflow:
            std::cout << "Stock restoration would overflow!"
                << std::endl;
            break;

        case CancelOrderResult::RestoreFailed:
            std::cout << "Failed to restore stock!"
                << std::endl;
            break;
        }
    }


    // ==============================
    // 第五步：展示订单
    // ==============================

    orderManager.showAllOrders();

    // ==============================
    // 第六步：展示最新库存
    // ==============================

    productManager.showAllProducts();

    // ==============================
    // 第七步：保存商品和订单
    // ==============================

    if (!productStorage.saveProducts(
        productManager.getAllProducts(),
        productFilePath
    )) {
        std::cerr << "Failed to save products!"
            << std::endl;

        return 1;
    }

    if (!orderStorage.saveOrders(
        orderManager.getAllOrders(),
        orderFilePath
    )) {
        std::cerr << "Failed to save orders!"
            << std::endl;

        return 1;
    }

    std::cout << "\nAll data saved successfully!"
        << std::endl;

    return 0;
}
